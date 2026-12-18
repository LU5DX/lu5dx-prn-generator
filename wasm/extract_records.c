/*
 * extract_records.c — in-WASM filter: VOACAP method-25 .out -> compact binary records.
 *
 * Runs INSIDE the same .wasm as voacapl. STREAMS the .out line by line (O(1) memory —
 * the raw .out can be tens of MB; do NOT slurp it into the heap). Emits fixed-size
 * binary records, one per (freq, mode) that parse_voacap would keep. JS reads the
 * binary back as a typed array, so the WASM<->JS boundary carries ~2 MB of records
 * instead of 30 MB of raw text.
 *
 * Parsing mirrors prngen/parse.py parse_method25:
 *   header  : "  Jun    2026          SSN = 100."  -> month, ssn
 *   summary : "SUMMARY    5 MODES   FREQ =   3.6 MHZ  UT =   1.0" -> count,freq,hour
 *   modes   : the line 2 below SUMMARY (columns 11 + i*10, width 10)
 *   rows    : ANGLE, SNR, MODE PROB, RELIABIL (label columns 0..10)
 *
 * Binary record (little-endian, 36 bytes, 4-byte aligned):
 *   float freq; float tangle; float rel; float snr; float mode_prob; float ssn;
 *   int month; int hour; char mode[4];
 *
 * int extract_records(const char *in_path, const char *out_path) -> n records.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <emscripten.h>

#define MAXLINE 4096

typedef struct {
    float freq, tangle, rel, snr, mode_prob, ssn;
    int month, hour;
    char mode[4];
} rec_t;

static int month_index(const char *s) {
    static const char *names[] = {"Jan","Feb","Mar","Apr","May","Jun",
                                  "Jul","Aug","Sep","Oct","Nov","Dec"};
    for (int i = 0; i < 12; i++) if (strncmp(s, names[i], 3) == 0) return i + 1;
    return 0;
}

/* cells of a mode/row line: columns 11 + i*10, width 10 */
static void row_cells(const char *line, int count, char out[][32]) {
    for (int i = 0; i < count; i++) {
        int start = 11 + i * 10;
        int j = 0;
        for (int k = 0; k < 10; k++) {
            char c = line[start + k];
            if (!c || c == '\n' || c == '\r') break;
            out[i][j++] = c;
        }
        out[i][j] = '\0';
        while (j > 0 && out[i][j-1] == ' ') out[i][--j] = '\0';
    }
}

/* parse "SUMMARY    5 MODES   FREQ =   3.6 MHZ  UT =   1.0" */
static int parse_summary(const char *line, int *count, double *freq, double *hour) {
    const char *p = line;
    while (*p && isspace((unsigned char)*p)) p++;
    if (strncmp(p, "SUMMARY", 7) != 0) return 0;
    p += 7;
    char *end;
    *count = (int)strtol(p, &end, 10);
    if (end == p) return 0;
    p = end;
    p = strstr(p, "FREQ");
    if (!p) return 0;
    p = strchr(p, '=');
    if (!p) return 0;
    p++;
    *freq = strtod(p, &end);
    p = strstr(p, "UT");
    if (!p) return 0;
    p = strchr(p, '=');
    if (!p) return 0;
    p++;
    *hour = strtod(p, NULL);
    return 1;
}

/* parse "  Jun    2026          SSN = 100." -> month, ssn */
static int parse_header(const char *line, int *month, double *ssn) {
    const char *p = line;
    while (*p && isspace((unsigned char)*p)) p++;
    if (!isalpha((unsigned char)p[0]) || !isalpha((unsigned char)p[1]) ||
        !isalpha((unsigned char)p[2])) return 0;
    int m = month_index(p);
    if (!m) return 0;
    const char *q = p + 3;
    while (*q && isspace((unsigned char)*q)) q++;
    if (!isdigit((unsigned char)*q)) return 0;
    while (*q && isdigit((unsigned char)*q)) q++;
    q = strstr(q, "SSN");
    if (!q) return 0;
    q = strchr(q, '=');
    if (!q) return 0;
    q++;
    double s = strtod(q, NULL);
    if (s < 0 || s > 400) return 0;
    *month = m;
    *ssn = s;
    return 1;
}

