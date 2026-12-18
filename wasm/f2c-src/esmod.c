/* ./voacapw/esmod.f -- translated by f2c (version 20200916).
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
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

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
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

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
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

/* Table of constant values */

static doublereal c_b5 = 1.98;
static integer c__4 = 4;
static doublereal c_b8 = -.7;
static integer c__1 = 1;
static integer c__2 = 2;

/* ###esmod.for */
/* Subroutine */ int esmod_(void)
{
    /* System generated locals */
    integer i__1, i__2;
    real r__1;
    doublereal d__1;

    /* Builtin functions */
    double asin(doublereal), pow_dd(doublereal *, doublereal *), cos(
	    doublereal), sin(doublereal), atan(doublereal), r_lg10(real *), 
	    sqrt(doublereal), log(doublereal), pow_ri(real *, integer *);

    /* Local variables */
    static integer k;
    static real y, ac;
    static integer ih, ig, is;
    static real gp, ps, yg, del;
    static integer iht;
    static real psi, esd, hop, adx, ref;
    static integer igx;
    static real xkm, adel, cdel, geff;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static integer ihop;
    static real ghop, thet, tans, secs, path, sinp, cosp, pros, refl, refu, 
	    sdmax;
    static integer ihsrt, ihstp;
    static real sflos, sabps, dummy, steff, xtlos;
    extern real pwrdb_(real *);
    static real fsdead, srgain, stgain, sfvmod;
    extern real prbmuf_(real *, real *, real *, integer *);
    static real sgrlos;

/* -------------------------------- */

/*     THIS ROUTINE FINDS SPORADIC E MODE AND LOSS INFORMATION */
/*     (SAME AS SUBROUTINE REGMOD FOR THE OTHER LAYERS) */

/* AC(3) IS ABSORPTION LOSS FACTOR, SEE LUFFY. */
/* BC(3) IS DENOMINATOR OF LOSS FACTOR. */

/* ES MODES */
/*     ONE SAMPLE MODEL */
    k = 1;
/* .....SELECT SAMPLE AREA - ALL MODES WILL BE AT LEAST THIS GOOD */
    i__1 = ron_1.km;
    for (is = 1; is <= i__1; ++is) {
	if (es_1.fs[k * 3 - 2] - es_1.fs[is * 3 - 2] <= 0.f) {
	    goto L95;
	} else {
	    goto L90;
	}
L90:
	k = is;
L95:
	;
    }
/* .....MAPS ARE ES OR E - DO NOT USE AT LOW END */
    fsdead = (real) rays_1.ifob[(frq_1.jmode * 30 + 3) * 40 - 1240];
    fsdead /= 1e3f;
    fsdead = min(fsdead,3.f);
/* .....ONLY 2 ES MODES - PRESET ARRAYS */
    for (iht = 4; iht <= 5; ++iht) {
	zon_1.obf[iht - 1] = 1e3f;
	zon_1.adv[iht - 1] = 1e3f;
	zon_1.fslos[iht - 1] = 1e3f;
	zon_1.tloss[iht - 1] = 1e3f;
	zon_1.abps[iht - 1] = 1e3f;
	zon_1.eff[iht - 1] = 0.f;
	zon_1.grlos[iht - 1] = 1e3f;
	zon_1.rgain[iht - 1] = 0.f;
	zon_1.tgain[iht - 1] = 0.f;
	zon_1.hn[iht - 1] = -1.f;
	zon_1.prob[iht - 1] = .001f;
	zon_1.crel[iht - 1] = -1e3f;
	zon_1.rely[iht - 1] = .001f;
	zon_1.spro[iht - 1] = .001f;
	zon_1.fldst[iht - 1] = -1e3f;
	zon_1.sigpow[iht - 1] = -1e3f;
	zon_1.sn[iht - 1] = -1e3f;
	zon_1.hp[iht - 1] = -1.f;
	zon_1.b[iht - 1] = -1.f;
	zon_1.nmode[iht - 1] = 5;
	zon_1.tllow[iht - 1] = 10.f;
	zon_1.timed[iht - 1] = -1.f;
	zon_1.tlhgh[iht - 1] = 10.f;
/* L97: */
    }
    if (frq_1.freq <= fsdead) {
	return 0;
    }
    if (es_1.fs[k * 3 - 2] <= 0.f) {
	return 0;
    }
/* .....VIRTUAL HEIGHTS SAME AS TRUE HEIGHTS */
    sdmax = con_1.rz * 2.f * (con_1.pio2 - (real)asin((real)(1.f / (es_1.hs[k 
	    - 1] / con_1.rz + 1.f))));
    ihsrt = don_1.gcdkm / sdmax + 1.f;
    ihstp = 2;
/* .....DO ONLY 2 Es HOPS */
    if (ihsrt > 2) {
	return 0;
    }
    ih = 3;
/* .....ABSORPTION LOSS - F2 MODE */
    d__1 = (doublereal) (frq_1.freq + geog_1.gyz[k - 1]);
    ac = sigd_1.acav * 677.2f / ((real)pow_dd(&d__1, &c_b5) + 10.2f);
    i__1 = ihstp;
    for (ihop = ihsrt; ihop <= i__1; ++ihop) {
	++ih;
	gp = (real) ihop;
	ghop = don_1.gcd / gp;
	thet = ghop * .5f;
	tans = (real)sin(thet) / (1.f - (real)cos(thet) + es_1.hs[k - 1] / 
		con_1.rz);
	psi = (real)atan(tans);
	secs = 1.f / (real)cos(psi);
	sfvmod = frq_1.freq / secs;
/* .....MUF AT THIS HOP DISTANCE */
	esd = es_1.fs[k * 3 - 2] * secs;
	del = con_1.pio2 - thet - psi;
	cdel = (real)cos(del);
	adel = del * con_1.r2d;
	if (adel < don_1.amind) {
	    goto L150;
	}
/* .....GROUP PATH */
	path = (real)sin((real)(ghop * .5f)) * 2.f * (con_1.rz + es_1.hs[k - 
		1]) / cdel;
	hop = (real) ihop;
	path = hop * path;
/* .....FREE SPACE LOSS */
	r__1 = path * frq_1.freq;
	sflos = (real)r_lg10(&r__1) * 20.f + 32.45f;
	sinp = con_1.rz * cdel / (con_1.rz + 100.f);
	cosp = (real)sqrt((real)(1.f - sinp * sinp));
	sabps = ac / cosp;
	adx = 0.f;
/* .....CHECK IF Es LAYER < E LAYER (IF YES REMOVE E LAYER BENDING ABOVE HS) */
	if (ron_1.fi[k * 3 - 3] > sfvmod) {
	    adx = sigd_1.afe + sigd_1.bfe * (real)log((real)(sfvmod / 
		    ron_1.fi[k * 3 - 3]));
	}
	sabps += adx;
/* .....PROBABILITY OF REFLECTION */
	dummy = mufs_1.ymuf[3];
	pros = (real)prbmuf_(&frq_1.freq, &esd, &dummy, &c__4);
/* .....LIMIT LOSS */
	pros = min(pros,.9f);
	d__1 = (doublereal) pros;
	ref = (real)pow_dd(&d__1, &c_b8) * 8.9136f;
/* .....LOWER DECILE FOR LOSS USE FOT */
	esd = es_1.fs[k * 3 - 3] * secs;
	dummy = mufs_1.yfot[3];
	ps = (real)prbmuf_(&frq_1.freq, &esd, &dummy, &c__4);
	ps = min(ps,.9f);
	d__1 = (doublereal) ps;
	refl = (real)pow_dd(&d__1, &c_b8) * 8.9136f;
/* .....UPPER DECILE -   HPF */
	esd = es_1.fs[k * 3 - 1] * secs;
	dummy = mufs_1.yhpf[3];
	ps = (real)prbmuf_(&frq_1.freq, &esd, &dummy, &c__4);
	ps = min(ps,.9f);
	d__1 = (doublereal) ps;
	refu = (real)pow_dd(&d__1, &c_b8) * 8.9136f;
/* .....LOWER DECILE WITH AURORAL */
	zon_1.tllow[ih - 1] = sigd_1.dsl + hop * (refl - ref);
/* .....UPPER DECILE WITH AURORAL */
	zon_1.tlhgh[ih - 1] = sigd_1.dsu + hop * (ref - refu);
/* .....MAXIMUM OBSERVED IS 25. */
/* Computing MIN */
	r__1 = zon_1.tllow[ih - 1];
	zon_1.tllow[ih - 1] = min(r__1,25.f);
/* Computing MIN */
	r__1 = zon_1.tlhgh[ih - 1];
	zon_1.tlhgh[ih - 1] = min(r__1,25.f);
	y = 0.f;
/* .....GROUND LOSS */
	i__2 = ron_1.km;
	for (ig = 1; ig <= i__2; ++ig) {
	    igx = -ig;
	    gain_(&igx, &del, &frq_1.freq, &yg, &geff);
/* L130: */
	    y += yg;
	}
	xkm = (real) ron_1.km;
	sgrlos = y / xkm;
/* .....ANTENNAS */
/* 125PC      if(MSPEC.ne.125)then */
	gain_(&c__1, &del, &frq_1.freq, &stgain, &steff);
	gain_(&c__2, &del, &frq_1.freq, &srgain, &dummy);
	zon_1.eff[ih - 1] = dummy;
/* 125PC      else */
/* .......set gains and EFF to 0 dB or unity */
/* 125PC        stgain=0. */
/* 125PC        srgain=0. */
/* 125PC        EFF(ih)=0. */
/* 125PC      ENDIF */
	xtlos = sflos + hop * (sabps + ref + adx) + (hop - 1.f) * sgrlos - 
		srgain - stgain + sigd_1.asm__;
/* .....FIELD STRENGTH */
	zon_1.fldst[ih - 1] = (real)pwrdb_(&frq_1.freq) + 107.2f + (real)
		r_lg10(&frq_1.freq) * 20.f - xtlos - srgain;
/* .....MEDIAN SIGNAL POWER */
	zon_1.sigpow[ih - 1] = (real)pwrdb_(&frq_1.freq) - xtlos;
	dummy = mufs_1.ymuf[3];
	pros = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &c__4);
	iht = ih;
/* .....OBSCURATION FOR F LAYER NOT USED */
	d__1 = (doublereal) pros;
	zon_1.obf[iht - 1] = (real)pow_dd(&d__1, &c_b8) * 8.9136f;
/* .....DEVIATION LOSS */
	zon_1.adv[iht - 1] = 0.f;
/* .....FREE SPACE */
	zon_1.fslos[iht - 1] = sflos;
/* .....MEDIAN TRANSMISSION LOSS */
	zon_1.tloss[iht - 1] = xtlos;
/* .....ABSORPTION LOSS */
	zon_1.abps[iht - 1] = ac / cosp + adx;
/* .....GROUND LOSS */
	zon_1.grlos[iht - 1] = sgrlos;
/* .....ANTENNA GAINS */
	zon_1.rgain[iht - 1] = srgain;
	zon_1.tgain[iht - 1] = stgain;
	zon_1.hn[iht - 1] = hop;
/* .....SIGNAL POWER */
	zon_1.sigpow[iht - 1] = (real)pwrdb_(&frq_1.freq) - xtlos;
/* .....SIGNAL-TO-NOISE RATIO */
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------            SN    (IHT) = SIGPOW(IHT) - RCNSE */
	zon_1.sn[iht - 1] = zon_1.sigpow[iht - 1] - anois_1.rcnse - zon_1.eff[
		iht - 1];
/* .....HEIGHT */
	zon_1.hp[iht - 1] = es_1.hs[k - 1];
/* .....RADIATION ANGLE */
	zon_1.b[iht - 1] = adel;
/* .....MODE */
	zon_1.nmode[iht - 1] = 4;
/* .....F. DAYS */
	zon_1.prob[iht - 1] = (real)pow_ri(&pros, &ihop);
/* .....TIME DELAY */
	zon_1.timed[iht - 1] = path / con_1.vofl;
L150:
	;
    }
    return 0;
} /* esmod_ */

