/* ./voacapw/settxr.f -- translated by f2c (version 20200916).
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
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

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
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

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
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

struct {
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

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

/* Table of constant values */

static doublereal c_b12 = 1.98;
static integer c__4 = 4;
static integer c__1 = 1;

/* ###settxr.for */
/* Subroutine */ int settxr_(void)
{
    extern /* Subroutine */ int settxr_alex__(void), settxr_orig__(void);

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
/*      common /CVERSN/ VERSN */
/*      character VERSN*8 */
    if (*(unsigned char *)&cversn_1.versn[7] == 'A' || *(unsigned char *)&
	    cversn_1.versn[7] == 'a') {
	settxr_alex__();
/*  use Alex's modified version */
    } else {
	settxr_orig__();
/*  use original version */
    }
    return 0;
} /* settxr_ */

/* -------------------------------- */
/* Subroutine */ int settxr_orig__(void)
{
    /* System generated locals */
    integer i__1;
    real r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *), cos(doublereal), exp(
	    doublereal), sqrt(doublereal), log(doublereal), r_lg10(real *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k;
    static real p, y, ac, bc;
    static integer ia, ig, jj, im, is;
    static real yg, xv, del;
    static integer iln;
    static real adx, esd;
    static integer igx;
    static real xkm, xls, cdel, heff, dend;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static real geff, xhpm, xhop, xnsq, hnux, sinp, secp, fmhz, sins, secs, 
	    teff, pros, dummy, sphet, cphet, xlswo, fsdead;
    extern real prbmuf_(real *, real *, real *, integer *);

    /* Fortran I/O blocks */
    static cilist io___40 = { 0, 99, 0, "(2(A,I2),A,2F7.2,A,2F7.2)", 0 };


/* -------------------------------- */
/* ------------ SUBROUTINES SETRCR AND SETTMT COMBINED  1/10/91 FJR */

/*     THIS SUBROUTINE CALCULATES THE LOSSES, ETC. FOR ALL */
/*     MODES AT THE TRANSMITTER/RECEIVER END */

/* 125PC      common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* 125PC     +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* 125PC      integer*2 imddl,igdfx,itlos,ihpfx,lNANG */
/* 125PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* ---------------------------------------------------------------- */
/* .....FOR MAX. NUMBER OF HOPS */
    dend = min(4e3f,don_1.gcdkm);
/* cc      write(12,'(''amind='',f10.5)') amind */
    for (jj = 1; jj <= 2; ++jj) {
	iln = 0;
	k = frq_1.itxrcp[jj - 1];
	for (ia = 1; ia <= 45; ++ia) {
	    reflx_1.gml[ia + k * 45 - 46] = -999.f;
/* L10: */
	    reflx_1.fhp[ia + k * 45 - 46] = 999.f;
	}
	for (ia = 1; ia <= 45; ++ia) {
/* .....DOES THE MODE EXIST (QUESTION MARK) */
	    if (reflx_1.hpflx[ia + k * 45 - 46] - 70.f >= 0.f) {
		goto L75;
	    } else {
		goto L90;
	    }
/* .....NUMBER OF HOPS */
L75:
	    xhpm = dend / reflx_1.gdflx[ia + k * 45 - 46];
/* .....MUST HAVE AT LEAST ONE FOR SHORT PATHS */
	    if (xhpm - .9f >= 0.f) {
		goto L76;
	    } else {
		goto L80;
	    }
L76:
	    if (reflx_1.delfx[ia + k * 45 - 46] - don_1.amind >= 0.f) {
		goto L95;
	    } else {
		goto L80;
	    }
L80:
	    ;
	}
L90:
/*  PENETRATED LAYER, TRY OVER THE MUF MODE. */
/* .....SO IF NONE FAILS, INCLUDE OVER-THE-MUF */
	im = mufs_1.modmuf;
	reflx_1.delfx[k * 45 - 45] = mufs_1.delmuf[im - 1];
	reflx_1.hpflx[k * 45 - 45] = mufs_1.hpmuf[im - 1];
	reflx_1.htflx[k * 45 - 45] = mufs_1.htmuf[im - 1];
	reflx_1.fvflx[k * 45 - 45] = mufs_1.fvmuf[im - 1];
	reflx_1.afflx[k * 45 - 45] = mufs_1.afmuf[im - 1];
	xhop = (real) mufs_1.nhopmf[im - 1];
	reflx_1.gdflx[k * 45 - 45] = don_1.gcdkm / xhop;
	reflx_1.imode[k * 45 - 45] = mufs_1.modmuf;
L95:
	d__1 = (doublereal) (frq_1.freq + geog_1.gyz[k - 1]);
	bc = (real)pow_dd(&d__1, &c_b12);
	ac = geog_1.abiy[k - 1] * 677.2f;
	for (ia = 1; ia <= 45; ++ia) {
/* .....PRESET ARRAYS */
	    losx_1.tgainx[ia + k * 45 - 46] = -10.f;
	    losx_1.andvx[ia + k * 45 - 46] = 1e3f;
	    losx_1.advx[ia + k * 45 - 46] = 1e3f;
	    losx_1.grlosx[ia + k * 45 - 46] = 0.f;
/* .....MODE GOOD (QUESTION MARK)  ONE IS. */
/* cc      write(12,14) ia,k,hpflx(ia,k),delfx(ia,k) */
/* cc14    format('ia,k,hpflx,delfx=',2i5,2f10.4) */
	    if (reflx_1.hpflx[ia + k * 45 - 46] < 70.f) {
		goto L250;
	    }
/* .....CHECK FOR MINIMUM */
	    if (reflx_1.delfx[ia + k * 45 - 46] < don_1.amind) {
		goto L250;
	    }
	    del = reflx_1.delfx[ia + k * 45 - 46] * con_1.d2r;
/*  radiation angle */
	    cdel = (real)cos(del);
/* .....E MODE (QUESTION MARK) */
	    if (ron_1.fi[k * 3 - 3] < reflx_1.fvflx[ia + k * 45 - 46]) {
		goto L125;
	    }
/*  D-E  LAYER MODES. */
/* .....VERY LOW REFLECTIONS (QUESTION MARK) */
	    if (sigd_1.htloss <= reflx_1.htflx[ia + k * 45 - 46]) {
		xnsq = 10.2f;
	    } else {
		hnux = (reflx_1.htflx[ia + k * 45 - 46] - 70.f) * 3.f / 18.f 
			+ 61.f;
/* .....COLLISION FREQUENCY */
		xnsq = sigd_1.xnuz * (real)exp((real)((hnux - 60.f) * -2.f / 
			sigd_1.hnu));
	    }
/* Computing MIN */
	    r__1 = 100.f, r__2 = reflx_1.htflx[ia + k * 45 - 46];
	    heff = min(r__1,r__2);
	    sinp = con_1.rz * cdel / (con_1.rz + heff);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] = secp * ac / (bc + xnsq);
/* Computing MAX */
	    r__1 = reflx_1.fvflx[ia + k * 45 - 46] / ron_1.fi[k * 3 - 3];
	    xv = max(r__1,sigd_1.xve);
/* .....CORRECTION FOR E LAYER */
	    adx = sigd_1.afe + sigd_1.bfe * (real)log(xv);
	    sinp = con_1.rz * cdel / (con_1.rz + reflx_1.hpflx[ia + k * 45 - 
		    46]);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....DEVIATIVE LOSS + CORRECTION */
	    d__1 = (doublereal) (reflx_1.fvflx[ia + k * 45 - 46] + geog_1.gyz[
		    k - 1]);
	    losx_1.advx[ia + k * 45 - 46] = secp * reflx_1.afflx[ia + k * 45 
		    - 46] * ((real)pow_dd(&d__1, &c_b12) + xnsq) / (bc + xnsq)
		     + adx;
/* .....ES OBSCURATION, NONE */
	    losx_1.aofx[ia + k * 45 - 46] = 0.f;
	    goto L160;
/*  F LAYER MODES */
L125:
	    xnsq = 10.2f;
	    sinp = con_1.rz * cdel / (con_1.rz + 100.f);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] = secp * ac / (bc + xnsq);
	    sinp = con_1.rz * cdel / (con_1.rz + reflx_1.hpflx[ia + k * 45 - 
		    46]);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....DEVIATIVE LOSS */
	    d__1 = (doublereal) (reflx_1.fvflx[ia + k * 45 - 46] + geog_1.gyz[
		    k - 1]);
	    losx_1.advx[ia + k * 45 - 46] = secp * reflx_1.afflx[ia + k * 45 
		    - 46] * ((real)pow_dd(&d__1, &c_b12) + xnsq) / (bc + xnsq)
		    ;
/*  ES OBSCURTION LOSS */
	    losx_1.aofx[ia + k * 45 - 46] = 0.f;
/* .....SPORADIC E EXISTS (QUESTION MARK) */
	    if (es_1.fs[k * 3 - 2] <= 0.f) {
		goto L160;
	    }
	    fsdead = (real) rays_1.ifob[(k * 30 + 3) * 40 - 1240];
	    fsdead /= 1e3f;
	    fmhz = max(frq_1.freq,fsdead);
	    sins = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	    secs = 1.f / (real)sqrt((real)(1.f - sins * sins));
/* .....MUF THIS DISTANCE */
	    esd = es_1.fs[k * 3 - 2] * secs;
	    dummy = mufs_1.ymuf[3];
	    p = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
	    p = max(.1f,p);
	    p = min(.9f,p);
/* .....OBSCURATION */
	    r__1 = 1.f - p;
	    losx_1.aofx[ia + k * 45 - 46] = (real)r_lg10(&r__1) * -10.f;
L160:
/* GROUND LOSS */
	    y = 0.f;
	    i__1 = ron_1.km;
	    for (ig = 1; ig <= i__1; ++ig) {
		igx = -ig;
		gain_(&igx, &del, &frq_1.freq, &yg, &geff);
/* L170: */
		y += yg;
	    }
	    xkm = (real) ron_1.km;
/* .....AVERAGE GROUND LOSS */
	    losx_1.grlosx[ia + k * 45 - 46] = y / xkm;
/* ANTENNA GAINS */
/* 125PC      IF(MSPEC.EQ.125)THEN */
/* 125PC        TGAINX(IA,K) =0. */
/* 125PC      ELSE */
	    gain_(&jj, &del, &frq_1.freq, &y, &teff);
	    losx_1.tgainx[ia + k * 45 - 46] = y;
	    if (jj == 2) {
		losx_1.efflp[ia - 1] = teff;
	    }
/* 125PC      ENDIF */
	    sphet = con_1.rz * cdel / (con_1.rz + reflx_1.htflx[ia + k * 45 - 
		    46]);
	    cphet = 1.f - sphet * sphet;
	    cphet = max(1e-8f,cphet);
	    cphet = (real)sqrt(cphet);
/* -----????????????????? */
	    is = reflx_1.imode[ia + k * 45 - 46];
	    is = mufs_1.modmuf;
/* -----????????????????? */
	    dummy = mufs_1.ymuf[is - 1];
	    pros = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &is);
