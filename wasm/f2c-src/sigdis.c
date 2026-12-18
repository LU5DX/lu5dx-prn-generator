/* ./voacapw/sigdis.f -- translated by f2c (version 20200916).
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
    char versn[8];
} cversn_;

#define cversn_1 cversn_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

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
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

/* Table of constant values */

static real c_b8 = 90.f;
static integer c__30 = 30;
static integer c__4 = 4;
static integer c__3 = 3;
static integer c__1 = 1;

/* ###sigdis.for */
/* Subroutine */ int sigdis_(void)
{
    extern /* Subroutine */ int sigdis_alex__(void), sigdis_orig__(void);

/* *********************************************** */
/*          Alex Shovkoplyas made some changes to: */
/*             curmuf */
/*             seltxr */
/*             settxr */
/*             sigdis */
/*          Normally if the version (..\database\version.w32) */
/*             is yy.mmddW then the original version is used. */
/*                yy.mmddA then Alex's version is used. */
/* *********************************************** */
/* ---- converted from module cversn ---- */
/* jw      common /CVERSN/ VERSN */
/* jw      character VERSN*8 */
    if (*(unsigned char *)&cversn_1.versn[7] == 'A' || *(unsigned char *)&
	    cversn_1.versn[7] == 'a') {
	sigdis_alex__();
/*  use Alex's modified version */
    } else {
	sigdis_orig__();
/*  use original version */
    }
    return 0;
} /* sigdis_ */

