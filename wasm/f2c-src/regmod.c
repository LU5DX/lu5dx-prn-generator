/* ./voacapw/regmod.f -- translated by f2c (version 20200916).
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
    integer ipfg;
} gh_ipfg__;

#define gh_ipfg__1 gh_ipfg__

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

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

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* Table of constant values */

static doublereal c_b2 = 1.98;
static integer c__4 = 4;
static integer c__1 = 1;
static integer c__2 = 2;

/* ###regmod.for */
/* Subroutine */ int regmod_(void)
{
    /* Initialized data */

    static integer lx[3] = { 1,3,5 };

    /* Format strings */
    static char fmt_1116[] = "(\002prob(im)=\002,f10.3)";
    static char fmt_1111[] = "(\002lat,lon=\002,4f10.4,f10.2)";
    static char fmt_1112[] = "(\002ipfg=\002,2i5)";
    static char fmt_1117[] = "(\002freq=\002,f10.3)";

    /* System generated locals */
    integer i__1;
    real r__1, r__2;
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *), cos(doublereal), r_lg10(real *)
	    , exp(doublereal), sqrt(doublereal), log(doublereal), sin(
	    doublereal), atan(doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer k, l;
    static real p, y, ac, bc;
    static integer ig, im;
    static real yg, pf, xv, del, hop, psi, phe, adx, bcx, esd;
    static integer igx;
    static real xkm, xls, cpr, cdel, heff, geff;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static integer ihop, itry;
    static real path, xnsq, hnux, sinp, secp, obfu, obfl, fmhz, sins, secs, 
	    pros, teff, hops, cpsi, spsi, tanp, sphe, xmuf, xfac, xrat, xlsl, 
	    xlsu, dummy, xtlos;
    static integer ismod;
    static real sphet, cphet, ghlos, xlswo, fvfot, fvhpf;
    extern real pwrdb_(real *);
    static real dummy1, dummy2, fsdead;
    extern real prbmuf_(real *, real *, real *, integer *);
    static real xlslwo, xlsuwo;

    /* Fortran I/O blocks */
    static cilist io___51 = { 0, 6, 0, fmt_1116, 0 };
    static cilist io___52 = { 0, 6, 0, fmt_1111, 0 };
    static cilist io___53 = { 0, 6, 0, fmt_1112, 0 };
    static cilist io___60 = { 0, 99, 0, "(13h \"REGMOD\" LY=,I1,19h FRQ,XMUF"
	    ",YMUF,RAT=,3F6.2,  F5.2,11h  OTMs,OTM=,2F6.2)", 0 };
    static cilist io___69 = { 0, 99, 0, "(2(5X,A,2F7.2))", 0 };
    static cilist io___70 = { 0, 6, 0, fmt_1117, 0 };


/* --------------------------------- */

/*     THIS ROUTINE FINDS ALL MODES FOR THE CURRENT FREQUENCY AND THE */
/*     DISTANCE FROM THE IONOGRAM (NO SPORADIC E MODES - SEE SUBROUTINE */
/*     ESMOD) THIS IS FOR A GIVEN HOP DISTANCE SET IN SUBROUTINE LUFFY */


/*  TEMPORARILY FILL  A SELECTED MODES INTO COMMON/ZON */
/*  SHOULD DO THIS BY A EQUAL TAKEOFF ANGLE SEARCH IN COMMON/REFLX/ */
/*  WILL USE  COMMON/MODES/ NOW. THIS IS A ONE SAMPLE AREA FOR CORRECT */
/*  DISTANCE  AT ALL SAMPLE AREAS. FOR A SHORT PATH THESE RESULTS ARE */
/*  CORRECT. MODES THAT GO ALL SAMPLE AREAS ARE GOOD. BUT SOME GOOD MODES */
/*  MAY BE MISSED THIS WAY. */
/*  SELECT SAMPLE AREA TO BE USED BY CRITICAL FREQUENCIES. */
/*  SET BY CALL TO SUBROUTINE SANG FROM SUBROUTINE LUFFY */
/*  RELATE 3 IONOSPHERES TO 5 SAMPLE AREAS */
/* cc      if(gcdkm.gt.10000. .and. mspec.eq.121) return */
    k = frq_1.jmode;
    l = lx[k - 1];
/* .....USE AVERAGE ABSORBTION INDEX FROM SUBROUTINE SIGDIS */
    ac = sigd_1.acav * 677.2f;
    d__1 = (doublereal) (frq_1.freq + geog_1.gyz[l - 1]);
    bc = (real)pow_dd(&d__1, &c_b2);
/* .....IHOP IS THE NUMBER OF HOPS (GHOP IS FROM SUBROUTINE LUFFY) */
    ihop = don_1.gcd / modes_1.ghop + .01f;
    hop = (real) ihop;
/*  NOW ADD LOSSES */
    for (im = 1; im <= 7; ++im) {
	itry = 1;
/* .....PRESET IN COMMON/ZON/ */
	zon_1.hn[im - 1] = -1.f;
	zon_1.hp[im - 1] = -1.f;
	if (im >= 7) {
	    goto L240;
	}
	if (itry < 1) {
	    goto L240;
	}
	if (modes_1.hpmod[im + k * 6 - 7] <= 0.f) {
	    goto L240;
	}
/*   FREE SPACE LOSS LOSS RELATIVE TO AN ISOTROPIC RADIATOR */
	del = con_1.d2r * modes_1.delmod[im + k * 6 - 7];
/* Computing MIN */
	r__1 = del, r__2 = con_1.d2r * 89.99f;
	del = min(r__1,r__2);
	cdel = (real)cos(del);
	psi = modes_1.ghop * .5f;
	phe = con_1.pio2 - psi - del;
	path = (modes_1.hpmod[im + k * 6 - 7] + con_1.rz * (1.f - (real)cos(
		psi))) * 2.f / (real)cos(phe);
	path = (r__1 = path * hop, abs(r__1));
/* .....TIME DELAY */
	zon_1.timed[im - 1] = path / con_1.vofl;
/* .....FREE SPACE LOSSES */
/* cc      write(luo,1) im,timed(im),hop,path,gcdkm */
/* cc1     format('timed=',i5,4f15.5) */
	r__1 = path * frq_1.freq;
	zon_1.fslos[im - 1] = (real)r_lg10(&r__1) * 20.f + 32.45f;
	if (ron_1.fi[k * 3 - 3] - modes_1.fvmod[im + k * 6 - 7] >= 0.f) {
	    goto L106;
	} else {
	    goto L125;
	}
/*  D-E MODE */
L106:
	if (sigd_1.htloss - modes_1.htmod[im + k * 6 - 7] <= 0.f) {
	    goto L110;
	} else {
	    goto L115;
	}
/* .....XNSQ IS THE COLLISION FREQUENCY TERM */
L110:
	xnsq = 10.2f;
	goto L120;
L115:
	hnux = (modes_1.htmod[im + k * 6 - 7] - 70.f) * 3.f / 18.f + 61.f;
	xnsq = sigd_1.xnuz * (real)exp((real)((hnux - 60.f) * -2.f / 
		sigd_1.hnu));
L120:
/* .....SECANT PHE FOR REFLECTION AREA - THE CLASSICAL HEIGHT OF 100 KM */
/* .....IS ASSUMED FOR HTMOD .GT. 100 KM */
/* Computing MIN */
	r__1 = 100.f, r__2 = modes_1.htmod[im + k * 6 - 7];
	heff = min(r__1,r__2);
	sinp = con_1.rz * cdel / (con_1.rz + heff);
	secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
	zon_1.abps[im - 1] = secp * ac / (bc + xnsq);
/* .....ABSORPTION LOSS BUT REMOVE E LAYER BENDING EFFECT */
/* Computing MAX */
	r__1 = modes_1.fvmod[im + k * 6 - 7] / ron_1.fi[k * 3 - 3];
	xv = max(r__1,sigd_1.xve);
	adx = sigd_1.afe + sigd_1.bfe * (real)log(xv);
	secp = 1.f / (real)sin((real)(del + psi));
	bcx = bc;
/* .....DEVIATION TERM FOR HIGH ANGLE RAYS, PLUS E LAYER BENDING EFFECT */
	d__1 = (doublereal) (modes_1.fvmod[im + k * 6 - 7] + geog_1.gyz[l - 1]
		);
	zon_1.adv[im - 1] = secp * modes_1.afmod[im + k * 6 - 7] * ((real)
		pow_dd(&d__1, &c_b2) + xnsq) / (bcx + xnsq) + adx;
/* .....SET ES OBSCURATION TO 0.0 FOR D - E MODES */
	zon_1.obf[im - 1] = 0.f;
	obfu = 0.f;
	obfl = 0.f;
	goto L160;
/*   F LAYER MODES */
L125:
/* .....COLLISION FREQUENCY TERM */
/* .....HTMOD .GT. 100KM FOR F LAYER */
	xnsq = 10.2f;
	sinp = con_1.rz * cdel / (con_1.rz + 100.f);
	secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
/* .....ABSORPTION LOSS */
	zon_1.abps[im - 1] = secp * ac / (bc + xnsq);
	secp = 1.f / (real)sin((real)(del + psi));
/* .....DEVIATIVE LOSS TERM FOR HIGH ANGLE MODES */
	d__1 = (doublereal) (modes_1.fvmod[im + k * 6 - 7] + geog_1.gyz[l - 1]
		);
	zon_1.adv[im - 1] = secp * modes_1.afmod[im + k * 6 - 7] * ((real)
		pow_dd(&d__1, &c_b2) + xnsq) / (bc + xnsq);
/*  ES OBSCURATION LOSS */
	zon_1.obf[im - 1] = 0.f;
	obfu = 0.f;
	obfl = 0.f;
	if (es_1.fs[k * 3 - 2] <= 0.f) {
	    goto L160;
	}
/* .....FOR LOW FREQUENCIES, INCLUSION OF REGULAR E INTO SPORADIC E CAUSES */
/* .....PROBLEM, SEE ALSO SUBROUTINE SIGDIS */
	fsdead = (real) rays_1.ifob[(k * 30 + 3) * 40 - 1240];
	fsdead /= 1e3f;
	fsdead = min(fsdead,3.f);
	fmhz = max(frq_1.freq,fsdead);
	sins = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	secs = 1.f / (real)sqrt((real)(1.f - sins * sins));
/* .....MEDIAN MUF FOR THIS HOP, NOT FOR THE PATH. */
/* .....PRBMUF IS THE PROBABILITY FUNCTION */
/* .....NOTE LIMIT ON LOSS */
	esd = es_1.fs[k * 3 - 2] * secs;
	dummy = mufs_1.ymuf[3];
	pros = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
	pros = min(pros,.9f);
	r__1 = 1.f - pros;
	zon_1.obf[im - 1] = (real)r_lg10(&r__1) * -10.f;
	esd = es_1.fs[k * 3 - 3] * secs;
/* .....UPPER DECILE OBSCURATION AT ES FOT */
	dummy = mufs_1.yfot[3];
	pros = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
	pros = min(pros,.9f);
	r__1 = 1.f - pros;
	obfu = (real)r_lg10(&r__1) * -10.f;
/* .....LOWER DECILE OBSCURATION AT ES HPF */
	dummy = mufs_1.yhpf[3];
	pros = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
	pros = min(pros,.9f);
	r__1 = 1.f - pros;
	obfl = (real)r_lg10(&r__1) * -10.f;
L160:
	y = 0.f;
	i__1 = ron_1.km;
	for (ig = 1; ig <= i__1; ++ig) {
	    igx = -ig;
	    gain_(&igx, &del, &frq_1.freq, &yg, &geff);
/* L185: */
	    y += yg;
	}
	xkm = (real) ron_1.km;
/* .....AVERAGE GROUND LOSS */
	zon_1.grlos[im - 1] = y / xkm;
/*  ANTENNA GAINS */
/* 125PC      if(MSPEC.ne.125)then */
/* .......GAIN AT TRANSMITTER */
	gain_(&c__1, &del, &frq_1.freq, &dummy, &teff);
	zon_1.tgain[im - 1] = dummy;
/* .......GAIN AT RECEIVER */
	gain_(&c__2, &del, &frq_1.freq, &dummy1, &dummy2);
	zon_1.rgain[im - 1] = dummy1;
	zon_1.eff[im - 1] = dummy2;
/* 125PC      else */
/* .......set gains and EFF to 0. dB or unity */
/* 125PC        tgain(im)=0. */
/* 125PC        rgain(im)=0. */
/* 125PC        EFF(im)=0. */
/* 125PC      ENDIF */
/* .....NOTE ONLY 2 HOPS FOR THE OBSCURATION */
	hops = min(hop,2.f);
	xtlos = zon_1.fslos[im - 1] + hop * (zon_1.abps[im - 1] + zon_1.adv[
		im - 1]) + zon_1.grlos[im - 1] * (hop - 1.f) + hops * 
		zon_1.obf[im - 1] + sigd_1.asm__ - zon_1.rgain[im - 1] - 
		zon_1.tgain[im - 1];
/* cc      write(luo,123) xtlos,im,fslos(im),hop,abps(im),adv(im),grlos(im), */
/* cc     +               obf(im),asm */
/* cc123   format('xtlos=',f9.2,i4,7f9.2) */
/* .....BEGINNING OF TRANSMISSION LOSS DISTRIBUTION */
	ismod = modes_1.itmod[im + k * 6 - 7];
	sphet = con_1.rz * cdel / (con_1.rz + modes_1.htmod[im + k * 6 - 7]);
	cphet = 1.f - sphet * sphet;
	cphet = max(1e-6f,cphet);
	cphet = (real)sqrt(cphet);
/* .....MUF FOR THIS HOP DISTANCE */
/* %lc:gsp, change 1a     12 Jan 1995,                        subroutine  regmod */
/* %lc    "prob()" is the array to be printed as fdays in methods 16-23, and */
/* %lc    "MODE PROB" in method 25.  This change is to base fdays on the specific */
/* %lc    hop muf, not path muf.  This change supercedes fdays code below.  See */
/* %lc    change 1b.  Note: the code above for CPHET is problematic and does not */
/* %lc    give a correct "hop muf." It may be correct for its other uses, though. */
/* %lc    A better "hop muf" is calculated in this added code.  The original is */
/* %lc    preserved for its original uses. */
/* %lc begin change */
	psi = don_1.gcd / 2.f;
	psi /= hop;
	cpsi = (real)cos(psi);
	spsi = (real)sin(psi);
	tanp = spsi / (1.f - cpsi + mufs_1.hpmuf[ismod - 1] / con_1.rz);
	phe = (real)atan(tanp);
	del = con_1.pio2 - phe - psi;
	cdel = (real)cos(del);
	sphe = con_1.rz * cdel / (con_1.rz + mufs_1.htmuf[ismod - 1]);
	xmuf = mufs_1.fvmuf[ismod - 1] / (real)sqrt((real)(1.f - sphe * sphe))
		;
	dummy = mufs_1.ymuf[ismod - 1];
	zon_1.prob[im - 1] = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod)
		;
/*          add more loss when MUFday gets very low but put a limit on it. */
/*          Extra loss goes from 0 to 24dB for MUFday .0001 to .0000001 */
/*          this was added 11/11/2006 for problems posed by Jim Tabor */
/* cc      if(prob(im).le..000001) prob(im)=.000001       !  put a limit on low probability (GRH 5/12/2005) */
/*  this is MUFday */
	if (zon_1.prob[im - 1] < 1e-4f) {
	    if (zon_1.prob[im - 1] <= 0.f) {
		s_wsfe(&io___51);
		do_fio(&c__1, (char *)&zon_1.prob[im - 1], (ftnlen)sizeof(
			real));
		e_wsfe();
		s_wsfe(&io___52);
		do_fio(&c__1, (char *)&don_1.tlatd, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.tlongd, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.rlatd, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.rlongd, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
		e_wsfe();
		s_wsfe(&io___53);
		do_fio(&c__1, (char *)&gh_ipfg__1.ipfg, (ftnlen)sizeof(
			integer));
		do_fio(&c__1, (char *)&contrl_1.mspec, (ftnlen)sizeof(integer)
			);
		e_wsfe();
		s_stop("", (ftnlen)0);
	    }
	    xfac = (real)r_lg10(&zon_1.prob[im - 1]);
	    if (xfac > -4.f) {
		xfac = -4.f;
	    }
	    if (xfac < -7.f) {
		xfac = -7.f;
	    }
	    ghlos = (xfac + 4.f) * 8.f;
	    xtlos -= ghlos;
	}
/* %lc. end change 1a */
	xmuf = mufs_1.fvmuf[ismod - 1] / cphet;
	dummy = mufs_1.ymuf[ismod - 1];
/* cc      write(luo,'(''before prbmuf='',3f12.6,i5)') freq,xmuf,dummy,ismod */
	p = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
	if (p <= 1e-6f) {
	    p = 1e-6f;
	}
/*  put a limit on low probability (GRH 5/12/2005) */
	xls = (real)r_lg10(&p) * -10.f / cphet;
/* cc      write(luo,'(''xls='',3f12.6)') xls,p,cphet */
	if ((inform_1.info & 2) > 0) {
	    xrat = xmuf / dummy;
	    xlswo = xls * cphet;
	    s_wsfe(&io___60);
	    do_fio(&c__1, (char *)&ismod, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xmuf, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&dummy, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xrat, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xls, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xlswo, (ftnlen)sizeof(real));
	    e_wsfe();
	}
/* .....MEDIAN */
	xtlos += xls * hop;
/* cc      write(luo,'(''xtlos='',3f10.3)') xtlos,xls,hop */
	cpr = mufs_1.fvmuf[ismod - 1] / mufs_1.ymuf[ismod - 1];
	fvfot = mufs_1.yfot[ismod - 1] * cpr;
	xmuf = fvfot / cphet;
	dummy = mufs_1.yfot[ismod - 1];
	pf = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
	if (pf <= 1e-6f) {
	    pf = 1e-6f;
	}
/*  put a limit on low probability (GRH 5/12/2005) */
	xlsl = (real)r_lg10(&pf) * -10.f / cphet;
	fvhpf = mufs_1.yhpf[ismod - 1] * cpr;
	xmuf = fvhpf / cphet;
	dummy = mufs_1.yhpf[ismod - 1];
	pf = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
	if (pf <= 1e-6f) {
	    pf = 1e-6f;
	}
/*  put a limit on low probability (GRH 5/12/2005) */
	xlsu = (real)r_lg10(&pf) * -10.f / cphet;
	if ((inform_1.info & 2) > 0) {
	    xlslwo = xlsl * cphet;
	    xlsuwo = xlsu * cphet;
	    s_wsfe(&io___69);
	    do_fio(&c__1, "L-DECILE} OTMs,OTM=", (ftnlen)19);
	    do_fio(&c__1, (char *)&xlsl, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xlslwo, (ftnlen)sizeof(real));
	    do_fio(&c__1, "U-DECILE} OTMs,OTM=", (ftnlen)19);
	    do_fio(&c__1, (char *)&xlsu, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xlsuwo, (ftnlen)sizeof(real));
	    e_wsfe();
	}

/* DECILES OF SIGNAL LEVEL */

/* %lc:gsp, comment change 12 Jan 1995,                      subroutine  regmod */
/* %lc Despite the name, tllow is the signal level - lower decile; tlhgh is the */
/* %lc signal level - upper decile. */
	zon_1.tllow[im - 1] = sigd_1.dsl + hops * (obfl - zon_1.obf[im - 1]) 
		+ hop * (xlsl - xls);
	zon_1.tlhgh[im - 1] = sigd_1.dsu + hops * (zon_1.obf[im - 1] - obfu) 
		+ hop * (xls - xlsu);
/* Computing MIN */
	r__1 = zon_1.tllow[im - 1];
	zon_1.tllow[im - 1] = min(r__1,25.f);
/* Computing MIN */
	r__1 = zon_1.tlhgh[im - 1];
	zon_1.tlhgh[im - 1] = min(r__1,25.f);
/* .....ENDING OF TRANSMISSION LOSS DISTRIBUTION */

/* .....THIS IS F.DAYS (NOT USED ELSEWHERE) */
/* %lc:gsp, change 1b     12 Jan 1995,                       subroutine  regmod */
/* %lc      the next two lines have been superceded by change 1a above. */
/* %lc            DUMMY = YMUF(ISMOD) */
/* %lc            PROB(IM) = PRBMUF(FREQ,DUMMY,DUMMY,ISMOD) */
/* %lc. end change 1b */
	itry = -1;
	zon_1.tloss[im - 1] = xtlos;
/* .....FLDST(IM) IS FIELD STRENGTH */
/* .....SIGPOW(IM) IS SIGNAL */
/* .....SN(IM) IS SIGNAL TO NOISE */
/* .....B(IM) IS RADIATION ANGLE */
/* .....NMODE(IM) IS MODE */
/* .....HP(IM) IS VIRTUAL HEIGHT */
/* .....HN(IM) IS NUMBER OF HOPS */
	if (frq_1.freq <= 0.f) {
	    s_wsfe(&io___70);
	    do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
	    e_wsfe();
	    s_stop("", (ftnlen)0);
	}
	zon_1.fldst[im - 1] = (real)pwrdb_(&frq_1.freq) + 107.2f + (real)
		r_lg10(&frq_1.freq) * 20.f - xtlos - zon_1.rgain[im - 1];
	zon_1.sigpow[im - 1] = (real)pwrdb_(&frq_1.freq) - xtlos;
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------          SN(IM) = SIGPOW(IM) - RCNSE */
	zon_1.sn[im - 1] = zon_1.sigpow[im - 1] - anois_1.rcnse - zon_1.eff[
		im - 1];
	zon_1.b[im - 1] = modes_1.delmod[im + k * 6 - 7];
	zon_1.nmode[im - 1] = ismod;
	zon_1.hp[im - 1] = modes_1.hpmod[im + k * 6 - 7];
	zon_1.hn[im - 1] = (real) ihop;
L240:
	;
    }
    return 0;
} /* regmod_ */

