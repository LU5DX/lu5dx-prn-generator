/* ./voacapw/versy.f -- translated by f2c (version 20200916).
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
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real gamma[6];
} a11_;

#define a11_1 a11_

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

/* ###versy.for */
/* Subroutine */ int versy_(integer *kik, integer *lik, integer *ii)
{
    /* Initialized data */

    static integer ic[6] = { 1,56,117,172,248,297 };

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    double cos(doublereal), sin(doublereal);

    /* Local variables */
    static doublereal g[76];
    static integer i__, k;
    static doublereal t, x;
    static real y;
    static integer ka, jb;
    static real fj;
    static integer jg, kk;
    static doublereal cx;
    static integer lo, iz;
    static doublereal sx;
    static real c360, clg, gob;
    static integer kdif;
    static real cenlg;
    static integer isuba;
    static real cenlat;

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES THE GEOGRAPHIC VARIATION OF THE LONG TERM */
/*     PREDICTION MAPS. (THE MAPS WERE READ IN SUBROUTINE REDMAP) */
/*     THE TIME VARIATION IS PERFORMED IN SUBROUTINE VIRTIM */
/*     NOTE THAT "AB" IS A TWO DIMENSIONAL ARRAY TREATED AS A */
/*     SINGLE DIMENSIONED ARRAY */

/* KIK IS START,1,2,3 ARE ES, 4,5,F2 AND 6 IS REGULAR E. */
/* LIK IS STOP */

/* .....IC ARE THE ARRAY LIMITS FOR EACH VARIABLE */
/*  to solve floating point underflows */
    c360 = 360.f * con_1.d2r;
/* .....SAMPLE AREA LONGITUDE AND LATITUDE */
    cenlg = ron_1.clong[*ii - 1];
    cenlat = ron_1.clat[*ii - 1];
    if (cenlg >= 0.f) {
	goto L105;
    } else {
	goto L100;
    }
/* .....CHANGE TO EAST LONGITUDE */
L100:
    clg = c360 + cenlg;
    goto L110;
L105:
    clg = cenlg;
L110:
    gob = (real)cos(cenlat);
    i__1 = *lik;
    for (iz = *kik; iz <= i__1; ++iz) {
	if (iz - 6 != 0) {
	    goto L115;
	} else {
	    goto L120;
	}
/* .....RAWER MAGNETIC DIP ANGLE */
L115:
	x = geog_1.gmdip[*ii - 1];
	goto L125;
/* .....USE LATITUDE FOR REGULAR E */
L120:
	x = cenlat;
L125:
	y = clg;
/* .....LIMITS FOR FOURIER SERIES */
	i__ = one_1.ikim[iz * 10 - 2] + 1;
	k = one_1.ikim[iz * 10 - 10];
	sx = sin(x);
	g[0] = 1.f;
/* .....CALCULATE THE GEOGRAPHIC COORDINATE FUNCTIONS  G */
	g[1] = sx;
	if (k - 1 != 0) {
	    goto L130;
	} else {
	    goto L140;
	}
L130:
	if (k < 2) {
	    goto L210;
	}
	i__2 = k;
	for (ka = 2; ka <= i__2; ++ka) {
/* L135: */
	    g[ka] = sx * g[ka - 1];
	}
L210:
L140:
	kdif = one_1.ikim[iz * 10 - 9] - k;
	if (kdif != 0) {
	    goto L145;
	} else {
	    goto L190;
	}
L145:
	jg = 1;
	cx = gob;
	t = y;
L150:
	kk = one_1.ikim[jg + iz * 10 - 11] + 4;
	g[kk - 3] = cx * cos(t);
	g[kk - 2] = cx * sin(t);
	lo = one_1.ikim[jg + 1 + iz * 10 - 11];
	if (kdif - 2 != 0) {
	    goto L155;
	} else {
	    goto L175;
	}
L155:
	if (lo - kk >= 0) {
	    goto L160;
	} else {
	    goto L175;
	}
L160:
	if (lo < kk) {
	    goto L215;
	}
	i__2 = lo;
	for (ka = kk; ka <= i__2; ka += 2) {
	    if (ka - lo <= 0) {
		goto L165;
	    } else {
		goto L170;
	    }
L165:
	    g[ka - 1] = sx * g[ka - 3];
L170:
	    g[ka] = sx * g[ka - 2];
	}
L215:
L175:
	if (jg - 8 != 0) {
	    goto L180;
	} else {
	    goto L190;
	}
L180:
	kdif = one_1.ikim[jg + 2 + iz * 10 - 11] - lo;
	if (kdif != 0) {
	    goto L185;
	} else {
	    goto L190;
	}
L185:
	cx *= gob;
	++jg;
	fj = (real) jg;
	t = fj * y;
	goto L150;
L190:
	isuba = ic[iz - 1];
/*     AB(1,IZ) */
/* .....FINAL SUMMATION OF THE FOURIER EXPANSION */
	a11_1.gamma[iz - 1] = g[0] * two_ab__1.ab[isuba - 1];
	if (i__ < 2) {
	    goto L220;
	}
	i__2 = i__;
	for (jb = 2; jb <= i__2; ++jb) {
/*     AB(JB,IZ) */
	    isuba = ic[iz - 1] + jb - 1;
	    a11_1.gamma[iz - 1] += two_ab__1.ab[isuba - 1] * g[jb - 1];
/* L195: */
	}
L220:
/* L200: */
	;
    }
    return 0;
} /* versy_ */

