/* ./voacapw/noisy.f -- translated by f2c (version 20200916).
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

/* ###noisy.for */
/* Subroutine */ int noisy_(integer *kj, real *xla, real *ceg, real *anos)
{
    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    double cos(doublereal), sin(doublereal);

    /* Local variables */
    static integer j, k;
    static real q, r__, c1, s1;
    static integer lm, ln;
    static real cx, ss, sx[15], tx, zz[29], alf, bet;

/* -------------------------------- */
/*     NOISY IS A GENERAL PURPOSE ROUTINE USED TO EVALUATE A FOURIER */
/*     SERIES IN TWO VARIABLES. */
/*     KJ --- NUMBER OF FOURIER COEFFICIENT ARRAY TO BE USED */
/*     XLA --- GEOGRAPHIC LATITUDE, DEGREES, */
/*     CEG --- GEOGRAPHIC EAST LONGITUDE, DEGREES */
/*     ANOS --- NOISE VALUE, MEDIAN POWER DB ABOVE KTB */
/*     ABP --- NORMALIZING FACTORS FOR FOURIER SERIES */
/*     KJ = 1 TO 6 IS ATMOSPHERIC NOISE, KJ = 7 IS LAND MASS MAP AND */
/*     KJ = 8 IS RATIO OF F2 HEIGHT OF MAXIMUM TO SEMITHICKNESS */

/*     * NOTE - XLA, CEG, ANOS, ABP ARE NOT ALWAYS AS PREVIOUSLY DEFINED */
/*     FOURIER VARIABLES AND ATMOSPHERIC RADIO NOISE */

    alf = two_1.abp[(*kj << 1) - 2];
    bet = two_1.abp[(*kj << 1) - 1];
    if (*kj - 8 != 0) {
	goto L105;
    } else {
	goto L100;
    }
/* .....LIMITS OF FOURIER SERIES */
L100:
    lm = 15;
    ln = 10;
    goto L110;
/* .....LIMITS OF FOURIER SERIES */
L105:
    lm = 29;
    ln = 15;
/* .....HALF ANGLE (IN RADIANS) */
L110:
    q = *ceg * .0087266466f;
/* .....LONGITUDE SINES */
    c1 = (real)cos(q);
    s1 = (real)sin(q);
    sx[0] = s1;
    cx = c1;
    if (ln < 2) {
	goto L140;
    }
    i__1 = ln;
    for (k = 2; k <= i__1; ++k) {
	tx = sx[k - 2];
	sx[k - 1] = tx * c1 + cx * s1;
/* L115: */
	cx = cx * c1 - tx * s1;
    }
L140:
    if (lm < 1) {
	goto L145;
    }
/* .....LONGITUDE SERIES */
    i__1 = lm;
    for (j = 1; j <= i__1; ++j) {
	r__ = 0.f;
	if (ln < 1) {
	    goto L160;
	}
	i__2 = ln;
	for (k = 1; k <= i__2; ++k) {
/* L120: */
	    r__ += sx[k - 1] * two_1.p[j + (k + (*kj << 4)) * 29 - 494];
	}
L160:
/* L125: */
	zz[j - 1] = r__ + two_1.p[j + ((*kj << 4) + 16) * 29 - 494];
    }
L145:
/* .....ANGLE PLUS 90 DEGREES (IN RADIANS) */
    q = (*xla + 90.f) * .01745329252f;
/* .....LATITUDE SERIES */
    s1 = (real)sin(q);
    c1 = (real)cos(q);
    sx[0] = s1;
    cx = c1;
    r__ = 0.f;
    if (lm < 1) {
	goto L165;
    }
    i__1 = lm;
    for (k = 1; k <= i__1; ++k) {
	r__ += sx[0] * zz[k - 1];
	ss = sx[0] * c1 + cx * s1;
	cx = cx * c1 - sx[0] * s1;
/* L130: */
	sx[0] = ss;
    }
L165:
/* .....FINAL FOURIER SERIES EVALUATION (NOTE LINEAR NORMALIZATION) */
    *anos = r__ + alf + bet * q;
    return 0;
} /* noisy_ */

