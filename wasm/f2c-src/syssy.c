/* ./voacapw/syssy.f -- translated by f2c (version 20200916).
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
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

/* ###syssy.for */
/* Subroutine */ int syssy_(real *g, real *pt, integer *nn, real *fm, real *
	su, real *sl, real *fmp, real *sup, real *slp)
{
    static integer j;
    static real gg, dl;
    static integer ld, nd, kj, lj, kk;
    static real du;
    static integer lol;

/* -------------------------------- */
/*     SYSSY IS A TABLE LOOK-UP FOR DECILE VALUES OF THE DISTRIBUTION OF */
/*     EXCESS SYSTEM LOSS AND THE LIKELY PREDICTION OF ERRORS OF THE */
/*     SYSTEM LOSS IS DETERMINED. */
/*     G --- GEOMAGNETIC LATITUDE OF THE REFLECTION AREA */
/*     I --- MONTH */
/*     PT --- REFLECTION AREA LOCAL TIME */
/*     NN --- REFLECTION AREA */
/*     FM --- EXCESS SYSTEM LOSS */
/*     SU --- UPPER DECILE OF DISTRIBUTION OF SYSTEM LOSS */
/*     SL --- LOWER DECILE OF DISTRIBUTION OF SYSTEM LOSS */
/*     FMP --- PREDICTION ERRORS IN EXCESS SYSTEM LOSS */
/*     SUP --- UPPER DECILE LIMIT ASSOCIATED WITH PREDICTION ERROR IN */
/*     EXCESS SYSTEM LOSS */
/*     SLP --- LOWER DECILE LIMIT ASSOCIATED WITH PREDICTION ERROR IN */
/*     EXCESS SYSTEM LOSS */
/*     CHECK IF DATA FILE READ */
    if (two_1.f2d[0] <= 0.f) {
	goto L90;
    } else {
	goto L95;
    }
/*    NO DATA TAPE USE FIRST VALUES IN ITSA-1 TABLES */
L90:
    *fm = 9.f;
    dl = 4.f;
    du = 9.f;
    *fmp = 5.6f;
    *sup = .6f;
    *slp = 1.63f;
    *su = du / 1.28f;
    *sl = dl / 1.29f;
    return 0;
L95:
    lj = 1;
    j = *pt + .5f;
    gg = abs(*g) * 57.29577f;
    kj = (gg - 40.f) / 5.f + 1.5f;
    if (kj <= 0) {
	goto L100;
    } else {
	goto L105;
    }
L100:
    kj = 1;
    goto L115;
L105:
    if (kj - 9 <= 0) {
	goto L115;
    } else {
	goto L110;
    }
L110:
    kj = 9;
    goto L115;
L115:
    if (*g >= 0.f) {
	goto L120;
    } else {
	goto L125;
    }
L120:
    kk = 0;
    nd = 0;
    goto L130;
L125:
    kk = 8;
    nd = 3;
L130:
    lj = (real) j / 3.f + .67f;
    if (lj - 1 >= 0) {
	goto L140;
    } else {
	goto L135;
    }
L135:
    lj = 8;
L140:
    lol = lj + kk;
    ld = (real) j / 6.f + .67f;
    if (ld - 1 >= 0) {
	goto L150;
    } else {
	goto L145;
    }
L145:
    ld = 4;
L150:
    *fm = two_1.sys[kj + (lol + (*nn << 4)) * 9 - 154];
    du = two_1.sys[kj + (lol + (*nn + 1 << 4)) * 9 - 154];
    dl = two_1.sys[kj + (lol + (*nn - 1 << 4)) * 9 - 154];
    *fmp = two_1.perr[kj + (ld + (nd + 1 << 2)) * 9 - 46];
    *sup = two_1.perr[kj + (ld + (nd + 2 << 2)) * 9 - 46];
    *slp = two_1.perr[kj + (ld + (nd + 3 << 2)) * 9 - 46];
    *su = du / 1.28f;
    *sl = dl / 1.28f;
    return 0;
} /* syssy_ */

