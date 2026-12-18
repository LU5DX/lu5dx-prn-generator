/* ./voacapw/f2var.f -- translated by f2c (version 20200916).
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
    real psc[4], pscb[4];
    integer ipsc;
} psca_;

#define psca_1 psca_

struct {
    real gamma[6];
} a11_;

#define a11_1 a11_

struct {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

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

/* Table of constant values */

static integer c__4 = 4;
static integer c__5 = 5;

/* ###f2var.for */
/* Subroutine */ int f2var_(void)
{
    /* Initialized data */

    static real xf1 = 1.1f;
    static real delz = 2.f;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double log(doublereal);

    /* Local variables */
    static real z__, ec, fc, dh;
    static integer ii;
    static real hm, hn, ym, yn, zn, sz, fc1, dhn, rfn, ret, rft, fcec, ffec, 
	    zmax, y1max;
    extern /* Subroutine */ int versy_(integer *, integer *, integer *);

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES THE F2 LAYER PARAMETERS */

    i__1 = ron_1.km;
    for (ii = 1; ii <= i__1; ++ii) {
/* .....EVALUATE M(3000) AND CRITICAL FREQUENCY */
	versy_(&c__4, &c__5, &ii);
/* .....F2M3(II) IS THE F2 LAYER M(3000) FACTOR */
/* .....HPF2(II) IS THE VIRTUAL HEIGHT AT 0.834 CRITICAL FREQUENCY */
	mfac_1.f2m3[ii - 1] = a11_1.gamma[4];
	mfac_1.hpf2[ii - 1] = 1490.f / a11_1.gamma[4] - 176.f;
	ron_1.fi[ii * 3 - 1] = (a11_1.gamma[3] + geog_1.gyz[ii - 1] * .5f) * 
		psca_1.psc[2];
	zmax = mfac_1.zenmax[ii - 1];
	z__ = mfac_1.zenang[ii - 1];
/* .....F1 MUST BE LESS THAN F2 */
/* Computing MIN */
	r__1 = ron_1.fi[ii * 3 - 2], r__2 = ron_1.fi[ii * 3 - 1] - .2f;
	ron_1.fi[ii * 3 - 2] = min(r__1,r__2);
	fc = ron_1.fi[ii * 3 - 1] * .834f;
	ec = ron_1.fi[ii * 3 - 3];
	fcec = fc / ec;
	fcec = max(fcec,1.1f);
/* .....E LAYER RETARDATION */
	ret = fcec * (real)log((real)((fcec + 1.f) / (fcec - 1.f)));
	ret = (ret - 2.f) * ron_1.yi[ii * 3 - 3];
	fc1 = ron_1.fi[ii * 3 - 2];
	if (fc1 <= 0.f) {
	    goto L120;
	} else {
	    goto L110;
	}
L110:
	ffec = fc / fc1;
/*  FORCE MERGER OF F1 LAYER INTO F2 LAYER. */
/* .....CHECK IF F1 IS AT TWILIGHT */
	if (zmax - delz - z__ >= 0.f) {
	    goto L210;
	} else {
	    goto L215;
	}
/*  NO PROBLEM. */
L210:
	ffec = max(ffec,xf1);
	rft = ffec * (real)log((real)((ffec + 1.f) / (ffec - 1.f)));
	rft = ron_1.yi[ii * 3 - 2] * .5f * (rft - 2.f);
	goto L115;
/* NEAR DAY-NIGHT,CORRECT HI(2,II) AND RETARDATION. */
/* .....FORCE F1 UP INTO F2 AND RETARDATION TO ZERO FROM ZN TO ZMAX */
L215:
	ffec = max(ffec,xf1);
	zn = zmax - delz;
	hn = zn * .6428f + 165.f;
	yn = hn * (ron_1.yi[ii * 3 - 2] / ron_1.hi[ii * 3 - 2]);
	rfn = ffec * (real)log((real)((ffec + 1.f) / (ffec - 1.f)));
	rfn = yn * .5f * (rfn - 2.f);
	sz = (z__ - zn) / delz;
	rft = rfn * (1.f - sz);
/*  F2 WITHOUT F1. */
	hm = mfac_1.hpf2[ii - 1] - ret;
	ym = hm / geog_1.rat[ii - 1];
	dhn = hm - ym - (hn - yn);
	if (dhn <= 0.f) {
	    goto L115;
	} else {
	    goto L220;
	}
/* .....BOTTOM OF F1 GOES TO BOTTOM OF F2 */
L220:
	dh = dhn * (1.f - sz);
	ron_1.hi[ii * 3 - 2] = hm - ym - dh + ron_1.yi[ii * 3 - 2];
	if (fc1 - fc <= 0.f) {
	    goto L115;
	} else {
	    goto L225;
	}
/*  F1 IS ALSO CLOSE TO F2 IN FREQUENCY, FORCE F1 YM TO F2 YM. */
L225:
	y1max = yn + (ym - yn) * (fc1 / ron_1.fi[ii * 3 - 1] - .834f) / .166f;
	ron_1.yi[ii * 3 - 2] = yn + (y1max - yn) * sz;
	ron_1.hi[ii * 3 - 2] = hm - ym - dh + ron_1.yi[ii * 3 - 2];
L115:
	ret += rft;
L120:
	ron_1.hi[ii * 3 - 1] = mfac_1.hpf2[ii - 1] - ret;
	ron_1.yi[ii * 3 - 1] = ron_1.hi[ii * 3 - 1] / geog_1.rat[ii - 1];
/* L125: */
    }
    return 0;
} /* f2var_ */

