/* ./voacapw/virtim.f -- translated by f2c (version 20200916).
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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    integer ia[6], ib[6], ikim[60]	/* was [10][6] */;
    real eslcof[275]	/* was [5][55] */, esmcof[427]	/* was [7][61] */, 
	    esucof[275]	/* was [5][55] */, f2cof[988]	/* was [13][76] */, 
	    fm3cof[441]	/* was [9][49] */, ercof[198]	/* was [9][22] */;
} one_;

#define one_1 one_

struct {
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

struct {
    real ab[318];
} two_ab__;

#define two_ab__1 two_ab__

/* ###virtim.for */
/* Subroutine */ int virtim_(void)
{
    /* Initialized data */

    static integer ic[6] = { 1,56,117,172,248,297 };

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    double cos(doublereal), sin(doublereal);

    /* Local variables */
    static real c__[8];
    static integer i__, j;
    static real s[8];
    static integer jb, ka, iz;
    static real time;
    static integer isuba, isubb, isubc;
#define cofion ((real *)&one_1 + 72)

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES TIME VARIATION OF LONG TERM PREDICTION MAPS */

/* .....START OF EACH TWO DIMENSIONAL ARRAY IN "COFION" */
    time = (15.f * time_1.gmt - 180.f) * con_1.d2r;
    c__[0] = (real)cos(time);
    s[0] = (real)sin(time);
    for (jb = 2; jb <= 8; ++jb) {
	c__[jb - 1] = c__[0] * c__[jb - 2] - s[0] * s[jb - 2];
/* L100: */
	s[jb - 1] = c__[0] * s[jb - 2] + s[0] * c__[jb - 2];
    }
/* .....FOURIER EXPANSION ON TIME VARIATION */
    for (iz = 1; iz <= 6; ++iz) {
/* .....LIMITS FOR FOURIER EXPANSION */
	j = one_1.ikim[iz * 10 - 1];
	i__ = one_1.ikim[iz * 10 - 2] + 1;
	i__1 = i__;
	for (jb = 1; jb <= i__1; ++jb) {
/*     COFION( 1,JB,IZ)  AND AB(JB,IZ) */
/* .....CALCULATE SUBSCRIPTS */
	    isubb = one_1.ia[iz - 1] + (jb - 1) * one_1.ib[iz - 1];
	    isuba = ic[iz - 1] + jb - 1;
	    two_ab__1.ab[isuba - 1] = cofion[isubb - 1];
	    i__2 = j;
	    for (ka = 1; ka <= i__2; ++ka) {
/*     COFION(2*KA,JB,IZ) AND COFION(2*KA+1,JB,IZ) */
/* .....CALCULATE SUBSCRIPT */
		isubc = isubb + (ka << 1) - 1;
/* .....ADD FOURIER EXPANSION */
/* L105: */
		two_ab__1.ab[isuba - 1] = two_ab__1.ab[isuba - 1] + s[ka - 1] 
			* cofion[isubc - 1] + c__[ka - 1] * cofion[isubc];
	    }
	}
/* L110: */
    }
/* .....THE 5208 COEFFICIENTS WERE REDUCED TO 2604 BY THE SUNSPOT */
/* .....NUMBER INTERPOLATION.  THE TIME VARIATION EVALUATION HAS REDUCED */
/* .....THE NUMBER TO 318. */
    return 0;
} /* virtim_ */

#undef cofion


