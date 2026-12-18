/* ./voacapw/batch.f -- translated by f2c (version 20200916).
   You must link the resulting object file with libf2c:
	on Microsoft Windows system, link with libf2c.lib;
	on Linux or Unix systems, link with .../path/to/libf2c.a -lm
	or, if you install libf2c.a in a standard place, with -lf2c -lm
	-- in that order, at the end of the command line, as in
		cc *.o -lf2c -lm
	Source for libf2c is in /netlib/f2c/libf2c.zip, e.g.,

		http://www.netlib.org/f2c/libf2c.zip
*/

#include "f2c.h"

/* Common Block Declarations */

struct {
    doublereal montha[10], qindexa[10];
    integer method, icoeffs, year, ssna[10], ihr1, ihr2, ihrinc, itimecode, 
	    ipath;
    real gcdkm, gcdnmi, gcdmi, tazr;
    integer freq[11], noise;
    real amind;
    integer xlufp, rsn;
    real pmp, dmpx, fprob[4], rec_bear__, rec_gain__;
    char methodname[50], tlatdeg[10], tlondeg[10], tname[20], rlatdeg[10], 
	    rlondeg[10], rname[20], rec_dir__[8], rec_file__[12];
} fields_;

#define fields_1 fields_

struct {
    integer numants, index_ant__, minfreq[4], maxfreq[4];
    real design_freq__[4], beam_main__[4], txpower[4];
    char xmtr_dir__[32], xmtr_file__[48], xmtr_model__[40];
} fieldsa_;

#define fieldsa_1 fieldsa_

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;
static integer c__3 = 3;

/* Subroutine */ int batch_(integer *lu, char *model, char *filein, integer *
	icircuit, ftnlen model_len, ftnlen filein_len)
{
    /* Format strings */
    static char fmt_1[] = "(1x,a20,1x,i2,a1,i2,1x,i3,a1,i2,2x,a20,1x,i2,a1,i"
	    "2,1x,i3,a1,i2,a)";
    static char fmt_2[] = "(2i5,2x,a8,1x,a12,3f10.3)";
    static char fmt_51[] = "(\002 circuit #\002,i3,5x,a,\002 <to> \002,a,2x,"
	    "a,\002 Path\002)";
    static char fmt_997[] = "(\002 Batch processing for \002,a,\002 is compl"
	    "ete.\002,/\002 You may close this output window now.\002)";

    /* System generated locals */
    integer i__1;
    icilist ici__1;
    cllist cl__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_rsfi(icilist *), e_rsfi(void), s_wsfe(cilist *), e_wsfe(void), 
	    f_clos(cllist *);

    /* Local variables */
    extern /* Subroutine */ int benchfix_(char *, real *, real *, ftnlen);
    static integer irlatdeg, itlatdeg, irlondeg, itlondeg, irlatmin, itlatmin,
	     irlonmin, itlonmin, i__;
    static char path[5];
    static integer nant;
    static real rlat, tlat, rlon, tlon;
    extern /* Subroutine */ int voacap_(integer *);
    static integer igraph;
    static char rlatns[1], tlatns[1], rlonew[1], tlonew[1];
    extern /* Subroutine */ int deg2chr_(real *, integer *, char *, ftnlen), 
	    circant_(integer *, integer *, char *, ftnlen);
    static char antenna[63*5];

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 1, fmt_1, 0 };
    static cilist io___23 = { 0, 6, 0, fmt_51, 0 };
    static cilist io___24 = { 0, 6, 0, "(i5,' Batch circuits processed')", 0 }
	    ;
    static cilist io___25 = { 0, 6, 0, fmt_997, 0 };


/* ************************************************************************** */
/*          lu = file unit open of model.CIR */
/*          model = VOACAP, ICEPAC, or REC533 */
/*          filein = file to create the input data on */
/*          icircuit = circuit number to be processed */
/*          * = alternate return when done or if error occurs */
/* ************************************************************************** */
/* Point-to-Point BATCH */

/* Header file of ICEPAC.FOR */
/* to declare fields for data entry screens */

