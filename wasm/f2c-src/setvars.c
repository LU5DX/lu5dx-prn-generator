/* ./voacapw/setvars.f -- translated by f2c (version 20200916).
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
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[60060]	/* was [30][91][22] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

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
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

/* Subroutine */ int setvars_(void)
{
    static integer i__, j, k;
    static real zero;

/* -------------------------------- */
/*  set variables we have found are undefined */
/* ------------------------------------------------------------------------ */
    zero = 0.f;
    cantenna_1.numants = 0;
    for (i__ = 1; i__ <= 5; ++i__) {
/* L10: */
	geog_1.artic[i__ - 1] = zero;
    }
    for (j = 1; j <= 5; ++j) {
	for (i__ = 1; i__ <= 30; ++i__) {
	    ron_1.htrue[i__ + j * 30 - 31] = zero;
	    ron_1.fvert[i__ + j * 30 - 31] = zero;
	    ron_1.afac[i__ + j * 30 - 31] = zero;
/* L20: */
	    ron_1.hprim[i__ + j * 30 - 31] = zero;
	}
    }
    for (k = 1; k <= 5; ++k) {
	for (j = 1; j <= 30; ++j) {
	    for (i__ = 1; i__ <= 40; ++i__) {
/* L30: */
		rays_1.ifob[i__ + (j + k * 30) * 40 - 1241] = zero;
	    }
	}
    }
    inform_1.ihshr = 0;
    inform_1.ihlng = 0;
    for (i__ = 1; i__ <= 7; ++i__) {
	zon_1.hp[i__ - 1] = zero;
	zon_1.rely[i__ - 1] = zero;
	zon_1.hn[i__ - 1] = zero;
	zon_1.nmode[i__ - 1] = 0;
	zon_1.sn[i__ - 1] = zero;
	zon_1.fldst[i__ - 1] = zero;
	zon_1.sigpow[i__ - 1] = zero;
	zon_1.b[i__ - 1] = zero;
	zon_1.timed[i__ - 1] = zero;
	zon_1.abps[i__ - 1] = zero;
	zon_1.prob[i__ - 1] = zero;
	zon_1.rgain[i__ - 1] = zero;
	zon_1.tgain[i__ - 1] = zero;
	zon_1.fslos[i__ - 1] = zero;
	zon_1.spro[i__ - 1] = zero;
	zon_1.eff[i__ - 1] = zero;
	zon_1.grlos[i__ - 1] = zero;
	zon_1.adv[i__ - 1] = zero;
	zon_1.obf[i__ - 1] = zero;
/* L40: */
	zon_1.crel[i__ - 1] = zero;
    }
    return 0;
} /* setvars_ */

