/* ./voacapw/serprb.f -- translated by f2c (version 20200916).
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
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sygu, sygl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real abps[20], crel[20], fldst[20], hn[20], hp[20], prob[20], rely[20], 
	    rgain[20], sigpow[20], sn[20], spro[20], tgain[20], timed[20], 
	    tloss[20], b[20], fslos[20], grlos[20], adv[20], obf[20];
    integer nmode[20];
    real tllow[20], tlhgh[20], eff[20];
    integer nrel, nmmod;
} allmode_;

#define allmode_1 allmode_

/* ###serprb.for */
/* Subroutine */ int serprb_(integer *if__)
{
    /* Initialized data */

    static real tme[10] = { 0.f,.1257f,.2533f,.3853f,.5244f,.6745f,.8416f,
	    1.0364f,1.2815f,1.6449f };
    static real dr = 2.f;

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    double sqrt(doublereal);

    /* Local variables */
    static integer i__;
    static real z__, dn;
    static integer im;
    static real ds, dno, dso;
    static integer itm;
    static real xlh, tmx, d10sa[20], d50sa[20];
    static integer imax;
    static real amxx;
    extern real fnorml_(real *);

/* -------------------------------- */

/*     THIS ROUTINE FINDS THE SERVICE PROBABILITY */

/*     THIS ROUTINE HAS NOT BEEN REVISED TO USE SUMMED SIGNAL */
/*     TLLOW(IM) = DBLOSL(IF) */
/*     SN(IM) = SNDB(IF) */
/*     TLHGH(IM) = DBLOSU(IF) */
/*     IM = IF */
/*     DO ONLY ONCE FOR IF */

/* .....NORMAL DISTRIBUTION */
/* .....DR IS THE PREDICTION ERROR IN RSN, REQUIRED SNR */
    ton_1.spr = 0.f;
/* .....LUFP IS THE REQUIRED RELIABILITY */
    itm = (i__1 = ion_1.lufp - 50, abs(i__1)) / 5 + 1;
    itm = min(itm,10);
    tmx = tme[itm - 1];
/* .....BEGINNING OF FINDING THE SERVICE PROBABILITY FOR EACH MODE */
    i__1 = allmode_1.nmmod;
    for (im = 1; im <= i__1; ++im) {
	if (allmode_1.hp[im - 1] <= 70.f) {
/*  set default for no mode */
	    allmode_1.spro[im - 1] = .001f;
	    d10sa[im - 1] = 0.f;
	    d50sa[im - 1] = 0.f;
	    goto L145;
	}
	if (ion_1.lufp >= 50) {
	    dn = tmx * anois_1.du / con_1.dcl;
/*  DN is the noise */
	    ds = tmx * allmode_1.tllow[im - 1] / con_1.dcl;
/*  DS is the signal */
	    xlh = -1.f;
/* .....SIGNAL PREDICTION ERROR */
	    dso = tmx * ton_1.sus;
	    dno = tmx * anois_1.sygu / con_1.dcl;
	} else {
	    dn = tmx * anois_1.dl / con_1.dcl;
/*  DN is the noise */
	    ds = tmx * allmode_1.tlhgh[im - 1] / con_1.dcl;
/*  DS is the signal */
	    xlh = 1.f;
	    dso = tmx * ton_1.sls;
	    dno = tmx * anois_1.sygl / con_1.dcl;
	}
/* .....D10S IS THE LOWER DECILE */
/* .....D50S IS THE MEDIAN */
/* .....D90S IS THE UPPER DECILE */
	d50sa[im - 1] = (real)sqrt((real)(dn * dn + ds * ds));
	d10sa[im - 1] = d50sa[im - 1] + (real)sqrt((real)(anois_1.sigm * 
		anois_1.sigm + ton_1.ads * ton_1.ads + dno * dno + dso * dso 
		+ dr * dr));
	d50sa[im - 1] = allmode_1.sn[im - 1] + xlh * d50sa[im - 1];
	z__ = (don_1.rsn - d50sa[im - 1]) / d10sa[im - 1];
/* .....SERVICE PROBABILITY FOR THIS MODE */
	allmode_1.spro[im - 1] = 1.f - (real)fnorml_(&z__);
L145:
	;
    }
/* .....END OF FINDING THE SERVICE PROBABILITY FOR EACH MODE */

/* .....USE THE MAXIMUM */
    amxx = -1e3f;
    imax = 1;
    i__1 = allmode_1.nmmod;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (allmode_1.spro[i__ - 1] > allmode_1.spro[imax - 1]) {
	    imax = i__;
	}
/* L150: */
    }
    son_1.sprob[*if__ - 1] = allmode_1.spro[imax - 1];
    don_1.d10s = d10sa[imax - 1];
    don_1.d50s = d50sa[imax - 1];
    don_1.d90s = don_1.d10s;
    return 0;
} /* serprb_ */

