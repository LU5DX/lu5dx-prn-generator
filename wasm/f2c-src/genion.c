/* ./voacapw/genion.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__50 = 50;
static integer c__1 = 1;
static integer c__3 = 3;

/* ###genion.for */
/* Subroutine */ int genion_(integer *k)
{
    /* Initialized data */

    static real hte[10] = { 70.f,84.51f,88.52f,93.f,94.26f,95.71f,97.68f,
	    100.27f,104.22f,107.19f };
    static real hpe[10] = { 70.f,87.4f,94.f,98.68f,100.2f,102.65f,107.15f,
	    113.74f,125.25f,140.03f };

    /* Builtin functions */
    double sqrt(doublereal);

    /* Local variables */
    static integer if__;
    static real fn, fex;
    extern real pen_(integer *, integer *, real *);
    static real hpx, htx, fxx, fdif;
    extern real xlin_(real *, real *, real *, integer *, integer *), bendy_(
	    integer *, integer *, real *);
    extern /* Subroutine */ int gethp_(real *, real *, real *);
    static real xtail;

/* -------------------------------- */
/*  THIS SECTION WILL GENERATE AN ELECTRON DENSITY PROFILE, AN IONOGRAM, */
/*  A REFLECTRIX,TABLE OF OBLIQUE FREQUENCIES AND DISTANCES AT SPECIFIED */
/*  ANGLES,ORDINARY MODE ONLY */

/*     HTR(50,3)  TRUE HEIGHT PROFILE FOR ELECTRON DENSITY PROFILE -- KM */
/*     FNSQ(50,3) ELECTRON DENSITY AS PLASMA FREQUENCY -- (MHZ)**2 */
/*     FVERT(30,5) VERTICAL SOUNDING FREQUENCY--MHZ */
/*     HTRUE(30,5) TRUE HEIGHT OF REFLECTION--KM */
/*     HPRIM(30,5) VIRTUAL HEIGHT OF REFLECTION--KM */

/*     IFOB(40,30,5) OBLIQUE OPERATING FREQUENCY -- HZ */
/*     IDIST(40,30,5) PATH DISTANCE -- KM */
/*     ANG(40)  ELEVATION ANGLE -- DEGREES */

/* .....TRUE AND VIRTUAL HEIGHTS FOR E LAYER WITH 110 AND 20 AS PARAMETERS */
/*  SAMPLE VERTICAL SOUNDING  FREQUENCIES */
/* D-E  REGION TAIL */
/*   XTAIL MUST AGREE WITH LECDEN */
    xtail = .85f;
    fex = ron_1.fi[*k * 3 - 3] * (real)sqrt((real)(1.f - xtail * xtail));
    ron_1.fvert[*k * 30 - 30] = .01f;
    ron_1.fvert[*k * 30 - 27] = fex;
    fdif = (ron_1.fvert[*k * 30 - 27] - ron_1.fvert[*k * 30 - 30]) / 3.f;
    ron_1.fvert[*k * 30 - 29] = ron_1.fvert[*k * 30 - 30] + fdif;
    ron_1.fvert[*k * 30 - 28] = ron_1.fvert[*k * 30 - 29] + fdif;
/*  E REGION NOSE */
/* .....GUESS FOR E MUF */
    ron_1.fvert[*k * 30 - 22] = ron_1.fi[*k * 3 - 3] * .957f;
    ron_1.fvert[*k * 30 - 21] = ron_1.fi[*k * 3 - 3] * .99f;
    fdif = (ron_1.fvert[*k * 30 - 22] - ron_1.fvert[*k * 30 - 27]) / 5.f;
    ron_1.fvert[*k * 30 - 26] = ron_1.fvert[*k * 30 - 27] + fdif;
    ron_1.fvert[*k * 30 - 25] = ron_1.fvert[*k * 30 - 26] + fdif;
    ron_1.fvert[*k * 30 - 24] = ron_1.fvert[*k * 30 - 25] + fdif;
    ron_1.fvert[*k * 30 - 23] = ron_1.fvert[*k * 30 - 24] + fdif;
/* .....E - F CUSP */
    ron_1.fvert[*k * 30 - 20] = ron_1.fi[*k * 3 - 3] * 1.05f;
/* .....F REGION NOSE */
    ron_1.fvert[*k * 30 - 1] = ron_1.fi[*k * 3 - 1] * .99f;
    ron_1.fvert[*k * 30 - 2] = ron_1.fi[*k * 3 - 1] * .98f;
    ron_1.fvert[*k * 30 - 3] = ron_1.fi[*k * 3 - 1] * .96f;
    ron_1.fvert[*k * 30 - 4] = ron_1.fi[*k * 3 - 1] * .92f;
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L385;
    } else {
	goto L400;
    }
