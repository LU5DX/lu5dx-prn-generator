/* ./voacapw/outpar.f -- translated by f2c (version 20200916).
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
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

struct {
    real clat[5], clong[5], glat[5], rd[5], fi[15]	/* was [3][5] */, yi[
	    15]	/* was [3][5] */, hi[15]	/* was [3][5] */, hprim[150]	
	    /* was [30][5] */, htrue[150]	/* was [30][5] */, fvert[150]	
	    /* was [30][5] */;
    integer km, kfx;
    real afac[150]	/* was [30][5] */, htr[150]	/* was [50][3] */, 
	    fnsq[150]	/* was [50][3] */;
} ron_;

#define ron_1 ron_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

/* Table of constant values */

static integer c__1 = 1;

/* ###outpar.for */
/* Subroutine */ int outpar_(void)
{
    /* Format strings */
    static char fmt_503[] = "(\002 \002)";
    static char fmt_500[] = "(\002 \002,32x,\002YE = \002,f5.1,5x,\002HE ="
	    " \002,f5.1,5x,\002HS = \002,f5.1,/)";
    static char fmt_501[] = "(\002 \002,2x,\002LAT\002,3x,\002LONG\002,4x"
	    ",\002LMT\002,4x,\002UT\002,4x,\002E\002,5x,\002F1\002,4x,\002Y"
	    "1\002,5x,\002H1\002,2x,\002FH/2\002,3x,\002F2Z\002,4x,\002Y2\002"
	    ",5x,\002H2\002,3x,\002ES\002,2x,\002MED\002,3x,\002HI\002,1x,"
	    "\002M3000\002,3x,\002HPF2\002,3x,\002RAT\002,4x,\002ZEN\002,2x"
	    ",\002ZMAX\002,2x,\002MAGL\002)";
    static char fmt_502[] = "(2(1x,f5.1,a1),2f6.1,f6.2,2f6.1,f7.1,3f6.1,f7.1"
	    ",3f5.1,f6.2,2(f7.1,f6.1),f6.1,a1)";

    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer k;
    static real gl, xlat, gyzh;
    static char iglat[1], islat[1];
    static real xlong;
    static char islong[1];
    extern /* Subroutine */ int outtop_(void);

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 0, 0, fmt_503, 0 };
    static cilist io___3 = { 0, 0, 0, fmt_500, 0 };
    static cilist io___4 = { 0, 0, 0, fmt_501, 0 };
    static cilist io___12 = { 0, 0, 0, fmt_502, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS IONOSPHERIC PARAMETERS */

    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
	++outprt_1.lines;
	if (outprt_1.lines - outprt_1.linmax <= 0) {
	    goto L110;
	} else {
	    goto L100;
	}
/* .....CALL SUBROUTINE OUTTOP TO OUTPUT HEADER INFORMATION */
L100:
	outtop_();
	io___2.ciunit = files_1.luo;
	s_wsfe(&io___2);
	e_wsfe();
	io___3.ciunit = files_1.luo;
	s_wsfe(&io___3);
	do_fio(&c__1, (char *)&ron_1.yi[0], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hi[0], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.hs[0], (ftnlen)sizeof(real));
	e_wsfe();
	io___4.ciunit = files_1.luo;
	s_wsfe(&io___4);
	e_wsfe();
	outprt_1.lines = outprt_1.lintop[14];
L110:
	gl = (r__1 = ron_1.glat[k - 1] * con_1.r2d, abs(r__1));
	xlat = (r__1 = ron_1.clat[k - 1] * con_1.r2d, abs(r__1));
	xlong = (r__1 = ron_1.clong[k - 1] * con_1.r2d, abs(r__1));
	gyzh = geog_1.gyz[k - 1] / 2.f;
	*(unsigned char *)iglat = *(unsigned char *)outlab_1.inorth;
	*(unsigned char *)islat = *(unsigned char *)outlab_1.inorth;
	*(unsigned char *)islong = *(unsigned char *)outlab_1.ieast;
	if (ron_1.glat[k - 1] >= 0.f) {
	    goto L120;
	} else {
	    goto L115;
	}
L115:
	*(unsigned char *)iglat = *(unsigned char *)outlab_1.isouth;
L120:
	if (ron_1.clat[k - 1] >= 0.f) {
	    goto L130;
	} else {
	    goto L125;
	}
L125:
	*(unsigned char *)islat = *(unsigned char *)outlab_1.isouth;
L130:
	if (ron_1.clong[k - 1] >= 0.f) {
	    goto L150;
	} else {
	    goto L140;
	}
L140:
	*(unsigned char *)islong = *(unsigned char *)outlab_1.iwest;
L150:
	io___12.ciunit = files_1.luo;
	s_wsfe(&io___12);
	do_fio(&c__1, (char *)&xlat, (ftnlen)sizeof(real));
	do_fio(&c__1, islat, (ftnlen)1);
	do_fio(&c__1, (char *)&xlong, (ftnlen)sizeof(real));
	do_fio(&c__1, islong, (ftnlen)1);
	do_fio(&c__1, (char *)&geog_1.clck[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.fi[k * 3 - 3], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.fi[k * 3 - 2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.yi[k * 3 - 2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hi[k * 3 - 2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&gyzh, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.fi[k * 3 - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.yi[k * 3 - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hi[k * 3 - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.fs[k * 3 - 3], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.fs[k * 3 - 2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.fs[k * 3 - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mfac_1.f2m3[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mfac_1.hpf2[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&geog_1.rat[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mfac_1.zenang[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mfac_1.zenmax[k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&gl, (ftnlen)sizeof(real));
	do_fio(&c__1, iglat, (ftnlen)1);
	e_wsfe();
/* L160: */
    }
    return 0;
} /* outpar_ */

