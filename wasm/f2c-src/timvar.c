/* ./voacapw/timvar.f -- translated by f2c (version 20200916).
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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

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
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

/* Table of constant values */

static integer c__8 = 8;

/* ###timvar.for */
/* Subroutine */ int timvar_(void)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    double sin(doublereal), cos(doublereal), acos(doublereal), exp(doublereal)
	    ;

    /* Local variables */
    static real z__;
    static integer ii;
    static real gm, ym, abi, ssl, ssp, cenlg, clock, cycen;
    extern /* Subroutine */ int noisy_(integer *, real *, real *, real *), 
	    ef1var_(real *, integer *);
    static real cencat, cendog, cenlat;

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES THE ZENITH ANGLE, RATIO OF F2 LAYER HEIGHT */
/*     OF MAXIMUM TO SEMITHICKNESS AND ABSORPTION INDEX. */
/*     SUBROUTINE EF1VAR IS CALLED TO EVALUATE THE E AND F1 PARAMETERS */

/* .....LONGITUDE OF NOON */
    ssl = (180.f - time_1.gmt * 15.f) * con_1.d2r;
    if (ron_1.km < 1) {
	goto L160;
    }
    i__1 = ron_1.km;
    for (ii = 1; ii <= i__1; ++ii) {
/* .....SAMPLE AREA LONGITUDE AND LATITUDE */
	cenlg = ron_1.clong[ii - 1];
	cenlat = ron_1.clat[ii - 1];
	cendog = (r__1 = cenlat - con_1.d2r * ssp_1.sun[(ssp_1.month << 1) - 
		2], abs(r__1));
/* .....SSP IS THE LATITUDE OF THE SUBSOLAR POINT */
	ssp = ssp_1.sun[(ssp_1.month << 1) - 1] * con_1.d2r;
	cencat = (r__1 = cenlat - ssp, abs(r__1));
	if (cendog - cencat <= 0.f) {
	    goto L105;
	} else {
	    goto L100;
	}
/* .....SSP IS THE LATITUDE OF THE SUBSOLAR POINT */
L100:
	ssp = ssp_1.sun[(ssp_1.month << 1) - 2] * con_1.d2r;
L105:
	clock = time_1.gmt + cenlg / .261799387f;
	if (24.f - clock >= 0.f) {
	    goto L115;
	} else {
	    goto L110;
	}
L110:
	clock += -24.f;
	goto L125;
L115:
	if (clock <= 0.f) {
	    goto L120;
	} else {
	    goto L125;
	}
L120:
	clock += 24.f;
/* .....CLCK(II) IS LOCAL MEAN TIME */
L125:
	geog_1.clck[ii - 1] = clock;
	z__ = cenlg - ssl;
	cycen = (real)sin(cenlat) * (real)sin(ssp) + (real)cos(cenlat) * (
		real)cos(ssp) * (real)cos(z__);
/* .....CYCEN IS THE ZENITH ANGLE */
	cycen = (real)acos(cycen);
/* .....EVALUATE THE E AND F1 LAYER PARAMETERS */
	ef1var_(&cycen, &ii);
/* .....GLAT(II) IS THE GEOMAGNETIC LATITUDE */
	gm = (r__1 = ron_1.glat[ii - 1], abs(r__1)) * con_1.r2d - 45.f;
	z__ = cycen * con_1.r2d;
	if (clock - 12.f >= 0.f) {
	    goto L140;
	} else {
	    goto L135;
	}
L135:
	z__ = -z__;
L140:
	z__ += 180.f;
/* .....EVALUATE RATIO MAP */
	noisy_(&c__8, &gm, &z__, &ym);
	if (ym - 2.f >= 0.f) {
	    goto L150;
	} else {
	    goto L145;
	}
L145:
	ym = 2.f;
/* .....RAT(II) IS RATIO OF F2 HEIGHT OF MAXIMUM IONIZATION TO SEMITHICK */
/* .....ABIY(II) IS ABSORPTION INDEX AS RELATED TO E LAYER CRITICAL FREQ */
L150:
	geog_1.rat[ii - 1] = ym;
	abi = (real)exp((real)(ron_1.fi[ii * 3 - 3] * .8445f - 2.937f)) - 
		.04f;
	geog_1.abiy[ii - 1] = abi;
/* L155: */
    }
L160:
    return 0;
} /* timvar_ */

