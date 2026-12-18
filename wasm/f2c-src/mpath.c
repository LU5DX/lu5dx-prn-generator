/* ./voacapw/mpath.f -- translated by f2c (version 20200916).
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
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

struct {
    real abps[20], crel[20], fldst[20], hn[20], hp[20], prob[20], rely[20], 
	    rgain[20], sigpow[20], sn[20], spro[20], tgain[20], timed[20], 
	    tloss[20], b[20], fslos[20], grlos[20], adv[20], obf[20];
    integer nmode[20];
    real tllow[20], tlhgh[20], eff[20];
    integer nrel, nmmod;
} allmode_;

#define allmode_1 allmode_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

/* ###mpath.for */
/* Subroutine */ int mpath_(integer *if__)
{
    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Local variables */
    static real sig_power_limit__, sig_power__;
    static integer im;
    static real ttim;

/* ------------------------------- */

/*     THIS ROUTINE PERFORMS THE MULTIPATH PROBABILITY AND DETERMINES */
/*     IF ANY OTHER MODE WILL INTERFERE WITH THE MOST RELIABLE MODE */
/* ********************************************************************** */
/*          As changed 26 March 2009 */
/*          This return the reliability of the next most probable mode */
/*          that is within the Maximum tolerable time delay (DMP) */
/*          and whose signal power is greater than PMP below the */
/*          signal power of the MRM. */
/* ********************************************************************** */

    son_1.probmp[*if__ - 1] = .001f;
    if (don_1.dmp <= 0.f || don_1.pmp <= 0.f) {
	return 0;
    }
/*          Is this METHOD=30? If so, not valid>7000km */
/*  no multipath requested */
    if (ion_1.method == 20 && contrl_1.mspec == 121 && don_1.gcdkm > 7e3f) {
	return 0;
    }
    sig_power__ = allmode_1.sigpow[allmode_1.nrel - 1];
/*  signal power of Most-Reliable-Mode */
    sig_power_limit__ = sig_power__ - don_1.pmp;
/*  ignore signals below this level */
    ttim = allmode_1.timed[allmode_1.nrel - 1];
/* cc      write(luo,4) method,mspec,gcdkm */
/* cc4     format('method, mspec=',2i5,f10.2) */
/* cc      write(luo,1) nrel,sig_power,sig_power_limit,ttim,pmp,dmp */
/* cc1     format('mpath=',i3,5f10.3) */
/*  time delay of MRM */
    i__1 = allmode_1.nmmod;
    for (im = 1; im <= i__1; ++im) {
/* DO LOOP up to max. number of modes. */
	if (im == allmode_1.nrel) {
	    goto L135;
	}
/* Don't check mode for MRM -- found already by RELBIL.FOR. */
	if (allmode_1.hp[im - 1] <= 0.f) {
	    goto L135;
	}
/* cc      write(luo,2) im,timed(im),sigpow(im) */
/* cc2     format(i4,2f10.3) */
/* This mode does not exist. */
	if ((r__1 = allmode_1.timed[im - 1] - ttim, abs(r__1)) <= don_1.dmp) {
	    goto L135;
	}
/*        Check on Multipath Power criterion set by operator. */
/*        The logic of this next part is revised from original code. */
/*        Ignore signal powers below this limit */
/*  inside acceptable time delay */
	if (allmode_1.sigpow[im - 1] < sig_power_limit__) {
	    goto L135;
	}
/* Computing MAX */
	r__1 = son_1.probmp[*if__ - 1], r__2 = allmode_1.rely[im - 1];
	son_1.probmp[*if__ - 1] = max(r__1,r__2);
/* cc      write(luo,3) probmp(if),rely(im) */
/* cc3     format(20x,2f10.3) */
L135:
	;
    }
    return 0;
} /* mpath_ */

