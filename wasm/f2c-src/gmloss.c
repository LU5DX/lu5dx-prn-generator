/* ./voacapw/gmloss.f -- translated by f2c (version 20200916).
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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

struct {
    real delfx[135]	/* was [45][3] */, hpflx[135]	/* was [45][3] */, 
	    htflx[135]	/* was [45][3] */, gdflx[135]	/* was [45][3] */, 
	    fvflx[135]	/* was [45][3] */, dskpkm[3], delskp[3], hpskp[3], 
	    htskp[3], dmaxkm[3], fvskp[3];
    integer iskp[3], imode[135]	/* was [45][3] */;
    real afflx[135]	/* was [45][3] */, delpen[15]	/* was [3][5] */, gml[
	    135]	/* was [45][3] */, fhp[135]	/* was [45][3] */;
} reflx_;

#define reflx_1 reflx_

struct {
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

/* ###gmloss.for */
/* Subroutine */ int gmloss_(void)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer k, ia, jj, im;
    extern /* Subroutine */ int settxr_(void);

/* -------------------------------- */

/*     THIS SUBROUTINE CALCULATES THE GAIN MINUS LOSS FUNCTION */

/* .....PRESET ALL ARRAYS */
    for (im = 1; im <= 7; ++im) {
	zon_1.obf[im - 1] = 1e3f;
	zon_1.adv[im - 1] = 1e3f;
	zon_1.fslos[im - 1] = 1e3f;
	zon_1.tloss[im - 1] = 1e3f;
	zon_1.abps[im - 1] = 1e3f;
	zon_1.eff[im - 1] = 0.f;
	zon_1.grlos[im - 1] = 1e3f;
	zon_1.rgain[im - 1] = 0.f;
	zon_1.tgain[im - 1] = 0.f;
	zon_1.hn[im - 1] = -1.f;
	zon_1.prob[im - 1] = .001f;
	zon_1.crel[im - 1] = .001f;
	zon_1.rely[im - 1] = .001f;
	zon_1.spro[im - 1] = .001f;
	zon_1.fldst[im - 1] = -1e3f;
	zon_1.sigpow[im - 1] = -1e3f;
	zon_1.sn[im - 1] = -1e3f;
	zon_1.timed[im - 1] = -1.f;
	zon_1.hp[im - 1] = -1.f;
	zon_1.b[im - 1] = -1.f;
	zon_1.nmode[im - 1] = 5;
/* L240: */
    }
/* .....TRANSMITTER/RECEIVER ENDS */
    settxr_();
    for (jj = 1; jj <= 2; ++jj) {
	k = frq_1.itxrcp[jj - 1];
	i__1 = losx_1.iaftxr[k - 1];
	for (ia = 1; ia <= i__1; ++ia) {
/* .....AT LEAST AN OVER THE MUF */
	    if (reflx_1.hpflx[ia + k * 45 - 46] - 70.f >= 0.f) {
		goto L105;
	    } else {
		goto L110;
	    }
L105:
	    if (reflx_1.delfx[ia + k * 45 - 46] - don_1.amind >= 0.f) {
		goto L106;
	    } else {
		goto L110;
	    }
/* .....GAIN-LOSS, TRANSMITTER /RECEIVER ENDS */
L106:
	    lpath_1.txrgml[ia + jj * 45 - 46] = losx_1.tgainx[ia + k * 45 - 
		    46] - (losx_1.andvx[ia + k * 45 - 46] + losx_1.advx[ia + 
		    k * 45 - 46]);
L110:
	    ;
	}
/* L120: */
    }
    return 0;
} /* gmloss_ */