EMSCRIPTEN_KEEPALIVE
int extract_records(const char *in_path, const char *out_path) {
    FILE *fp = fopen(in_path, "r");
    if (!fp) return -1;
    FILE *out = fopen(out_path, "wb");
    if (!out) { fclose(fp); return -2; }

    int month = 0;
    double ssn = 0.0;
    int out_records = 0;

    /* pending SUMMARY block state (streamed) */
    int have_block = 0;
    int since_summary = 0;          /* lines since the SUMMARY line (0 = summary) */
    int count = 0;
    double freq = 0.0, hour = 0.0;
    char modes[20][32];
    char angle[20][32], snr[20][32], mprob[20][32], rel[20][32];
    int have_modes = 0, have_angle = 0, have_snr = 0, have_mprob = 0, have_rel = 0;

    char line[MAXLINE];
    while (fgets(line, sizeof line, fp)) {
        int m;
        double s;
        if (parse_header(line, &m, &s)) {
            month = m;
            ssn = s;
            have_block = 0;         /* a header closes any incomplete block */
            continue;
        }
        int c;
        double f, h;
        if (parse_summary(line, &c, &f, &h)) {
            if (c <= 0 || c > 20) { have_block = 0; continue; }
            have_block = 1;
            since_summary = 0;
            count = c;
            freq = f;
            hour = h;
            have_modes = have_angle = have_snr = have_mprob = have_rel = 0;
            continue;
        }
        if (!have_block) continue;

        since_summary++;

        /* the mode-names line is exactly 2 lines below SUMMARY */
        if (since_summary == 2) {
            row_cells(line, count, modes);
            have_modes = 1;
            continue;
        }
        if (since_summary < 2 || since_summary > 60) continue;

        /* row label = columns 0..10, trimmed */
        char label[16];
        int a = 0, b = 0;
        while (line[a] && isspace((unsigned char)line[a])) a++;
        while (a < 11 && line[a]) label[b++] = line[a++];
        label[b] = '\0';
        while (b > 0 && label[b-1] == ' ') label[--b] = '\0';

        if (!strcmp(label, "ANGLE")) { row_cells(line, count, angle); have_angle = 1; }
        else if (!strcmp(label, "SNR")) { row_cells(line, count, snr); have_snr = 1; }
        else if (!strcmp(label, "MODE PROB")) { row_cells(line, count, mprob); have_mprob = 1; }
        else if (!strcmp(label, "RELIABIL")) { row_cells(line, count, rel); have_rel = 1; }
        else continue;

        /* emit once all four rows collected */
        if (!(have_modes && have_angle && have_snr && have_mprob && have_rel)) continue;

        for (int i = 0; i < count; i++) {
            if (!modes[i][0]) continue;
            char mode[8];
            int mo = 0;
            for (char *c = modes[i]; *c; c++) {
                if (*c == '.' || *c == ' ') continue;
                mode[mo++] = *c;
            }
            mode[mo] = '\0';
            if (!mode[0]) continue;
            if (!angle[i][0]) continue;

            rec_t r;
            r.freq = (float)freq;
            r.tangle = (float)atof(angle[i]);
            r.rel = (float)atof(rel[i]);
            r.snr = (float)atof(snr[i]);
            r.mode_prob = (float)atof(mprob[i]);
            r.ssn = (float)ssn;
            r.month = month;
            r.hour = (int)hour;
            memset(r.mode, 0, 4);
            strncpy(r.mode, mode, 3);

            fwrite(&r, sizeof(rec_t), 1, out);
            out_records++;
        }
        have_block = 0;   /* this block is done */
    }

    fclose(out);
    fclose(fp);
    return out_records;
}