/*   F2 LAYER, NO F1 LAYER */
L385:
    fdif = (ron_1.fvert[*k * 30 - 4] - ron_1.fvert[*k * 30 - 20]) / 16.f;
    for (if__ = 12; if__ <= 26; ++if__) {
/* L395: */
	ron_1.fvert[if__ + *k * 30 - 31] = ron_1.fvert[if__ - 1 + *k * 30 - 
		31] + fdif;
    }
    goto L425;
/*  F1 LAYER  AND F2 LAYER */
L400:
    ron_1.fvert[*k * 30 - 11] = ron_1.fi[*k * 3 - 2] * .99f;
    fdif = (ron_1.fvert[*k * 30 - 11] - ron_1.fvert[*k * 30 - 20]) / 9.f;
    for (if__ = 12; if__ <= 19; ++if__) {
/* L405: */
	ron_1.fvert[if__ + *k * 30 - 31] = ron_1.fvert[if__ - 1 + *k * 30 - 
		31] + fdif;
    }
/* .....F1 - F2 CUSP */
    ron_1.fvert[*k * 30 - 10] = ron_1.fi[*k * 3 - 2] * 1.01f;
    fdif = (ron_1.fvert[*k * 30 - 4] - ron_1.fvert[*k * 30 - 10]) / 6.f;
    for (if__ = 22; if__ <= 26; ++if__) {
/* L415: */
	ron_1.fvert[if__ + *k * 30 - 31] = ron_1.fvert[if__ - 1 + *k * 30 - 
		31] + fdif;
    }
L425:
/* .....DO FAST VERSION INTEGRATION BY DEFAULT */
    if (mfac_1.iedp >= 0) {
	goto L705;
    } else {
	goto L600;
    }
L600:


/*   INTEGRATE TO GET IONOGRAM,  NT-POINT GUASSIAN */

    for (if__ = 1; if__ <= 30; ++if__) {
/* .....VERTICAL SOUNDING FREQUENCY */
	fxx = ron_1.fvert[if__ + *k * 30 - 31];
	gethp_(&fxx, &hpx, &htx);
/* .....HPRIM(IF,K) IS THE VIRTUAL HEIGHT */
/* .....HTRUE(IF,K) IS THE TRUE HEIGHT */
	ron_1.hprim[if__ + *k * 30 - 31] = hpx;
	ron_1.htrue[if__ + *k * 30 - 31] = htx;
/* L640: */
    }
    goto L750;
L705:

/* FASTER VERSION, PARABOLIC E LAYER ( HI(1,K)=110.,YI(1,K)=20.) WITH */
/*  EXPONENTIAL TAIL. */

/* .....SAME AS CALL TO SUBROUTINE GETHP FOR DEFAULT E LAYER */
    for (if__ = 1; if__ <= 10; ++if__) {
	ron_1.htrue[if__ + *k * 30 - 31] = hte[if__ - 1];
	ron_1.hprim[if__ + *k * 30 - 31] = hpe[if__ - 1];
/* L710: */
    }
    for (if__ = 11; if__ <= 30; ++if__) {
	fn = ron_1.fvert[if__ + *k * 30 - 31] * ron_1.fvert[if__ + *k * 30 - 
		31];
/* .....TRUE HEIGHT BY TABLE LOOKUP */
	ron_1.htrue[if__ + *k * 30 - 31] = (real)xlin_(&fn, ron_1.fnsq, 
		ron_1.htr, &c__50, &c__1);
/* L715: */
    }
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L720;
    } else {
	goto L730;
    }
L720:
    for (if__ = 11; if__ <= 30; ++if__) {
/* .....BOTTOM OF F LAYER PLUS BENDING PLUS RETARDATION */
	fn = ron_1.fvert[if__ + *k * 30 - 31];
	ron_1.hprim[if__ + *k * 30 - 31] = ron_1.hi[*k * 3 - 1] - ron_1.yi[*k 
		* 3 - 1] + (real)bendy_(&c__3, k, &fn) + ((real)pen_(&c__1, k,
		 &fn) - ron_1.yi[*k * 3 - 3] * 2.f);
/* L725: */
    }
    goto L750;
L730:
/* .....THERE ARE TO MANY POSSIBILITIES WITH F1 PRESENT */
    for (if__ = 11; if__ <= 30; ++if__) {
	fxx = ron_1.fvert[if__ + *k * 30 - 31];
	gethp_(&fxx, &hpx, &htx);
	ron_1.hprim[if__ + *k * 30 - 31] = hpx;
/* L740: */
    }
L750:
    return 0;
} /* genion_ */