/* .....OVER-THE-MUF, MEDIAN */
	    xls = (real)r_lg10(&pros) * -10.f / cphet;
	    if ((inform_1.info & 2) > 0) {
		xlswo = xls * cphet;
		s_wsfe(&io___40);
		do_fio(&c__1, " \"SETTXR\" LAY=", (ftnlen)14);
		do_fio(&c__1, (char *)&is, (ftnlen)sizeof(integer));
		do_fio(&c__1, "  IA=", (ftnlen)5);
		do_fio(&c__1, (char *)&ia, (ftnlen)sizeof(integer));
		do_fio(&c__1, "  FRQ,YMUF=", (ftnlen)11);
		do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&dummy, (ftnlen)sizeof(real));
		do_fio(&c__1, "   MD OTMs,OTM=", (ftnlen)15);
		do_fio(&c__1, (char *)&xls, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&xlswo, (ftnlen)sizeof(real));
		e_wsfe();
	    }
/* ADD ADJUSTMENT TO ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] += xls;
	    allmode_1.prob[jj - 1] = pros;
	    ++iln;
/* 125PC      IF(MSPEC.EQ.125)THEN */
/* 125PC      itlos(ILN,JJ,IFQN,IUR,ISZ,ISP)=(andvx(ia,k)+advx(ia,k)+.05)*10. */
/* 125PC      imod=IMODE(ia,k) */
/* 125PC      imddl(ILN,JJ,IFQN,IUR,ISZ,ISP)=imod*10000+(delfx(ia,k)+.05)*10. */
/* 125PC      ihpfx(ILN,JJ,IFQN,IUR,ISZ,ISP)=(hpflx(ia,k)+.05)*10. */
/* 125PC      igdfx(ILN,JJ,IFQN,IUR,ISZ,ISP)=(GDFLX(IA,K)+.5) */
/* 125PC      ENDIF */
L250:
	    ;
	}