/* ********************************************************************** */
    ++(*icircuit);
    io___1.ciunit = *lu;
    i__1 = s_rsfe(&io___1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, fields_1.tname, (ftnlen)20);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&itlatdeg, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, tlatns, (ftnlen)1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&itlatmin, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&itlondeg, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, tlonew, (ftnlen)1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&itlonmin, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, fields_1.rname, (ftnlen)20);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&irlatdeg, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, rlatns, (ftnlen)1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&irlatmin, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&irlondeg, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, rlonew, (ftnlen)1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, (char *)&irlonmin, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, path, (ftnlen)1);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L998;
    }
    if (*(unsigned char *)path != 'L') {
	s_copy(path, "SHORT", (ftnlen)5, (ftnlen)5);
    }
    if (*(unsigned char *)path == 'L') {
	s_copy(path, "LONG ", (ftnlen)5, (ftnlen)5);
    }
    tlat = (real) itlatdeg + (real) itlatmin / 60.f;
    tlon = (real) itlondeg + (real) itlonmin / 60.f;
    if (*(unsigned char *)tlatns == 'S') {
	tlat = -tlat;
    }
    if (*(unsigned char *)tlonew == 'W') {
	tlon = -tlon;
    }
    rlat = (real) irlatdeg + (real) irlatmin / 60.f;
    rlon = (real) irlondeg + (real) irlonmin / 60.f;
    if (*(unsigned char *)rlatns == 'S') {
	rlat = -rlat;
    }
    if (*(unsigned char *)rlonew == 'W') {
	rlon = -rlon;
    }
    benchfix_(fields_1.rname, &rlat, &rlon, (ftnlen)20);
    deg2chr_(&tlat, &c__2, fields_1.tlatdeg, (ftnlen)10);
    deg2chr_(&tlon, &c__3, fields_1.tlondeg, (ftnlen)10);
    deg2chr_(&rlat, &c__2, fields_1.rlatdeg, (ftnlen)10);
    deg2chr_(&rlon, &c__3, fields_1.rlondeg, (ftnlen)10);
    circant_(lu, &nant, antenna, (ftnlen)63);
    fieldsa_1.numants = nant;
    i__1 = nant;
    for (i__ = 1; i__ <= i__1; ++i__) {
	ici__1.icierr = 0;
	ici__1.iciend = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 63;
	ici__1.iciunit = antenna + (i__ - 1) * 63;
	ici__1.icifmt = fmt_2;
	s_rsfi(&ici__1);
	do_fio(&c__1, (char *)&fieldsa_1.minfreq[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&fieldsa_1.maxfreq[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, fieldsa_1.xmtr_dir__ + (i__ - 1 << 3), (ftnlen)8);
	do_fio(&c__1, fieldsa_1.xmtr_file__ + (i__ - 1) * 12, (ftnlen)12);
	do_fio(&c__1, (char *)&fieldsa_1.design_freq__[i__ - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&fieldsa_1.beam_main__[i__ - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&fieldsa_1.txpower[i__ - 1], (ftnlen)sizeof(
		real));
	e_rsfi();
	if (fieldsa_1.beam_main__[i__ - 1] < 0.f) {
	    fieldsa_1.beam_main__[i__ - 1] = 0.f;
	}
/* L30: */
    }
/* ************************ */
    igraph = 0;
    fields_1.ipath = 1;
    if (*(unsigned char *)path == 'L') {
	fields_1.ipath = 2;
    }
/*  long path */
    s_wsfe(&io___23);
    do_fio(&c__1, (char *)&(*icircuit), (ftnlen)sizeof(integer));
    do_fio(&c__1, fields_1.tname, (ftnlen)20);
    do_fio(&c__1, fields_1.rname, (ftnlen)20);
    do_fio(&c__1, path, (ftnlen)5);
    e_wsfe();
/* cc      if(model.eq.'ICEPAC') call icepac(igraph) */
    voacap_(&igraph);
/* cc      if(model.eq.'REC533') call rec533(igraph) */
    return 0;
/* ******************************************************** */
L998:
    s_wsfe(&io___24);
    i__1 = *icircuit - 1;
    do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___25);
    do_fio(&c__1, model, (ftnlen)6);
    e_wsfe();
    cl__1.cerr = 0;
    cl__1.cunit = *lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
/*          file does not exist or end of file encountered */
    return 1;
} /* batch_ */

/* ---------------------------------------------------------------- */
/* Subroutine */ int benchfix_(char *rname, real *rlat, real *rlon, ftnlen 
	rname_len)
{
    /* Initialized data */

    static real rlatb[27] = { 50.5f,55.15f,59.83f,66.01f,63.1f,55.16f,44.78f,
	    4.99f,42.83f,44.3f,45.17f,43.44f,38.82f,32.11f,24.01f,-7.11f,
	    33.67f,32.09f,29.81f,22.26f,15.37f,7.85f,.04f,-24.3f,-35.59f,
	    37.72f,41.94f };
    static real rlonb[27] = { 8.13f,15.18f,25.38f,63.27f,94.28f,115.79f,
	    129.31f,153.26f,15.47f,23.92f,33.98f,59.11f,75.98f,90.38f,102.63f,
	    135.91f,15.86f,23.12f,31.08f,49.29f,61.55f,73.f,84.03f,123.09f,
	    173.09f,-1.04f,11.9f };

    /* System generated locals */
    real r__1, r__2;
    icilist ici__1;

    /* Builtin functions */
    integer s_rsfi(icilist *), do_fio(integer *, char *, ftnlen), e_rsfi(void)
	    ;

    /* Local variables */
    static integer idx;

/*  fix coordinates for benchmark */
    if (*(unsigned char *)rname != '#') {
	return 0;
    }
/*  not benchmark */
    if (*(unsigned char *)&rname[1] < '0' || *(unsigned char *)&rname[1] > 
	    '9') {
	return 0;
    }
    if (*(unsigned char *)&rname[2] < '0' || *(unsigned char *)&rname[2] > 
	    '9') {
	return 0;
    }
    ici__1.icierr = 0;
    ici__1.iciend = 0;
    ici__1.icirnum = 1;
    ici__1.icirlen = 20;
    ici__1.iciunit = rname;
    ici__1.icifmt = "(1x,i2)";
    s_rsfi(&ici__1);
    do_fio(&c__1, (char *)&idx, (ftnlen)sizeof(integer));
    e_rsfi();
    if (idx < 1 || idx > 27) {
	return 0;
    }
    if ((r__1 = *rlat - rlatb[idx - 1], abs(r__1)) > .02f || (r__2 = *rlon - 
	    rlonb[idx - 1], abs(r__2)) > .02f) {
	return 0;
    }
    *rlat = rlatb[idx - 1];
    *rlon = rlonb[idx - 1];
    return 0;
} /* benchfix_ */

