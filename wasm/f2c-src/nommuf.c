/* ./voacapw/nommuf.f -- translated by f2c (version 20200916).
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
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

/* ###nommuf.for */
/* Subroutine */ int nommuf_(void)
{
    /* Initialized data */

    static real ae[7] = { -.01133200756f,.03761385053f,-.005038476266f,
	    2.624808315e-4f,-5.976618436e-6f,1.334494261e-7f,-4.368460907e-9f 
	    };
    static real af[7] = { .004699243101f,.002264634341f,9.202437332e-5f,
	    6.865259817e-5f,-9.985831104e-6f,4.49151441e-7f,-6.712654756e-9f }
	    ;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal), cos(doublereal), sin(doublereal);

    /* Local variables */
    static integer k;
    static real ec, arc, esd, hop, psi, cdel, elfc, flfc, tdel, dmax__, secp, 
	    fmuf, sphe, four, hpffy, fotfy;

/* -------------------------------- */

/*     THIS ROUTINE CALCULATES MUF FOR ALL LAYERS AND CIRCUIT MUF (NO ES) */
/*     BY THE MANUAL METHOD PROGRAMMED FOR COMPUTER USE */

    arc = don_1.gcdkm * .0062137f;

/* THIS IS THE MANUAL METHOD PROGRAMMED FOR COMPUTER USE. SEE NBS REPORT */
/* 7619. MAXIMUM USABLE FREQUENCY FACTORS USING A COMPLETE ELECTRON */
/* DENSITY PROFILES ARE IN SUBROUTINE CURMUF */


/*  E-F1 LAYER DISTANCE FACTOR */

    if (arc < 16.f) {
	elfc = ((((((ae[6] * arc + ae[5]) * arc + ae[4]) * arc + ae[3]) * arc 
		+ ae[2]) * arc + ae[1]) * arc + ae[0]) * arc + .2085f;
    } else {
	elfc = 1.02f;
    }

/*  F2  LAYER DISTANCE FACTOR */

    if (24.f <= arc) {
	flfc = 1.f;
    } else {
	flfc = ((((((af[6] * arc + af[5]) * arc + af[4]) * arc + af[3]) * arc 
		+ af[2]) * arc + af[1]) * arc + af[0]) * arc;
    }
    ec = 1e3f;
    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
/* E LAYER MUF */
	if (ec > ron_1.fi[k * 3 - 3]) {
	    ec = ron_1.fi[k * 3 - 3];
	}
/* L135: */
    }
    mufs_1.emuf[time_1.it - 1] = ec * 4.871f * elfc;
    mufs_1.f2muf[time_1.it - 1] = 1e3f;
/* F LAYER MUF */
    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
	four = mfac_1.f2m3[k - 1] * ron_1.fi[k * 3 - 1] * 1.1f;
	fmuf = ron_1.fi[k * 3 - 1] + flfc * (four - ron_1.fi[k * 3 - 1]);
	if (fmuf < mufs_1.f2muf[time_1.it - 1]) {
	    mufs_1.f2muf[time_1.it - 1] = fmuf;
	}
/* L145: */
    }
/*  NO SEPERATE F1 */
    mufs_1.f1muf[time_1.it - 1] = -1.f;
/*  CIRCUIT MUF */
    if (mufs_1.emuf[time_1.it - 1] >= mufs_1.f2muf[time_1.it - 1]) {
	mufs_1.allmuf[time_1.it - 1] = mufs_1.emuf[time_1.it - 1];
    } else {
	mufs_1.allmuf[time_1.it - 1] = mufs_1.f2muf[time_1.it - 1];
    }
    fotfy = mufs_1.f2muf[time_1.it - 1] * .85f;
/* Computing MAX */
    r__1 = fotfy, r__2 = mufs_1.emuf[time_1.it - 1];
    mufs_1.fot[time_1.it - 1] = max(r__1,r__2);
    hpffy = mufs_1.f2muf[time_1.it - 1] * 1.15f;
/* Computing MAX */
    r__1 = hpffy, r__2 = mufs_1.emuf[time_1.it - 1];
    mufs_1.hpf[time_1.it - 1] = max(r__1,r__2);
    mufs_1.esmuf[time_1.it - 1] = 1e3f;

/* SPORADIC E  MUF, PROBABILITY  OF REFLECTION IS 0.5 */

    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
	if (es_1.fs[k * 3 - 2] <= 0.f) {
	    goto L170;
	}
	dmax__ = (real)sqrt(es_1.hs[k - 1]) * 225.f;
	hop = don_1.gcdkm / dmax__ + 1.f;
	psi = don_1.gcd * .5f / hop;
	tdel = ((real)cos(psi) - con_1.rz / (con_1.rz + es_1.hs[k - 1])) / (
		real)sin(psi);
	cdel = 1.f / (real)sqrt((real)(tdel * tdel + 1.f));
	sphe = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
	esd = es_1.fs[k * 3 - 2] * secp;
	if (mufs_1.esmuf[time_1.it - 1] > esd) {
	    mufs_1.esmuf[time_1.it - 1] = esd;
	}
L170:
	;
    }
    return 0;
} /* nommuf_ */