/* 125PC      IF(MSPEC.EQ.125)LNANG(JJ,IFQN,IUR,ISZ,ISP)=ILN */
/* L1000: */
    }
    return 0;
} /* settxr_orig__ */

/* -------------------------------- */
/* ###settxr.for */
/* Subroutine */ int settxr_alex__(void)
{
    /* Initialized data */

    static integer lx[3] = { 1,3,5 };

    /* System generated locals */
    integer i__1;
    real r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *), cos(doublereal), exp(
	    doublereal), sqrt(doublereal), log(doublereal), r_lg10(real *);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k;
    static real p, y, ac, bc;
    static integer ia, ig, jj, im, is;
    static real yg, xv, del;
    static integer iln;
    static real adx, esd;
    static integer igx;
    static real xkm, xls, cdel, heff, geff, dend;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static real xhop, xnsq, hnux, sinp, secp, fmhz, sins, secs, teff, pros;
    static logical found;
    static real dummy, sphet, cphet, xlswo, fsdead;
    extern real prbmuf_(real *, real *, real *, integer *);

    /* Fortran I/O blocks */
    static cilist io___81 = { 0, 99, 0, "(2(A,I2),A,2F7.2,A,2F7.2)", 0 };


/* -------------------------------- */
/* ------------ SUBROUTINES SETRCR AND SETTMT COMBINED  1/10/91 FJR */