/* -------------------------------- */
/* Subroutine */ int sigdis_orig__(void)
{
    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double exp(doublereal), r_lg10(real *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k;
    static real ac, pf2;
    static integer idp;
    static real xkf, xsu, xsl, fmp, sup, slp, pes, ftab, glav, xadj, xfmp;
    extern real xlin_(real *, real *, real *, integer *, integer *);
    static integer kfxx;
    static real xslp, xsup, f2lsm, eslsm, dummy;
    extern /* Subroutine */ int syssy_(real *, real *, integer *, real *, 
	    real *, real *, real *, real *, real *);
    static real dummy1, dummy2;
    extern real prbmuf_(real *, real *, real *, integer *);

    /* Fortran I/O blocks */
    static cilist io___24 = { 0, 99, 0, "(A,A,3F6.2)", 0 };


/* -------------------------------- */

/*  ADJUST SIGNAL DISTRIBUTION TABLES FOR THIS PATH AND SET ABSORPTION */
/*  LOSS PARAMETERS */

/* ---- converted from module cversn ---- */
/* jw      common /cversn/ versn */
/* jw         character versn*8      !  look for "H" to ignore absorption fix */
    glav = 0.f;
/* .....SET NUMBER OF IONOSPHERES */
    kfxx = ron_1.kfx;
/* cc      KFXX=KM         !  temp change by Greg for receprocity try */
    xkf = (real) kfxx;
    xadj = 0.f;
    xsu = 0.f;
    xsl = 0.f;
    xfmp = 0.f;
    xsup = 0.f;
    xslp = 0.f;
    ac = 0.f;
    sigd_1.feav = 0.f;
/* cc      write(luo,'(''in sigdis, kfx='',2i5)') kfx,km */
    i__1 = kfxx;
    for (k = 1; k <= i__1; ++k) {
/* .....ABSORPTION INDEX */
	geog_1.abiy[k - 1] = (real)exp((real)(ron_1.fi[k * 3 - 3] * .8445f - 
		2.937f)) - .04f;
/* ****** Change made 6/2/99 by Greg Hand to fix absorption error */
/*       that was never fixed in VOACAP. */
/* ******  per change to ICEPAC 3/18/93 by Frank Stewart to fix losses problem */
/*          this limits ABIY to a lower limit of .1 because that is the */
/*          lower limit of the curve. */
/*          IONCAP was wrong when it did not have the lower limit. */
/*          It was too optimistic with its prediction. */
/* cc      write(12,'(''abiy('',i1,'')='',f8.4)') k,abiy(k) */
/*          the "HAM" version does not do the absorption fix */
/*          to create the "HAM" version, edit the file: */
/*                  ..\database\version.w32 */
/*             change the "W" to "H". */
/*          this was changed 2/8/2006 for Dean Straw */
/*          this was changed 4/18/2006 to "I" from "H". "I"=IONCAP */
/*          "I" or "a" is IONCAP. "a" is Alex's changes */
	if (*(unsigned char *)&cversn_1.versn[7] == 'I' || *(unsigned char *)&
		cversn_1.versn[7] == 'a') {
	} else {
/* Computing MAX */
	    r__1 = .1f, r__2 = geog_1.abiy[k - 1];
	    geog_1.abiy[k - 1] = max(r__1,r__2);
	}
/* .....SYSTEM LOSS TABLE */
	dummy1 = ron_1.glat[k - 1];
	dummy2 = geog_1.clck[k - 1];
	idp = 2;
	if (don_1.gcdkm > 2500.f) {
	    idp = 5;
	}
	syssy_(&dummy1, &dummy2, &idp, &ton_1.adj, &ton_1.su, &ton_1.sl, &fmp,
		 &sup, &slp);
/* cc      write(luo,122) k,dummy1,dummy2,idp,adj,su,sl,fmp,sup,slp */
/* cc     +                ,abiy(k),fi(1,k) */
/* cc122   format('syssy=',i5,2e15.7,i5,8f10.4) */
/* .....MEDIAN */
	xadj += ton_1.adj;
/* .....UPPER DECILE */
	xsu += ton_1.su;
/* .....LOWER DECILE */
	xsl += ton_1.sl;
/* .....PREDICTION ERROR, MEDIAN */
	xfmp += fmp;
/* .....UPPER DECILE */
	xsup += sup;
/* .....LOWER DECILE */
	xslp += slp;
/* .....E CRITICAL */
	sigd_1.feav += ron_1.fi[k * 3 - 3];
/* .....ABSORBTION INDEX */
	ac += geog_1.abiy[k - 1];
	geog_1.artic[k - 1] = ton_1.adj;
/* .....GEOMAGNETIC LATITUDE */
	glav += (r__1 = ron_1.glat[k - 1], abs(r__1));
/* L115: */
    }
/* .....BEGIN SECTION TO SAVE THE AVERAGE VALUES */
    glav /= xkf;
    sigd_1.aglat = glav;
    sigd_1.acav = ac / xkf;
    sigd_1.feav /= xkf;
    ton_1.adj = xadj / xkf;
/* cc      write(luo,'(''adj='',4f11.4)') adj,xadj,xkf,acav */
    ton_1.su = xsu / xkf;
    ton_1.sl = xsl / xkf;
    ton_1.ads = xfmp / xkf;
    ton_1.sus = xsup / xkf;
    ton_1.sls = xslp / xkf;
/* .....END SECTION TO SAVE THE AVERAGE VALUES */
    k = frq_1.jmode;

/*  PARAMETER FOR D-E ABSORTION LOSS. */
/*  ABIY( )  IS ABSORPTION INDEX. ACAV IS THE AVERAGE FOR THE PATH */

/* .....D - E REGION LOSS ADJUSTMENT FACTOR */
    sigd_1.htloss = 88.f;
    sigd_1.xve = (real)xlin_(&c_b8, ron_1.htrue, ron_1.fvert, &c__30, &k);
    sigd_1.xve /= ron_1.fi[k * 3 - 3];
    sigd_1.xnuz = 63.07f;
    sigd_1.hnu = 4.39f;
    if (sigd_1.feav - 2.f <= 0.f) {
	goto L125;
    } else {
	goto L120;
    }
/* .....ADJUSTMENT TO CCIR 252 (HAYDON,LUCAS) LOSS EQUATION FOR E MODES */
L120:
    sigd_1.afe = 1.359f;
    sigd_1.bfe = 8.617f;
    goto L140;
L125:
    if (sigd_1.feav - .5f <= 0.f) {
	goto L130;
    } else {
	goto L135;
    }
L130:
    sigd_1.afe = 0.f;
    sigd_1.bfe = 0.f;
    goto L140;
L135:
    sigd_1.afe = (sigd_1.feav - .5f) * 1.359f / 1.5f;
    sigd_1.bfe = (sigd_1.feav - .5f) * 8.617f / 1.5f;
L140:

/*  SET SIGNAL DISTRIBUTION TABLES. TABLE IS FOR FREQ = FTAB */

/* .....USE FOT, F2 LAYER */
    glav *= con_1.r2d;
    if (glav - 40.f <= 0.f) {
	goto L145;
    } else {
	goto L150;
    }
L145:
    ftab = mufs_1.yfot[2];
    goto L165;
L150:
    if (glav - 50.f <= 0.f) {
	goto L155;
    } else {
	goto L160;
    }
L155:
    ftab = mufs_1.yfot[2];
/* .....INTERPOLATE IN BETWEEN */
    ftab -= (glav - 40.f) * (ftab - 10.f) / 10.f;
    goto L165;
/* .....SET TO 10 MHZ (NEAR POLES) */
L160:
    ftab = 10.f;
L165:
    eslsm = 0.f;
    if (mufs_1.ymuf[3] > 0.f) {
/*   ES CONTRIBUTION TO TABLE( OBSCURTION LOSS). */

/* .....NOW REMOVE ES OBSCURATION AND F2 OVER-THE-MUF AT FTAB FROM TABLES */
/* .....AND WILL REPLACE FOR EACH MODE AND FREQUENCY AS NECESSARY */
	dummy = mufs_1.ymuf[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
	r__1 = 1.f - pes;
	eslsm = (real)r_lg10(&r__1) * -10.f;
    }
/*  F2 OVER-THE-MUF CONTRIBUTION TO TABLE */
/* .....PROBABILITY CALCULATION */
    dummy = mufs_1.ymuf[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
    f2lsm = (real)r_lg10(&pf2) * -10.f;
    if ((inform_1.info & 2) > 0) {
	s_wsfe(&io___24);
	do_fio(&c__1, " \"SIGDIS\" OTM(F2 NO SEC) LOSS E", (ftnlen)31);
	do_fio(&c__1, "XCL FROM TAB 6 FTAB,YMUF,LOS=", (ftnlen)29);
	do_fio(&c__1, (char *)&ftab, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.ymuf[2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&f2lsm, (ftnlen)sizeof(real));
	e_wsfe();
    }
/* RESIDUAL (AURORAL) LOSS ADJUSTMENT TO MEDIAN SIGNAL LEVEL. */
    sigd_1.asm__ = ton_1.adj - eslsm - f2lsm;
/* cc      write(luo,123) asm,adj,eslsm,f2lsm,pf2 */
/* cc123   format('ASM=',5f11.4) */
    sigd_1.asm__ = max(sigd_1.asm__,0.f);
/*  UPPER DECILE */
    pes = 0.f;
    if (mufs_1.yfot[3] > 0.f) {
	dummy = mufs_1.yfot[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
    }
    dummy = mufs_1.yhpf[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
/*  UPPER DECILE SIGNAL LEVEL ADJUSTMENT TO MEDIAN */
    r__1 = 1.f - pes;
    sigd_1.dsu = ton_1.sl * 1.28f - ((real)r_lg10(&r__1) * 10.f + eslsm) - ((
	    real)r_lg10(&pf2) * 10.f + f2lsm);
    sigd_1.dsu = max(sigd_1.dsu,.5f);
/*  LOWER DECILE. */
    pes = 0.f;
    if (mufs_1.yhpf[3] > 0.f) {
	dummy = mufs_1.yhpf[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
    }
    dummy = mufs_1.yfot[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
/* LOWER DECILE SIGNAL LEVEL ADJUSTMENT TO MEDIAN */
    r__1 = 1.f - pes;
    sigd_1.dsl = ton_1.su * 1.28f - ((real)r_lg10(&r__1) * -10.f - eslsm) - ((
	    real)r_lg10(&pf2) * -10.f - f2lsm);
    sigd_1.dsl = max(1.f,sigd_1.dsl);
    return 0;
} /* sigdis_orig__ */

/* -------------------------------- */
/* ###sigdis.for */
/* Subroutine */ int sigdis_alex__(void)
{
    /* Initialized data */

    static integer lx[3] = { 1,3,5 };

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double exp(doublereal), r_lg10(real *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k;
    static real ac, pf2;
    static integer idp;
    static real xkf, xsu, xsl, fmp, sup, slp, pes, ftab, glav, xadj, xfmp;
    extern real xlin_(real *, real *, real *, integer *, integer *);
    static integer kfxx;
    static real xslp, xsup, f2lsm, eslsm, dummy;
    extern /* Subroutine */ int syssy_(real *, real *, integer *, real *, 
	    real *, real *, real *, real *, real *);
    static real dummy1, dummy2;
    extern real prbmuf_(real *, real *, real *, integer *);

    /* Fortran I/O blocks */
    static cilist io___49 = { 0, 99, 0, "(A,A,3F6.2)", 0 };


/* -------------------------------- */

/*  ADJUST SIGNAL DISTRIBUTION TABLES FOR THIS PATH AND SET ABSORPTION */
/*  LOSS PARAMETERS */

/* ---- converted from module cversn ---- */
/* jw      common /cversn/ versn */
/* jw         character versn*8      !  look for "H" to ignore absorption fix */
/* >>>>>A.S. */
/* <<<<< */
    glav = 0.f;
/* .....SET NUMBER OF IONOSPHERES */
    kfxx = ron_1.kfx;
/* cc      KFXX=KM         !  temp change by Greg for receprocity try */
    xkf = (real) kfxx;
    xadj = 0.f;
    xsu = 0.f;
    xsl = 0.f;
    xfmp = 0.f;
    xsup = 0.f;
    xslp = 0.f;
    ac = 0.f;
    sigd_1.feav = 0.f;
/* cc      write(luo,'(''in sigdis, kfx='',2i5)') kfx,km */
    i__1 = kfxx;
    for (k = 1; k <= i__1; ++k) {
/* .....ABSORPTION INDEX */
	geog_1.abiy[k - 1] = (real)exp((real)(ron_1.fi[k * 3 - 3] * .8445f - 
		2.937f)) - .04f;
/* ****** Change made 6/2/99 by Greg Hand to fix absorption error */
/*       that was never fixed in VOACAP. */
/* ******  per change to ICEPAC 3/18/93 by Frank Stewart to fix losses problem */
/*          this limits ABIY to a lower limit of .1 because that is the */
/*          lower limit of the curve. */
/*          IONCAP was wrong when it did not have the lower limit. */
/*          It was too optimistic with its prediction. */
/* cc      write(12,'(''abiy('',i1,'')='',f8.4)') k,abiy(k) */
/*          the "HAM" version does not do the absorption fix */
/*          to create the "HAM" version, edit the file: */
/*                  ..\database\version.w32 */
/*             change the "W" to "H". */
/*          this was changed 2/8/2006 for Dean Straw */
/*          this was changed 4/18/2006 to "I" from "H". "I"=IONCAP */
/*          "I" or "a" is IONCAP. "a" is Alex's changes */
	if (*(unsigned char *)&cversn_1.versn[7] == 'I' || *(unsigned char *)&
		cversn_1.versn[7] == 'a') {
	} else {
/* Computing MAX */
	    r__1 = .1f, r__2 = geog_1.abiy[k - 1];
	    geog_1.abiy[k - 1] = max(r__1,r__2);
	}
/* .....SYSTEM LOSS TABLE */
	dummy1 = ron_1.glat[lx[k - 1] - 1];
	dummy2 = geog_1.clck[lx[k - 1] - 1];
	idp = 2;
	if (don_1.gcdkm > 2500.f) {
	    idp = 5;
	}
	syssy_(&dummy1, &dummy2, &idp, &ton_1.adj, &ton_1.su, &ton_1.sl, &fmp,
		 &sup, &slp);
/* cc      write(luo,122) k,dummy1,dummy2,idp,adj,su,sl,fmp,sup,slp */
/* cc     +                ,abiy(k),fi(1,k) */
/* cc122   format('syssy=',i5,2e15.7,i5,8f10.4) */
/* .....MEDIAN */
	xadj += ton_1.adj;
/* .....UPPER DECILE */
	xsu += ton_1.su;
/* .....LOWER DECILE */
	xsl += ton_1.sl;
/* .....PREDICTION ERROR, MEDIAN */
	xfmp += fmp;
/* .....UPPER DECILE */
	xsup += sup;
/* .....LOWER DECILE */
	xslp += slp;
/* .....E CRITICAL */
	sigd_1.feav += ron_1.fi[k * 3 - 3];
/* .....ABSORBTION INDEX */
	ac += geog_1.abiy[k - 1];
	geog_1.artic[k - 1] = ton_1.adj;
/* .....GEOMAGNETIC LATITUDE */
	glav += (r__1 = ron_1.glat[lx[k - 1] - 1], abs(r__1));
/* L115: */
    }
/* .....BEGIN SECTION TO SAVE THE AVERAGE VALUES */
    glav /= xkf;
    sigd_1.aglat = glav;
    sigd_1.acav = ac / xkf;
    sigd_1.feav /= xkf;
    ton_1.adj = xadj / xkf;
/* cc      write(luo,'(''adj='',4f11.4)') adj,xadj,xkf,acav */
    ton_1.su = xsu / xkf;
    ton_1.sl = xsl / xkf;
    ton_1.ads = xfmp / xkf;
    ton_1.sus = xsup / xkf;
    ton_1.sls = xslp / xkf;
/* .....END SECTION TO SAVE THE AVERAGE VALUES */
    k = frq_1.jmode;

/*  PARAMETER FOR D-E ABSORTION LOSS. */
/*  ABIY( )  IS ABSORPTION INDEX. ACAV IS THE AVERAGE FOR THE PATH */

/* .....D - E REGION LOSS ADJUSTMENT FACTOR */
    sigd_1.htloss = 88.f;
    sigd_1.xve = (real)xlin_(&c_b8, ron_1.htrue, ron_1.fvert, &c__30, &k);
    sigd_1.xve /= ron_1.fi[k * 3 - 3];
    sigd_1.xnuz = 63.07f;
    sigd_1.hnu = 4.39f;
    if (sigd_1.feav - 2.f <= 0.f) {
	goto L125;
    } else {
	goto L120;
    }
/* .....ADJUSTMENT TO CCIR 252 (HAYDON,LUCAS) LOSS EQUATION FOR E MODES */
L120:
    sigd_1.afe = 1.359f;
    sigd_1.bfe = 8.617f;
    goto L140;
L125:
    if (sigd_1.feav - .5f <= 0.f) {
	goto L130;
    } else {
	goto L135;
    }
L130:
    sigd_1.afe = 0.f;
    sigd_1.bfe = 0.f;
    goto L140;
L135:
    sigd_1.afe = (sigd_1.feav - .5f) * 1.359f / 1.5f;
    sigd_1.bfe = (sigd_1.feav - .5f) * 8.617f / 1.5f;
L140:

/*  SET SIGNAL DISTRIBUTION TABLES. TABLE IS FOR FREQ = FTAB */

/* .....USE FOT, F2 LAYER */
    glav *= con_1.r2d;
    if (glav - 40.f <= 0.f) {
	goto L145;
    } else {
	goto L150;
    }
L145:
    ftab = mufs_1.yfot[2];
    goto L165;
L150:
    if (glav - 50.f <= 0.f) {
	goto L155;
    } else {
	goto L160;
    }
L155:
    ftab = mufs_1.yfot[2];
/* .....INTERPOLATE IN BETWEEN */
    ftab -= (glav - 40.f) * (ftab - 10.f) / 10.f;
    goto L165;
/* .....SET TO 10 MHZ (NEAR POLES) */
L160:
    ftab = 10.f;
L165:
    eslsm = 0.f;
    if (mufs_1.ymuf[3] > 0.f) {
/*   ES CONTRIBUTION TO TABLE( OBSCURTION LOSS). */

/* .....NOW REMOVE ES OBSCURATION AND F2 OVER-THE-MUF AT FTAB FROM TABLES */
/* .....AND WILL REPLACE FOR EACH MODE AND FREQUENCY AS NECESSARY */
	dummy = mufs_1.ymuf[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
	r__1 = 1.f - pes;
	eslsm = (real)r_lg10(&r__1) * -10.f;
    }
/*  F2 OVER-THE-MUF CONTRIBUTION TO TABLE */
/* .....PROBABILITY CALCULATION */
    dummy = mufs_1.ymuf[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
    f2lsm = (real)r_lg10(&pf2) * -10.f;
    if ((inform_1.info & 2) > 0) {
	s_wsfe(&io___49);
	do_fio(&c__1, " \"SIGDIS\" OTM(F2 NO SEC) LOSS E", (ftnlen)31);
	do_fio(&c__1, "XCL FROM TAB 6 FTAB,YMUF,LOS=", (ftnlen)29);
	do_fio(&c__1, (char *)&ftab, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.ymuf[2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&f2lsm, (ftnlen)sizeof(real));
	e_wsfe();
    }
/* RESIDUAL (AURORAL) LOSS ADJUSTMENT TO MEDIAN SIGNAL LEVEL. */
    sigd_1.asm__ = ton_1.adj - eslsm - f2lsm;
/* cc      write(luo,123) asm,adj,eslsm,f2lsm,pf2 */
/* cc123   format('ASM=',5f11.4) */
    sigd_1.asm__ = max(sigd_1.asm__,0.f);
/*  UPPER DECILE */
    pes = 0.f;
    if (mufs_1.yfot[3] > 0.f) {
	dummy = mufs_1.yfot[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
    }
    dummy = mufs_1.yhpf[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
/*  UPPER DECILE SIGNAL LEVEL ADJUSTMENT TO MEDIAN */
    r__1 = 1.f - pes;
    sigd_1.dsu = ton_1.sl * 1.28f - ((real)r_lg10(&r__1) * 10.f + eslsm) - ((
	    real)r_lg10(&pf2) * 10.f + f2lsm);
    sigd_1.dsu = max(sigd_1.dsu,.5f);
/*  LOWER DECILE. */
    pes = 0.f;
    if (mufs_1.yhpf[3] > 0.f) {
	dummy = mufs_1.yhpf[3];
	pes = (real)prbmuf_(&ftab, &dummy, &dummy, &c__4);
	pes = max(.1f,pes);
	pes = min(.9f,pes);
    }
    dummy = mufs_1.yfot[2];
    pf2 = (real)prbmuf_(&ftab, &dummy, &dummy, &c__3);
    pf2 = max(.1f,pf2);
/* cc      PF2 = AMIN1(0.9, PF2)       !  this added 5/12/2005 GRH */
/* LOWER DECILE SIGNAL LEVEL ADJUSTMENT TO MEDIAN */
    r__1 = 1.f - pes;
    sigd_1.dsl = ton_1.su * 1.28f - ((real)r_lg10(&r__1) * -10.f - eslsm) - ((
	    real)r_lg10(&pf2) * -10.f - f2lsm);
    sigd_1.dsl = max(1.f,sigd_1.dsl);
    return 0;
} /* sigdis_alex__ */

