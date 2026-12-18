/* ./voacapw/relbil.f -- translated by f2c (version 20200916).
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
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

struct {
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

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
    real du_nois__[13], dl_nois__[13];
} dudl_nois__;

#define dudl_nois__1 dudl_nois__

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
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real snxx[13];
} sncom_;

#define sncom_1 sncom_

struct {
    real gaint[13], gainr[13];
} cgains_;

#define cgains_1 cgains_

/* Table of constant values */

static doublereal c_b8 = 10.;
static integer c__1 = 1;

/* ###relbil.for */
/* Subroutine */ int relbil_(integer *if__, real *freq)
{
    /* Initialized data */

    static real tme[10] = { 0.f,.1257f,.2533f,.3853f,.5244f,.6745f,.8416f,
	    1.0364f,1.2815f,1.6449f };
    static real xeps = .05f;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double sqrt(doublereal), pow_dd(doublereal *, doublereal *), r_lg10(real *
	    );
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer irmethod;
    static real z__;
    static integer im, ir, is, mr, iv;
    static real dl2, du2, xhn;
    static integer itm;
    static real xsn, tmx;
    static integer inum;
    static real xrel, xfld, zexp;
    static integer irmax;
    static real xdslw, xsigs, xdsup, dxfld;
    extern real pwrdb_(real *);
    static real delsig, sigmed;
    extern real fnorml_(real *);
    static real dxsigs, dxdslw, dxdsup, reltest;

    /* Fortran I/O blocks */
    static cilist io___31 = { 0, 99, 0, "(29X,A,I4,A2)", 0 };


/* -------------------------------- */

/*     THIS ROUTINE COMPUTES THE RELIABILITY FOR EACH MODE AT A */
/*     PARTICULAR FREQUENCY, SELECTS THE MOST RELIABLE, CALCULATES THE */
/*     COMBINED DISTRIBUTION FOR ALL MODES AND THE RELIABILITY OF THE */
/*     COMBINATION, AND THE REQUIRED POWER PLUS GAIN TO ACHIEVE THE */
/*     REQUIRED RELIABILITY */

/*     SN(IM) = MEAN SIGNAL TO NOISE FOR MODE IM */

/* .....SIGNAL STATISTICS */
/* DSU =UPPER DECILE SIGNAL LEVEL ADJUSTMENT FROM MEDIAN */
/* ASM = AURORAL ADJUSTMENT TO MEDIAN SIGNAL LEVEL */
/* DSL = LOWER DECILE SIGNAL LEVEL ADJUSTMENT FROM MEDIAN */
/*     ADS = MEAN PREDICTION ERROR */
/*     SUS = UPPER DECILE PREDICTION ERROR */
/*     SLS = LOWER DECILE PREDICTION ERROR */

/* .....NOISE STATISTICS */
/*     RCNSE = MEAN NOISE LEVEL */
/*     DU = UPPER DECILE NOISE LEVEL */
/*     DL = LOWER DECILE NOISE LEVEL */

/*     RSN = REQUIRED SIGNAL TO NOISE RATIO */
/*     DRSN = 2. = RSN PREDICTION ERROR */
/*     LUFP = GIVEN REQUIRED RELIABILITY */
/*     IF = FREQUENCY INDEX, FREQ = FREL(IF) */


/*     RELIAB(IF) = RELIABILITY */
/*     SPROB(IF) = SERVICE PROBABILITY */


/*  transmitter & receiver gains */
/* .....NORMAL DISTRIBUTION */
    inum = allmode_1.nmmod;
/* .....IF NO MODES RETURN............................................... */
    if (inum <= 0) {
	return 0;
    }
/* .....BEGINNING OF RELIABILITY CALCULATION FOR EACH MODE */
/* .....USED TO SELECT 1 OF UP TO 20 MODES FOR EACH FREQ */
    du2 = anois_1.du * anois_1.du;
    dl2 = anois_1.dl * anois_1.dl;
    i__1 = inum;
    for (im = 1; im <= i__1; ++im) {
	if (allmode_1.hp[im - 1] <= 70.f) {
	    allmode_1.crel[im - 1] = .001f;
	    allmode_1.rely[im - 1] = .001f;
	} else {
	    is = allmode_1.nmode[im - 1];
	    sigd_1.dslf = allmode_1.tllow[im - 1];
	    sigd_1.dsuf = allmode_1.tlhgh[im - 1];
/* .....REQUIRED SIGNAL TO NOISE DISTRIBUTION */
/* %lc:gsp 28-DEC-1994:1st change, subroutine RELBIL ********************* */
/* %lc    D10R is the lower distribution variable for the snr; values of snr */
/* %lc    at this end of the snr distribution reflect high noise & low signal. */
/* %lc    As such, D10R = f(DU2, DSLF).  Similarly, D90R = f(DL2, DSUF) */
	    don_1.d10r = (real)sqrt((real)(du2 + sigd_1.dslf * sigd_1.dslf));
	    don_1.d50r = allmode_1.sn[im - 1];
	    don_1.d90r = (real)sqrt((real)(dl2 + sigd_1.dsuf * sigd_1.dsuf));
/* %lc        D10R = SQRT(DL2 + DSLF*DSLF) */
/* %lc        D50R =  SN(IM) */
/* %lc        D90R = SQRT( DU2 + DSUF*DSUF ) */
/* %lc:gsp 28-DEC-1994:end change *************************************** */
	    z__ = don_1.rsn - don_1.d50r;
	    if (z__ <= 0.f) {
		z__ /= don_1.d10r / 1.28f;
	    } else {
		z__ /= don_1.d90r / 1.28f;
	    }
	    allmode_1.rely[im - 1] = 1.f - (real)fnorml_(&z__);
/* .....CREL IS NOT USED NOW */
	    allmode_1.crel[im - 1] = 1e3f;
	}
/* L310: */
    }

/* .....END OF RELIABILITY CALCULATION FOR EACH MODE */
/*  MOST RELIABLE  MODE */

    irmethod = 1;
/* cc      IRmethod=2       !  if RELs are within 5% of each other */
/* cc      IRmethod=3       !  original, but if MRM REL is < .01, use mode with max REL */
/*  original - if RELs are within .05 of each other */
    irmax = 1;
/*          the original way of looking for the MRM in the 140 loop could */
/*          produce an improper mode. */
/*          Thus, first find the max REL mode */
    i__1 = inum;
    for (im = 2; im <= i__1; ++im) {
	if (allmode_1.rely[im - 1] > allmode_1.rely[irmax - 1]) {
	    irmax = im;
	}
/*  IRmax will be the mode with max REL */
/* L10: */
    }
    ir = irmax;
    xrel = allmode_1.rely[ir - 1];
    xhn = allmode_1.hn[ir - 1];
    xsn = allmode_1.sn[ir - 1];
/* .....IF ONLY ONE MODE USE IT........................................ */
/* cc      write(luo,311) ir,rely(ir),hn(ir),sn(ir) */
    i__1 = inum;
    for (im = 1; im <= i__1; ++im) {
	if (im == irmax) {
	    goto L140;
	}
/* cc      write(luo,311) im,rely(im),hn(im),sn(im) */
/* cc311   format('mode=',i5,3f10.5) */
/* .....MAKE SELECTION BASED ON RELIABILITY FIRST BUT IF CLOSE SELECT ON */
/* .....LOWER NUMBER OF HOPS (IF THE NUMBER OF HOPS ARE EQUAL SELECT BY */
/* .....MEDIAN SNR) */
/*  don't compare this mode */
	if (xrel < 1e-8f) {
	    xrel = 1e-8f;
	}
	reltest = (r__1 = allmode_1.rely[im - 1] - xrel, abs(r__1));
	if (irmethod == 2) {
	    reltest /= xrel;
	}
/*  use percentage */
	if (reltest >= xeps) {
	    goto L140;
	}
/* .......CLOSE SO TEST IF NUMBER OF HOPS ARE EQUAL..................... */
/*  REL not close to max REL */
	if ((r__1 = xhn - allmode_1.hn[im - 1], abs(r__1)) <= xeps) {
/* .........NUMBER OF HOPS ARE EQUAL SO TEST MEDIAN SNR................. */
	    if (xsn < allmode_1.sn[im - 1]) {
		goto L139;
	    }
	} else if (xhn > allmode_1.hn[im - 1]) {
/* .........THIS ONE HAS FEWER HOPS..................................... */
	    goto L139;
	}
	goto L140;
/* .....THIS MODE IS BETTER SO TRY IT................................... */
L139:
	ir = im;
	xhn = allmode_1.hn[im - 1];
	xsn = allmode_1.sn[im - 1];
	xrel = allmode_1.rely[im - 1];
L140:
	;
    }
/*          if REL is small (<.01) use mode with highest REL */
    if (irmethod == 3 && allmode_1.rely[ir - 1] < .01f) {
	ir = irmax;
    }
    allmode_1.nrel = ir;
    is = allmode_1.nmode[ir - 1];
    mr = allmode_1.hn[ir - 1];
/* cc      write(luo,141) nrel */
/* cc141   format('nrel=',i5) */
    if (inum == 1) {
/* .......ONLY ONE MODE SO SET MOST RELIABLE VALUES.................... */
	son_1.reliab[*if__ - 1] = allmode_1.rely[ir - 1];
	son_1.dblosl[*if__ - 1] = allmode_1.tllow[ir - 1];
	son_1.dblosu[*if__ - 1] = allmode_1.tlhgh[ir - 1];
	son_1.dbu[*if__ - 1] = allmode_1.fldst[ir - 1];
	son_1.sndb[*if__ - 1] = allmode_1.sn[ir - 1];
/* cc        write(12,'('' in relbil, sndb('',i2,'')=sn('',i2,'')='',f9.3)') */
/* cc     +       if,ir,sndb(if) */
	son_1.dbw[*if__ - 1] = allmode_1.sigpow[ir - 1];
    } else {
/* .......ADD THE SIGNALS RANDOM PHASE i.e. ADD THE POWERS IN WATTS.... */
	xdslw = 0.f;
	xsigs = 0.f;
	xdsup = 0.f;
	xfld = 0.f;
	dxsigs = -1e3f;
	dxfld = -1e3f;
	dxdslw = -1e3f;
	dxdsup = -1e3f;
	i__1 = inum;
	for (iv = 1; iv <= i__1; ++iv) {
/* Computing MAX */
	    r__1 = dxsigs, r__2 = allmode_1.sigpow[iv - 1];
	    dxsigs = max(r__1,r__2);
/* Computing MAX */
	    r__1 = dxfld, r__2 = allmode_1.fldst[iv - 1];
	    dxfld = max(r__1,r__2);
/* Computing MAX */
	    r__1 = dxdslw, r__2 = allmode_1.sigpow[iv - 1] - allmode_1.tllow[
		    iv - 1];
	    dxdslw = max(r__1,r__2);
/* Computing MAX */
	    r__1 = dxdsup, r__2 = allmode_1.sigpow[iv - 1] + allmode_1.tlhgh[
		    iv - 1];
	    dxdsup = max(r__1,r__2);
/* L369: */
	}
	i__1 = inum;
	for (im = 1; im <= i__1; ++im) {
	    zexp = (allmode_1.sigpow[im - 1] - allmode_1.tllow[im - 1] - 
		    dxdslw) * .1f;
	    if (zexp > -10.f) {
		d__1 = (doublereal) zexp;
		xdslw += (real)pow_dd(&c_b8, &d__1);
	    }
	    zexp = (allmode_1.sigpow[im - 1] - dxsigs) * .1f;
	    if (zexp > -10.f) {
		d__1 = (doublereal) zexp;
		xsigs += (real)pow_dd(&c_b8, &d__1);
	    }
	    zexp = (allmode_1.sigpow[im - 1] + allmode_1.tlhgh[im - 1] - 
		    dxdsup) * .1f;
	    if (zexp > -10.f) {
		d__1 = (doublereal) zexp;
		xdsup += (real)pow_dd(&c_b8, &d__1);
	    }
/*  MUST DO FIELD STRENGTH SEPARATE  BECAUSE OF RECEIVE ANTENNA */
	    zexp = (allmode_1.fldst[im - 1] - dxfld) * .1f;
	    if (zexp > -10.f) {
		d__1 = (doublereal) zexp;
		xfld += (real)pow_dd(&c_b8, &d__1);
	    }
/* L370: */
	}
	sigmed = -500.f;
	if (xsigs > 0.f) {
	    sigmed = dxsigs + (real)r_lg10(&xsigs) * 10.f;
	}
	if (xdslw > 0.f) {
	    son_1.dblosl[*if__ - 1] = (r__1 = sigmed - (real)r_lg10(&xdslw) * 
		    10.f - dxdslw, abs(r__1));
	} else {
	    son_1.dblosl[*if__ - 1] = 0.f;
	}
	if (son_1.dblosl[*if__ - 1] < .2f) {
	    son_1.dblosl[*if__ - 1] = .2f;
	}
/*  set min GRH 8/21/02 */
	if (son_1.dblosl[*if__ - 1] > 30.f) {
	    son_1.dblosl[*if__ - 1] = 30.f;
	}
/*  set max GRH 8/21/02 */
	if (xdsup > 0.f) {
	    son_1.dblosu[*if__ - 1] = (r__1 = dxdsup + (real)r_lg10(&xdsup) * 
		    10.f - sigmed, abs(r__1));
	} else {
	    son_1.dblosu[*if__ - 1] = 0.f;
	}
	if (son_1.dblosu[*if__ - 1] < .2f) {
	    son_1.dblosu[*if__ - 1] = .2f;
	}
/*  set min GRH 8/21/02 */
	if (son_1.dblosu[*if__ - 1] > 30.f) {
	    son_1.dblosu[*if__ - 1] = 30.f;
	}
/*  set max GRH 8/21/02 */
	son_1.dbw[*if__ - 1] = sigmed;
	delsig = sigmed - allmode_1.sigpow[ir - 1];
	if (xfld > 0.f) {
	    son_1.dbu[*if__ - 1] = dxfld + (real)r_lg10(&xfld) * 10.f;
	} else {
	    son_1.dbu[*if__ - 1] = -500.f;
	}
	son_1.sndb[*if__ - 1] = allmode_1.sn[ir - 1] + delsig;
	if (allmode_1.prob[ir - 1] < 1e-4f) {
/* cc         dbu(if)=-500. */
/* cc         sndb(if)=-500. */
/* cc         sn(if)=-500. */
/*  MUFday says freq cannot work */
	}
/* cc        write(12,'('' in relbil, sndb('',i2,'')=sn('',i2,'')='',2f9.3)') */
/* cc     +       if,ir,sndb(if),delsig */
/* .......REDO RELIABILITY FOR SUM OF MODES............................ */
/* %lc:gsp 22-FEB-1995:change missed earlier, subroutine RELBIL *************** */
	don_1.d10r = (real)sqrt((real)(du2 + son_1.dblosl[*if__ - 1] * 
		son_1.dblosl[*if__ - 1]));
	don_1.d50r = son_1.sndb[*if__ - 1];
	don_1.d90r = (real)sqrt((real)(dl2 + son_1.dblosu[*if__ - 1] * 
		son_1.dblosu[*if__ - 1]));
/* %lc:        D10R = SQRT( DL2 + DBLOSL(IF)*DBLOSL(IF) ) */
/* %lc:        D50R = SNDB(IF) */
/* %lc:        D90R = SQRT( DU2 + DBLOSU(IF)*DBLOSU(IF) ) */
/* %lc:gsp 28-DEC-1994:end change *************************************** */
	if (don_1.d10r < .2f) {
	    don_1.d10r = .2f;
	}
	if (don_1.d90r > 30.f) {
	    don_1.d90r = 30.f;
	}
	z__ = don_1.rsn - don_1.d50r;
	if (z__ <= 0.f) {
	    z__ /= don_1.d10r / 1.28f;
	} else {
	    z__ /= don_1.d90r / 1.28f;
	}
	son_1.reliab[*if__ - 1] = 1.f - (real)fnorml_(&z__);
    }
/* cc      write(luo,777) if,reliab(if) */
/* cc777   format('if=',i5,'     REL=',f10.6) */
    cgains_1.gaint[*if__ - 1] = allmode_1.tgain[ir - 1];
/*  save transmitter gain */
    cgains_1.gainr[*if__ - 1] = allmode_1.rgain[ir - 1];
/*  save receiver    gain */
    son_1.snrlw[*if__ - 1] = don_1.d10r;
    son_1.snrup[*if__ - 1] = don_1.d90r;
    son_1.angle[*if__ - 1] = allmode_1.b[ir - 1];
    son_1.vhigh[*if__ - 1] = allmode_1.hp[ir - 1];
    son_1.delay[*if__ - 1] = allmode_1.timed[ir - 1];
    son_1.dblos[*if__ - 1] = allmode_1.tloss[ir - 1];
/*         new LOSS calculation 11/13/2014 */
/*         since we have summed the signal powers, need to adjust transmission loss */
    son_1.dblos[*if__ - 1] = (real)pwrdb_(freq) - son_1.dbw[*if__ - 1];
/*  recalculate transmission loss */
    son_1.cprob[*if__ - 1] = allmode_1.prob[ir - 1];
    s_copy(alpha_1.mode + (*if__ - 1 << 1), outlab_1.laytyp + (is - 1 << 1), (
	    ftnlen)2, (ftnlen)2);
    son_1.nhp[*if__ - 1] = allmode_1.hn[ir - 1];
    son_1.xnynois[*if__ - 1] = anois_1.rcnse;
    dudl_nois__1.du_nois__[*if__ - 1] = anois_1.du;
    dudl_nois__1.dl_nois__[*if__ - 1] = anois_1.dl;
/* ------------    ADDED 9/24/91  (LONG PATH RCVR EFF CORRECTION) */
    son_1.rneff[*if__ - 1] = allmode_1.eff[ir - 1];
/* cc      write(luo,'(''eff='',2f10.3,2i5)') eff(ir),rgain(ir),ir,if */
/*  REQUIRED POWER GAIN  FOR SPECIFIED RELIABILITY. */
    itm = (i__1 = ion_1.lufp - 50, abs(i__1)) / 5 + 1;
    itm = min(itm,10);
    tmx = tme[itm - 1] / tme[8];
    if (ion_1.lufp < 50) {
	son_1.snpr[*if__ - 1] = -(don_1.d50r + tmx * don_1.d90r) + don_1.rsn;
    } else {
	son_1.snpr[*if__ - 1] = -(don_1.d50r - tmx * don_1.d10r) + don_1.rsn;
    }
/* cc      sn90(if)=d50r - d10r             !  lower decile (90%) */
/*          any % decile created 14.NOV.94 */
    sncom_1.snxx[*if__ - 1] = don_1.rsn - son_1.snpr[*if__ - 1];
/*  xx decile (xx%) */
    if ((inform_1.info & 1) > 0) {
	s_wsfe(&io___31);
	do_fio(&c__1, "MOST RELIABLE MODE", (ftnlen)18);
	do_fio(&c__1, (char *)&son_1.nhp[*if__ - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, alpha_1.mode + (*if__ - 1 << 1), (ftnlen)2);
	e_wsfe();
    }
    return 0;
} /* relbil_ */