/*     THIS SUBROUTINE CALCULATES THE LOSSES, ETC. FOR ALL */
/*     MODES AT THE TRANSMITTER/RECEIVER END */

/* 125PC      common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* 125PC     +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* 125PC      integer*2 imddl,igdfx,itlos,ihpfx,lNANG */
/* 125PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* ---------------------------------------------------------------- */
/* >>>>>A.S. */
/* <<<<< */
/* .....FOR MAX. NUMBER OF HOPS */
    dend = min(4e3f,don_1.gcdkm);
/* cc      write(12,'(''amind='',f10.5)') amind */
    for (jj = 1; jj <= 2; ++jj) {
	iln = 0;
	k = frq_1.itxrcp[jj - 1];
	for (ia = 1; ia <= 45; ++ia) {
	    reflx_1.gml[ia + k * 45 - 46] = -999.f;
/* L10: */
	    reflx_1.fhp[ia + k * 45 - 46] = 999.f;
	}
/* >>>>>A.S. */
/*     check if any good modes exist */
/*     mark bad modes with HPFLX = 0 */
	found = FALSE_;
	for (ia = 1; ia <= 45; ++ia) {
	    if (ia > losx_1.iaftxr[k - 1]) {
		goto L75;
	    }
/* end of HPFLX reached */
	    if (reflx_1.hpflx[ia + k * 45 - 46] < 70.f) {
		goto L75;
	    }
/* end of HPFLX reached */
	    if (reflx_1.delfx[ia + k * 45 - 46] < don_1.amind) {
		goto L75;
	    }
/* below the minimum angle */
	    if (dend / reflx_1.gdflx[ia + k * 45 - 46] - .9f < 0.f) {
		goto L75;
	    }
/*     good mode */
/* less than one hop */
	    found = TRUE_;
	    goto L80;
/*     bad mode */
L75:
	    reflx_1.hpflx[ia + k * 45 - 46] = 0.f;
L80:
	    ;
	}
	if (found) {
	    goto L95;
	}
/* <<<<< */
/*  PENETRATED LAYER, TRY OVER THE MUF MODE. */
/* .....SO IF NONE FAILS, INCLUDE OVER-THE-MUF */
	im = mufs_1.modmuf;
	reflx_1.delfx[k * 45 - 45] = mufs_1.delmuf[im - 1];
	reflx_1.hpflx[k * 45 - 45] = mufs_1.hpmuf[im - 1];
	reflx_1.htflx[k * 45 - 45] = mufs_1.htmuf[im - 1];
	reflx_1.fvflx[k * 45 - 45] = mufs_1.fvmuf[im - 1];
	reflx_1.afflx[k * 45 - 45] = mufs_1.afmuf[im - 1];
	xhop = (real) mufs_1.nhopmf[im - 1];
	reflx_1.gdflx[k * 45 - 45] = don_1.gcdkm / xhop;
	reflx_1.imode[k * 45 - 45] = mufs_1.modmuf;
L95:
/* >>>>>A.S. */
	d__1 = (doublereal) (frq_1.freq + geog_1.gyz[lx[k - 1] - 1]);
	bc = (real)pow_dd(&d__1, &c_b12);
/* <<<<< */
	ac = geog_1.abiy[k - 1] * 677.2f;
	for (ia = 1; ia <= 45; ++ia) {
/* .....PRESET ARRAYS */
	    losx_1.tgainx[ia + k * 45 - 46] = -10.f;
	    losx_1.andvx[ia + k * 45 - 46] = 1e3f;
	    losx_1.advx[ia + k * 45 - 46] = 1e3f;
	    losx_1.grlosx[ia + k * 45 - 46] = 0.f;
/* .....MODE GOOD (QUESTION MARK)  ONE IS. */
/* cc      write(12,14) ia,k,hpflx(ia,k),delfx(ia,k) */
/* cc14    format('ia,k,hpflx,delfx=',2i5,2f10.4) */
	    if (reflx_1.hpflx[ia + k * 45 - 46] < 70.f) {
		goto L250;
	    }
/* .....CHECK FOR MINIMUM */
/* >>>>>A.S. */
/*      this line was causing problems and has been removed */
/*      no need to check DELFX */
/*      since all bad modes now have HPFLX = 0 */
/*      IF(DELFX(IA,K).lt.AMIND) go to 250 */
/* <<<<< */
	    del = reflx_1.delfx[ia + k * 45 - 46] * con_1.d2r;
/*  radiation angle */
	    cdel = (real)cos(del);
/* .....E MODE (QUESTION MARK) */
	    if (ron_1.fi[k * 3 - 3] < reflx_1.fvflx[ia + k * 45 - 46]) {
		goto L125;
	    }
/*  D-E  LAYER MODES. */
/* .....VERY LOW REFLECTIONS (QUESTION MARK) */
	    if (sigd_1.htloss <= reflx_1.htflx[ia + k * 45 - 46]) {
		xnsq = 10.2f;
	    } else {
		hnux = (reflx_1.htflx[ia + k * 45 - 46] - 70.f) * 3.f / 18.f 
			+ 61.f;
/* .....COLLISION FREQUENCY */
		xnsq = sigd_1.xnuz * (real)exp((real)((hnux - 60.f) * -2.f / 
			sigd_1.hnu));
	    }
/* Computing MIN */
	    r__1 = 100.f, r__2 = reflx_1.htflx[ia + k * 45 - 46];
	    heff = min(r__1,r__2);
	    sinp = con_1.rz * cdel / (con_1.rz + heff);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] = secp * ac / (bc + xnsq);
/* Computing MAX */
	    r__1 = reflx_1.fvflx[ia + k * 45 - 46] / ron_1.fi[k * 3 - 3];
	    xv = max(r__1,sigd_1.xve);
/* .....CORRECTION FOR E LAYER */
	    adx = sigd_1.afe + sigd_1.bfe * (real)log(xv);
	    sinp = con_1.rz * cdel / (con_1.rz + reflx_1.hpflx[ia + k * 45 - 
		    46]);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....DEVIATIVE LOSS + CORRECTION */
/* >>>>>A.S. */
	    d__1 = (doublereal) (reflx_1.fvflx[ia + k * 45 - 46] + geog_1.gyz[
		    lx[k - 1] - 1]);
	    losx_1.advx[ia + k * 45 - 46] = secp * reflx_1.afflx[ia + k * 45 
		    - 46] * ((real)pow_dd(&d__1, &c_b12) + xnsq) / (bc + xnsq)
		     + adx;
/* <<<<< */
/* .....ES OBSCURATION, NONE */
	    losx_1.aofx[ia + k * 45 - 46] = 0.f;
	    goto L160;
/*  F LAYER MODES */
L125:
	    xnsq = 10.2f;
	    sinp = con_1.rz * cdel / (con_1.rz + 100.f);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] = secp * ac / (bc + xnsq);
	    sinp = con_1.rz * cdel / (con_1.rz + reflx_1.hpflx[ia + k * 45 - 
		    46]);
	    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....DEVIATIVE LOSS */
/* >>>>>A.S. */
	    d__1 = (doublereal) (reflx_1.fvflx[ia + k * 45 - 46] + geog_1.gyz[
		    lx[k - 1] - 1]);
	    losx_1.advx[ia + k * 45 - 46] = secp * reflx_1.afflx[ia + k * 45 
		    - 46] * ((real)pow_dd(&d__1, &c_b12) + xnsq) / (bc + xnsq)
		    ;
/* <<<<< */
/*  ES OBSCURTION LOSS */
	    losx_1.aofx[ia + k * 45 - 46] = 0.f;
/* .....SPORADIC E EXISTS (QUESTION MARK) */
	    if (es_1.fs[k * 3 - 2] <= 0.f) {
		goto L160;
	    }
	    fsdead = (real) rays_1.ifob[(k * 30 + 3) * 40 - 1240];
	    fsdead /= 1e3f;
	    fmhz = max(frq_1.freq,fsdead);
	    sins = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	    secs = 1.f / (real)sqrt((real)(1.f - sins * sins));
/* .....MUF THIS DISTANCE */
	    esd = es_1.fs[k * 3 - 2] * secs;
	    dummy = mufs_1.ymuf[3];
	    p = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
	    p = max(.1f,p);
	    p = min(.9f,p);
/* .....OBSCURATION */
	    r__1 = 1.f - p;
	    losx_1.aofx[ia + k * 45 - 46] = (real)r_lg10(&r__1) * -10.f;
L160:
/* GROUND LOSS */
	    y = 0.f;
	    i__1 = ron_1.km;
	    for (ig = 1; ig <= i__1; ++ig) {
		igx = -ig;
		gain_(&igx, &del, &frq_1.freq, &yg, &geff);
/* L170: */
		y += yg;
	    }
	    xkm = (real) ron_1.km;
/* .....AVERAGE GROUND LOSS */
	    losx_1.grlosx[ia + k * 45 - 46] = y / xkm;
/* ANTENNA GAINS */
/* 125PC      IF(MSPEC.EQ.125)THEN */
/* 125PC        TGAINX(IA,K) =0. */
/* 125PC      ELSE */
	    gain_(&jj, &del, &frq_1.freq, &y, &teff);
	    losx_1.tgainx[ia + k * 45 - 46] = y;
	    if (jj == 2) {
		losx_1.efflp[ia - 1] = teff;
	    }
/* 125PC      ENDIF */
	    sphet = con_1.rz * cdel / (con_1.rz + reflx_1.htflx[ia + k * 45 - 
		    46]);
	    cphet = 1.f - sphet * sphet;
	    cphet = max(1e-8f,cphet);
	    cphet = (real)sqrt(cphet);
/* -----????????????????? */
	    is = reflx_1.imode[ia + k * 45 - 46];
	    is = mufs_1.modmuf;
/* -----????????????????? */
	    dummy = mufs_1.ymuf[is - 1];
	    pros = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &is);
/* .....OVER-THE-MUF, MEDIAN */
	    xls = (real)r_lg10(&pros) * -10.f / cphet;
	    if ((inform_1.info & 2) > 0) {
		xlswo = xls * cphet;
		s_wsfe(&io___81);
		do_fio(&c__1, " \"SETTXR\" LAY=", (ftnlen)14);
		do_fio(&c__1, (char *)&is, (ftnlen)sizeof(integer));
		do_fio(&c__1, "  IA=", (ftnlen)5);
		do_fio(&c__1, (char *)&ia, (ftnlen)sizeof(integer));
		do_fio(&c__1, "  FRQ,YMUF=", (ftnlen)11);
		do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&dummy, (ftnlen)sizeof(real));
		do_fio(&c__1, "   MD OTMs,OTM=", (ftnlen)15);
		do_fio(&c__1, (char *)&xls, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&xlswo, (ftnlen)sizeof(real));
		e_wsfe();
	    }
/* ADD ADJUSTMENT TO ABSORPTION LOSS */
	    losx_1.andvx[ia + k * 45 - 46] += xls;
	    allmode_1.prob[jj - 1] = pros;
	    ++iln;
/* 125PC      IF(MSPEC.EQ.125)THEN */
/* 125PC      itlos(ILN,JJ,IFQN,IUR,ISZ,ISP)=(andvx(ia,k)+advx(ia,k)+.05)*10. */
/* 125PC      imod=IMODE(ia,k) */
/* 125PC      imddl(ILN,JJ,IFQN,IUR,ISZ,ISP)=imod*10000+(delfx(ia,k)+.05)*10. */
/* 125PC      ihpfx(ILN,JJ,IFQN,IUR,ISZ,ISP)=(hpflx(ia,k)+.05)*10. */
/* 125PC      igdfx(ILN,JJ,IFQN,IUR,ISZ,ISP)=(GDFLX(IA,K)+.5) */
/* 125PC      ENDIF */
L250:
	    ;
	}
/* 125PC      IF(MSPEC.EQ.125)LNANG(JJ,IFQN,IUR,ISZ,ISP)=ILN */
/* L1000: */
    }
    return 0;
} /* settxr_alex__ */

