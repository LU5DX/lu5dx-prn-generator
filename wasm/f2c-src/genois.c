/* ./voacapw/genois.f -- translated by f2c (version 20200916).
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
    integer mode_n1__, mode_n2__, mode_n3__;
} c_noise__;

#define c_noise__1 c_noise__

struct {
    real xn_atnos__, xn_galactic__, xn_mmn__;
} c_noises__;

#define c_noises__1 c_noises__

struct {
    integer method_used__;
} c_method_used__;

#define c_method_used__1 c_method_used__

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sygu, sygl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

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
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

struct {
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

/* Table of constant values */

static real c_b10 = 3.f;
static integer c__2 = 2;
static real c_b12 = 0.f;
static doublereal c_b14 = 10.;

/* ###genois.for */
/* Subroutine */ int genois_(void)
{
    /* Initialized data */

    static real conn[6] = { 27.7f,27.7f,27.7f,28.6f,37.5f,29.1f };
    static real xnint[6] = { 76.8f,72.5f,67.2f,53.6f,83.2f,65.2f };
    static real dfac = 7.87384f;
    static real bfac = 30.99872f;
    static real cfac = 5.56765f;

    /* System generated locals */
    real r__1, r__2, r__3;
    doublereal d__1, d__2, d__3;

    /* Builtin functions */
    integer s_cmp(char *, char *, ftnlen, ftnlen);
    double exp(doublereal), r_lg10(real *), pow_dd(doublereal *, doublereal *)
	    , log(doublereal), sqrt(doublereal);

    /* Local variables */
    static real atnos_sav__;
    static doublereal al;
    static integer ma;
    static doublereal au;
    static real dx, dq;
    static integer im;
    static doublereal vl;
    static real pv;
    static doublereal vu, al1, al2, al3;
    extern /* Subroutine */ int genois_old__(void);
    static doublereal au1, au2, au3, vl1, vl2, vl3, vu1, vu2, vu3;
    static real dla;
    static integer man;
    static real dua, sma;
    static doublereal dxx;
    static real sua, sla, dug, dlg, smg, sug, slg, dum, dlm, sum, smm, slm, 
	    qpa, qpg, qpm;
    static doublereal dxx2, dxx3;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static real reff, dume, atnz, atnx, sigz, sigx, slop, gdum, rnse, sygl1, 
	    sygl2, sygl3, sygu1, sygu2, sygu3, atnos, sigsq, xnois, xrnse;
    extern /* Subroutine */ int genfam_(real *, integer *, real *, real *, 
	    real *, real *, real *, real *, real *, real *);
    static doublereal sigtsql, sigtsqu;

/*          GENOIS for Power sum #1 = Spaulding's original with Caruana modification */
/*          This is the change per ITU submission to ITU-R P.372-8 April 2007 GRH */
/*  (rcnse_x,du_x,dl_x,sigm_x,sygu_x,sygl_x,rnse) */
/* -------------------------------- */
/* -------------------------------- */

/*     THIS ROUTINE COMPUTES THE COMBINED NOISE DISTRIBUTION - as prescribed */
/*       in ITS Report 87-212 "Updated NOISE Model for use in IONCAP" */

/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....MAN-MADE NOISE LEVELS */
/*                   #1         #2        #3     #4     #5     #6 */
/*               industrial residential  rural remote  noisy  quiet */
/*         -27.7 for #4 (remote) changed 4/13/07 from -28.6 per GRH to match ITU report */
/*         changed back 8/14/07 to match ITU Rec372 - Radio Noise */


/*        7.87384=SQRT(2 * 1.282**2 * 4.34294**2) */

/*       30.99872=(1.282**2)*(4.34294**2) */

/*        5.56765=4.34294 * 1.282 */

/* .....DATA ARE FA VALUES AT 1 MHZ */

/* .....ATNU, ATNY ARE DB .GT. KTB FOR 1 MHZ */
/* .....ATNZ, ATNX ARE DB .GT. KTB FOR FREQ */
/* .....ATNOS, GNOS, XNOIS ARE DB .GT. KTB FOR ALL CALCULATIONS */
/* .....AND ARE CONVERTED TO DBW(1 HZ BWDTH) AT END OF ROUTINE */
/* .....UPPER LIMIT IS 55 MHZ FOR NOISE */
    if (s_cmp(alpha_1.nyear, " 2089", (ftnlen)5, (ftnlen)5) == 0) {
/*  use old genois */
	genois_old__();
	return 0;
    }
    dume = min(frq_1.freq,55.f);
    man = ion_1.noise;

/*     FREQUENCY DEPENDENT ATMOSPHERIC NOISE */

    if (two_1.f2d[0] >= 0.f) {
	goto L90;
    } else {
	goto L85;
    }
/* .....NO IONOSPHERIC LONG TERM DATA BASE FILE */
/* .....FORCE MAN-MADE NOISE OR GALACTIC NOISE */
L85:
    atnos = 204.f;
    atnos = 0.f;
    dua = 9.f;
    dla = 7.f;
    sma = 3.f;
    sua = 1.5f;
    sla = 1.5f;
    goto L95;
L90:
/* .....FREQUENCY DEPENDENCE */
    genfam_(&don_1.rlat, &anois_1.kj, &dume, &anois_1.atnu, &atnz, &
	    anois_1.du, &anois_1.dl, &anois_1.sigm, &anois_1.sygu, &
	    anois_1.sygl);
/* cc      write(luo,'(''genfam='',i5,5f10.4)') kj,freq,atnu,atnz,du,dl */
    genfam_(&don_1.rlat, &anois_1.jk, &dume, &anois_1.atny, &atnx, &dx, &dq, &
	    sigz, &sigx, &sigsq);
/* cc      write(luo,'(''genfam='',i5,5f10.4)') jk,freq,atny,atnx,dx,dq */
/* .....BEGIN INTERPOLATION ON LOCAL TIME */
    slop = (r__1 = anois_1.cc - anois_1.tm, abs(r__1)) / 4.f;
    atnos = atnz + (atnx - atnz) * slop;
/* cc      atnos=atnz */
/* cc      dua=du */
/* cc      dla=dl */
/* cc      sma=sigm */
/* cc      sua=sygu */
/* cc      sla=sygl */
/* cc      write(luo,'(''atnos='',5f10.4)') atnos,atnz,atnx,atnz,slop */
    dua = anois_1.du + (dx - anois_1.du) * slop;
    dla = anois_1.dl + (dq - anois_1.dl) * slop;
    sma = anois_1.sigm + (sigz - anois_1.sigm) * slop;
    sua = anois_1.sygu + (sigx - anois_1.sygu) * slop;
    sla = anois_1.sygl + (sigsq - anois_1.sygl) * slop;
/* cc      write(luo,'(''atnos='',3f10.4)') atnos,dua,dla */
/* .....END OF INTERPOLATION ON LOCAL TIME */

/*     (DUA/DFAC)**2=(DUA/1.282)**2/(2*4.34294**2) */
/*                  =(DUA/SQRT(2*1.282**2*4.34294**2))**2 */
/*                  =(DUA/7.87384)**2 */

L95:
    atnos_sav__ = atnos;
/* xxx      if(mode_n1.eq.0) atnos=204. */
/* cc      if(mode_n1.eq.0) atnos=0. */
/* Computing 2nd power */
    r__1 = dua / dfac;
    au1 = (real)exp((real)(r__1 * r__1 + atnos / 4.34294f));
/* cc      write(*,'(''au='',4f15.4)') au,dua,dfac,atnos */
    vu1 = au1 * au1 * ((real)exp((real)(dua * dua / bfac)) - 1.f);
/* Computing 2nd power */
    r__1 = dla / dfac;
    al1 = (real)exp((real)(r__1 * r__1 + atnos / 4.34294f));

/*     DLA*DLA/BFAC=(DLA/1.282)**2/(4.34294)**2 */
/*                 =DLA**2/30.99872 */

    vl1 = al1 * al1 * ((real)exp((real)(dla * dla / bfac)) - 1.f);
/* xxx      if(mode_n1.eq.0) then         !  ignore Atmospheric noise */
/* xxx         au1=0. */
/* xxx         vu1=0. */
/* xxx         al1=0. */
/* xxx         vl1=0. */
/* xxx      end if */
    atnos = atnos_sav__;
/* **************************************************************** */

/*     GALACTIC NOISE */

    ton_1.gnos = 52.f - (real)r_lg10(&frq_1.freq) * 23.f;
    dug = 2.f;
    dlg = 2.f;
    smg = .5f;
    sug = .2f;
    slg = .2f;
    c_noise__1.mode_n2__ = 1;
/* xxx      if(mode_n2.eq.0) gnos=0.    !  ignore galactic noise */
/* cc      write(*,'(''gnos='',f10.4)') gnos */
/* Computing 2nd power */
    r__1 = dug / dfac;
    au2 = (real)exp((real)(r__1 * r__1 + ton_1.gnos / 4.34294f));
    vu2 = au2 * au2 * ((real)exp((real)(dug * dug / bfac)) - 1.f);
/* Computing 2nd power */
    r__1 = dlg / dfac;
    al2 = (real)exp((real)(r__1 * r__1 + ton_1.gnos / 4.34294f));
    vl2 = al2 * al2 * ((real)exp((real)(dlg * dlg / bfac)) - 1.f);
/* cc      write(*,'(''gnos ='',3f10.4)') gnos,dug,dlg */
    if (frq_1.freq <= ron_1.fi[ron_1.kfx * 3 - 1]) {
/* cc      if(mode_n2.eq.0) then         !  ignore Galactic noise */
/*  Galactic noise does not penetrate -- ignore */
	c_noise__1.mode_n2__ = 0;
/*  ignore Galactic noise */
	ton_1.gnos = 0.f;
	au2 = 0.f;
	vu2 = 0.f;
	al2 = 0.f;
	vl2 = 0.f;
    }
/* **************************************************************** */

/*     MAN MADE NOISE */

    man = ion_1.noise;
    xnois = (real) man;
    ma = abs(man);
    ton_1.znoise = xnois;
    if (man < 0) {
	goto L120;
    } else if (man == 0) {
	goto L114;
    } else {
	goto L115;
    }
/* .....INDICATES -164 ON USER INPUT */
L114:
    ma = 4;
    goto L120;
/* .....CONVERT 3 MHZ DB .LT. 1 WATT INPUT VALUE TO FA AT 1 MHZ */
L115:
    xnois = 204.f - xnois + 13.22f;
/* .....OBTAIN FA AT DESIRED FREQUENCY */
    xnois -= (real)r_lg10(&frq_1.freq) * 27.7f;
    goto L125;
/* .....NEGATIVE ON USER INPUT INDICATES INDEX */
L120:
    ma = min(4,ma);
    xnois = xnint[ma - 1] - conn[ma - 1] * (real)r_lg10(&frq_1.freq);
    ton_1.znoise = 204.f - xnint[ma - 1] + conn[ma - 1] * (real)r_lg10(&c_b10)
	    ;
/*  3 MHz noise */
L125:
    dum = 9.7f;
/* cc      write(luo,'(''znoise='',2f12.5,i5)') znoise,xnois,man */
    dlm = 6.f;
    sum = 1.5f;
    smm = 5.4f;
    slm = 1.5f;
/* xxx      if(mode_n3.eq.0) xnois=0. */
/* Computing 2nd power */
    r__1 = dum / dfac;
    au3 = (real)exp((real)(r__1 * r__1 + xnois / 4.34294f));
    vu3 = au3 * au3 * ((real)exp((real)(dum * dum / bfac)) - 1.f);
/* Computing 2nd power */
    r__1 = dlm / dfac;
    al3 = (real)exp((real)(r__1 * r__1 + xnois / 4.34294f));
    vl3 = al3 * al3 * ((real)exp((real)(dlm * dlm / bfac)) - 1.f);
/* cc      write(*,'(''mnos ='',3f10.4)') xnois,dum,dlm */
/* xxx      if(mode_n3.eq.0) then         !  ignore Man-Made noise */
/* xxx         au3=0. */
/* xxx         vu3=0. */
/* xxx         al3=0. */
/* xxx         vl3=0. */
/* xxx      end if */
/* **************************************************************** */
    vu = vu1 + vu2 + vu3;
    vl = vl1 + vl2 + vl3;
    au = au1 + au2 + au3;
    al = al1 + al2 + al3;
/* cc      write(*,'(''vu='',4e15.7)') vu,vu1,vu2,vu3 */
/* cc      write(*,'(''vl='',4e15.7)') vl,vl1,vl2,vl3 */
/* cc      write(*,'(''au='',4e15.7)') au,au1,au2,au3 */
/* cc      write(*,'(''al='',4e15.7)') al,al1,al2,al3 */
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....RECEIVER ANTENNA EFFICIENCY */
/* 125PC      if(MSPEC.eq.125)then */
/* .......set rec EFF to 0. dB or unity */
/* 125PC        reff=0. */
/* 125PC      else */
    reff = 0.f;
    gain_(&c__2, &c_b12, &frq_1.freq, &gdum, &reff);
/* 125PC      ENDIF */
/* .....SET ARRAY FOR ALL POSSIBLE MODES */
    for (im = 1; im <= 6; ++im) {
/* L196: */
	zon_1.eff[im - 1] = reff;
    }
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....NOW DETERMINATION OF NOISE LEVEL IS ITS-78 (HFMUFES4) */
/* .....SWITCH TO DB .GT. WATT */
/* cc      write(luo,'(''atnos,gnos,xnois='',3f10.4)') atnos,gnos,xnois */
    atnos += -204.f;
    ton_1.gnos += -204.f;
    xnois += -204.f;
    c_noises__1.xn_atnos__ = atnos;
    c_noises__1.xn_galactic__ = ton_1.gnos;
    c_noises__1.xn_mmn__ = xnois;
    d__1 = (doublereal) (atnos * .1f);
    d__2 = (doublereal) (ton_1.gnos * .1f);
    d__3 = (doublereal) (xnois * .1f);
    rnse = (real)log((real)((real)pow_dd(&c_b14, &d__1) + (real)pow_dd(&c_b14,
	     &d__2) + (real)pow_dd(&c_b14, &d__3))) * 4.34294f;
/* ************************************************************ */
/*          This is where Spaulding's original replaces simple power sum */
/* ************************************************************ */
    sigtsqu = log(vu / (au * au) + 1.);
    sigtsql = log(vl / (al * al) + 1.);
    c_method_used__1.method_used__ = 2;
    if (dua <= 12.f && dla <= 12.f) {
	goto L200;
    }
/* ************************************************************ */
/*          This is where Caruana's modification begins */
/* ************************************************************ */
/*          see if the Spaulding method is going to breakdown */
/* use Spaulding original */
    dxx = rnse;
/*  this is the simple power sum */
    dxx += 204.f;
    dxx2 = (log(au) - dxx / 4.34294) * 2.;
    dxx3 = (log(al) - dxx / 4.34294) * 2.;
/* cc      dxx3=2.d0*(dlog(al)-rnse/4.34294d0) */
/* cc      write(*,'(''dxx='',8f15.5)') atnos,gnos,xnois,dxx,dxx2, */
/* cc     +       dxx3,sigtsqu,au */
    if (sigtsqu > dxx2 && dxx2 > 0.f) {
	c_method_used__1.method_used__ = 1;
	sigtsqu = dxx2;
/* cc         sigtsql=dxx3   !  problem with Spaulding, limit SIGTSQl */
/*  problem with Spaulding, limit SIGTSQu */
    }
    if (sigtsql > dxx3 && dxx3 > 0.f) {
	c_method_used__1.method_used__ = 1;
	sigtsql = dxx3;
/*  problem with Spaulding, limit SIGTSQl */
    }
/* ************************************************************ */
/*          End Caruana's modification */
/* ************************************************************ */
L200:
    xrnse = (log(au) - sigtsqu / 2.f) * 4.34294f - 204.f;
/* cc      write(luo,'(''xrnse='',5f15.4)') xrnse,au,sigtsq,xnois,rnse */
/* .....UPPER DECILE */

/*     CFAC=4.34294*1.282 */
/*         =5.56765 */

    anois_1.du = cfac * sqrt(sigtsqu);
/* .....LOWER DECILE */
    anois_1.dl = cfac * sqrt(sigtsql);
    d__1 = (doublereal) ((atnos - xrnse) * .1f);
    qpa = (real)pow_dd(&c_b14, &d__1);
/* xxx      if(mode_n1.eq.0) QPA=0.      !  no atmospheric noise requested */
    d__1 = (doublereal) ((ton_1.gnos - xrnse) * .1f);
    qpg = (real)pow_dd(&c_b14, &d__1);
    if (c_noise__1.mode_n2__ == 0) {
	qpg = 0.f;
    }
/* .....PREDICTION ERRORS */
/* .....SIGM IS MEDIAN, SYGU IS UPPER AND SYGL IS LOWER */
/*  no galactic    noise requested */
    d__1 = (doublereal) ((xnois - xrnse) * .1f);
    qpm = (real)pow_dd(&c_b14, &d__1);
/* xxx      if(mode_n3.eq.0) QPM=0.      !  no man-made    noise requested */
/* Computing 2nd power */
    r__1 = qpa * sma;
/* Computing 2nd power */
    r__2 = qpg * smg;
/* Computing 2nd power */
    r__3 = qpm * smm;
    anois_1.sigm = (real)sqrt((real)(r__1 * r__1 + r__2 * r__2 + r__3 * r__3))
	    ;

/*     0.23026=1.0/4.34294 */

/*  /QP */
    pv = qpa * (real)exp((real)((dua - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sua;
/* Computing 2nd power */
    r__2 = (pv - qpa) * sma;
    sygu1 = r__1 * r__1 + r__2 * r__2;
    pv = qpg * (real)exp((real)((dug - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sug;
/* Computing 2nd power */
    r__2 = (pv - qpg) * smg;
    sygu2 = r__1 * r__1 + r__2 * r__2;
    pv = qpm * (real)exp((real)((dum - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sum;
/* Computing 2nd power */
    r__2 = (pv - qpm) * smm;
    sygu3 = r__1 * r__1 + r__2 * r__2;
    anois_1.sygu = (real)sqrt((real)(sygu1 + sygu2 + sygu3));
    pv = qpa * (real)exp((real)((dla - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sla;
/* Computing 2nd power */
    r__2 = (pv - qpa) * sma;
    sygl1 = r__1 * r__1 + r__2 * r__2;
    pv = qpg * (real)exp((real)((dlg - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * slg;
/* Computing 2nd power */
    r__2 = (pv - qpg) * smg;
    sygl2 = r__1 * r__1 + r__2 * r__2;
/* CCC  SYGL=SYGL+(PV*SLG)**2+((PV-QPG)*SMA)**2    !  as in this commented line */
/*  original code used SMA */
    pv = qpm * (real)exp((real)((dlm - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * slm;
/* Computing 2nd power */
    r__2 = (pv - qpm) * smm;
    sygl3 = r__1 * r__1 + r__2 * r__2;
    anois_1.sygl = (real)sqrt((real)(sygl1 + sygl2 + sygl3));
/* ************************************************************** */
/*          End Spaulding's original */
/* ************************************************************** */
/* cc      write(*,'(''sigm ='',4f12.4)') sigm,sma,smg,smm */
/* cc      write(*,'(''sigu ='',4f12.4)') sygu,sua,sug,sum */
/* cc      write(*,'(''sigl ='',4f12.4)') sygl,sla,slg,slm */
/* cc      write(*,'(''xrnse='',5f12.4)') */
/* cc     +   xrnse+204.,atnos+204.,gnos+204.,xnois+204.,rnse+204. */
/* cc      write(*,'(''QP   ='',3f12.4)') qpa,qpg,qpm */

/*     RCVR SITE NOISE = TOTAL NOISE + ANTENNA EFFICENCY (ADDED TO */
/*                       SIGNAL WITH GAIN) */

/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------          210 RCNSE = XRNSE + reff */
    anois_1.rcnse = xrnse;
    ton_1.xnoise = xnois;
/* xxx      rcnse_x=rcnse */
/* cc      write(luo,'(''xnois='',5f10.4)') rcnse,rcnse+204.,atnos+204., */
/* cc     +          gnos+204.,xnois+204. */
/* xxx      du_x=du */
/* xxx      dl_x=dl */
/* xxx      sigm_x=sigm */
/* xxx      sygu_x=sygu */
/* xxx      sygl_x=sygl */
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
    return 0;
} /* genois_ */

/* -------------------------------- */
/* ###genois.for */
/* Subroutine */ int genois_old__(void)
{
    /* Initialized data */

    static real xnint[4] = { 76.8f,72.5f,67.2f,53.6f };
    static real dfac = 7.87384f;
    static real bfac = 30.99872f;
    static real cfac = 5.56765f;

    /* System generated locals */
    real r__1, r__2, r__3;
    doublereal d__1;

    /* Builtin functions */
    double exp(doublereal), r_lg10(real *), log(doublereal), sqrt(doublereal),
	     pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static real al;
    static integer ma;
    static real dx, dq, au, at, vl;
    static integer im;
    static real pv, vu, dla;
    static integer man;
    static real dua, sma, sua, sla, dug, dlg, smg, sug, slg, dum, dlm, sum, 
	    smm, slm, qpa, qpg, qpm;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static real reff, dume, conn, atnz, atnx, sigz, sigx, slop, gdum, atnos, 
	    sigsq, xnois, xrnse;
    extern /* Subroutine */ int genfam_(real *, integer *, real *, real *, 
	    real *, real *, real *, real *, real *, real *);
    static real sigtsq;

/* -------------------------------- */

/*     THIS ROUTINE COMPUTES THE COMBINED NOISE DISTRIBUTION - as prescribed */
/*       in ITS Report 87-212 "Updated NOISE Model for use in IONCAP" */

/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....MAN-MADE NOISE LEVELS */


/*        7.87384=SQRT(2 * 1.282**2 * 4.34294**2) */

/*       30.99872=(1.282**2)*(4.34294**2) */

/*        5.56765=4.34294 * 1.282 */

/* .....DATA ARE FA VALUES AT 1 MHZ */

/* .....ATNU, ATNY ARE DB .GT. KTB FOR 1 MHZ */
/* .....ATNZ, ATNX ARE DB .GT. KTB FOR FREQ */
/* .....ATNOS, GNOS, XNOIS ARE DB .GT. KTB FOR ALL CALCULATIONS */
/* .....AND ARE CONVERTED TO DBW(1 HZ BWDTH) AT END OF ROUTINE */
/* .....UPPER LIMIT IS 55 MHZ FOR NOISE */
    dume = min(frq_1.freq,55.f);
    man = ion_1.noise;

/*     FREQUENCY DEPENDENT ATMOSPHERIC NOISE */

    if (two_1.f2d[0] >= 0.f) {
	goto L90;
    } else {
	goto L85;
    }
/* .....NO IONOSPHERIC LONG TERM DATA BASE FILE */
/* .....FORCE MAN-MADE NOISE OR GALACTIC NOISE */
L85:
    atnos = 204.f;
    dua = 9.f;
    dla = 7.f;
    sma = 3.f;
    sua = 1.5f;
    sla = 1.5f;
    goto L95;
L90:
/* .....FREQUENCY DEPENDENCE */
    genfam_(&don_1.rlat, &anois_1.kj, &dume, &anois_1.atnu, &atnz, &
	    anois_1.du, &anois_1.dl, &anois_1.sigm, &anois_1.sygu, &
	    anois_1.sygl);
/* cc      write(luo,'(''Genfam='',i5,3f10.4)') kj,freq,atnu,atnz */
    genfam_(&don_1.rlat, &anois_1.jk, &dume, &anois_1.atny, &atnx, &dx, &dq, &
	    sigz, &sigx, &sigsq);
/* cc      write(luo,'(''Genfam='',i5,3f10.4)') jk,freq,atny,atnx */
/* .....BEGIN INTERPOLATION ON LOCAL TIME */
    slop = (r__1 = anois_1.cc - anois_1.tm, abs(r__1)) / 4.f;
    atnos = atnz + (atnx - atnz) * slop;
/* cc      write(luo,'(''atnos='',5f10.4)') atnos,atnz,atnx,atnz,slop */
    dua = anois_1.du + (dx - anois_1.du) * slop;
    dla = anois_1.dl + (dq - anois_1.dl) * slop;
    sma = anois_1.sigm + (sigz - anois_1.sigm) * slop;
    sua = anois_1.sygu + (sigx - anois_1.sygu) * slop;
    sla = anois_1.sygl + (sigsq - anois_1.sygl) * slop;
/* .....END OF INTERPOLATION ON LOCAL TIME */

/*     (DUA/DFAC)**2=(DUA/1.282)**2/(2*4.34294**2) */
/*                  =(DUA/SQRT(2*1.282**2*4.34294**2))**2 */
/*                  =(DUA/7.87384)**2 */

L95:
/* Computing 2nd power */
    r__1 = dua / dfac;
    au = (real)exp((real)(r__1 * r__1 + atnos / 4.34294f));
/* cc      write(luo,'(''au='',4f15.4)') au,dua,dfac,atnos */
    vu = au * au * ((real)exp((real)(dua * dua / bfac)) - 1.f);
/* Computing 2nd power */
    r__1 = dla / dfac;
    al = (real)exp((real)(r__1 * r__1 + atnos / 4.34294f));

/*     DLA*DLA/BFAC=(DLA/1.282)**2/(4.34294)**2 */
/*                 =DLA**2/30.99872 */

    vl = al * al * ((real)exp((real)(dla * dla / bfac)) - 1.f);

/*     GALACTIC NOISE */

    if (frq_1.freq <= ron_1.fi[ron_1.kfx * 3 - 1]) {
/*  FI(3,..) is F2 critical frequency */
	ton_1.gnos = 0.f;
/*  GALACTIC NOISE DOES NOT PENETRATE */
    } else {
	ton_1.gnos = 52.f - (real)r_lg10(&frq_1.freq) * 23.f;
    }
    dug = 2.f;
/* cc      write(luo,'(''gnos='',f10.4)') gnos */
/* Computing 2nd power */
    r__1 = dug / dfac;
    at = (real)exp((real)(r__1 * r__1 + ton_1.gnos / 4.34294f));
    au += at;
    vu += at * at * ((real)exp((real)(dug * dug / bfac)) - 1.f);
    dlg = 2.f;
/* Computing 2nd power */
    r__1 = dlg / dfac;
    at = (real)exp((real)(r__1 * r__1 + ton_1.gnos / 4.34294f));
    al += at;
    vl += at * at * ((real)exp((real)(dlg * dlg / bfac)) - 1.f);
    smg = .5f;
    sug = .2f;
    slg = .2f;

/*     MAN MADE NOISE */

    man = ion_1.noise;
    xnois = (real) man;
    ma = abs(man);
    ton_1.znoise = xnois;
    if (man < 0) {
	goto L120;
    } else if (man == 0) {
	goto L114;
    } else {
	goto L115;
    }
/* .....INDICATES -164 ON USER INPUT */
L114:
    ma = 4;
    goto L120;
/* .....CONVERT 3 MHZ DB .LT. 1 WATT INPUT VALUE TO FA AT 1 MHZ */
L115:
    xnois = 204.f - xnois + 13.22f;
/* .....OBTAIN FA AT DESIRED FREQUENCY */
    xnois -= (real)r_lg10(&frq_1.freq) * 27.7f;
    goto L125;
/* .....NEGATIVE ON USER INPUT INDICATES INDEX */
L120:
    ma = min(4,ma);
    conn = 27.7f;
/* cc      IF (MA.EQ.4) CONN=28.6    !  removed 4/13/2007 GRH */
    xnois = xnint[ma - 1] - conn * (real)r_lg10(&frq_1.freq);
    ton_1.znoise = 204.f - xnint[ma - 1] + 13.22f;
L125:
    dum = 9.7f;
/* Computing 2nd power */
    r__1 = dum / dfac;
    at = (real)exp((real)(r__1 * r__1 + xnois / 4.34294f));
    au += at;
    vu += at * at * ((real)exp((real)(dum * dum / bfac)) - 1.f);
    dlm = 6.f;
/* Computing 2nd power */
    r__1 = dlm / dfac;
    at = (real)exp((real)(r__1 * r__1 + xnois / 4.34294f));
    al += at;
    vl += at * at * ((real)exp((real)(dlm * dlm / bfac)) - 1.f);
    sum = 1.5f;
    smm = 5.4f;
    slm = 1.5f;
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....RECEIVER ANTENNA EFFICIENCY */
/* 125PC      if(MSPEC.eq.125)then */
/* .......set rec EFF to 0. dB or unity */
/* 125PC        reff=0. */
/* 125PC      else */
    gain_(&c__2, &c_b12, &frq_1.freq, &gdum, &reff);
/* 125PC      ENDIF */
/* .....SET ARRAY FOR ALL POSSIBLE MODES */
    for (im = 1; im <= 6; ++im) {
/* L196: */
	zon_1.eff[im - 1] = reff;
    }
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* .....NOW DETERMINATION OF NOISE LEVEL IS ITS-78 (HFMUFES4) */
/* .....SWITCH TO DB .GT. WATT */
/* cc      write(luo,'(''atnos,gnos,xnois='',3f10.4)') atnos,gnos,xnois */
    atnos += -204.f;
    ton_1.gnos += -204.f;
    xnois += -204.f;
    sigtsq = (real)log((real)(vu / (au * au) + 1.f));
    xrnse = ((real)log(au) - sigtsq / 2.f) * 4.34294f - 204.f;
/* cc      write(luo,'(''xrnse='',3f15.4)') xrnse,au,sigtsq */
/* .....UPPER DECILE */

/*     CFAC=4.34294*1.282 */
/*         =5.56765 */

    anois_1.du = cfac * (real)sqrt(sigtsq);
    sigtsq = (real)log((real)(vl / (al * al) + 1.f));
/* .....LOWER DECILE */
    anois_1.dl = cfac * (real)sqrt(sigtsq);
    if (metset_1.itrun - 8 != 0) {
	goto L205;
    } else {
	goto L210;
    }
L205:
    d__1 = (doublereal) ((atnos - xrnse) * .1f);
    qpa = (real)pow_dd(&c_b14, &d__1);
    d__1 = (doublereal) ((ton_1.gnos - xrnse) * .1f);
    qpg = (real)pow_dd(&c_b14, &d__1);
/* .....PREDICTION ERRORS */
/* .....SIGM IS MEDIAN, SYGU IS UPPER AND SYGL IS LOWER */
    d__1 = (doublereal) ((xnois - xrnse) * .1f);
    qpm = (real)pow_dd(&c_b14, &d__1);
/* Computing 2nd power */
    r__1 = qpa * sma;
/* Computing 2nd power */
    r__2 = qpg * smg;
/* Computing 2nd power */
    r__3 = qpm * smm;
    anois_1.sigm = (real)sqrt((real)(r__1 * r__1 + r__2 * r__2 + r__3 * r__3))
	    ;
/* cc      write(*,'(''sigm ='',4f10.4)') sigm,sma,smg,smm */
/* cc      write(*,'(''xrnse='',4f10.4)') */
/* cc     +           xrnse+204.,atnos+204.,gnos+204.,xnois+204. */
/* cc      write(*,'(''QP?  ='',10x,3f10.4)') qpa,qpg,qpm */

/*     0.23026=1.0/4.34294 */

    pv = qpa * (real)exp((real)((dua - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sua;
/* Computing 2nd power */
    r__2 = (pv - qpa) * sma;
    anois_1.sygu = r__1 * r__1 + r__2 * r__2;
    pv = qpg * (real)exp((real)((dug - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sug;
/* Computing 2nd power */
    r__2 = (pv - qpg) * smg;
    anois_1.sygu = anois_1.sygu + r__1 * r__1 + r__2 * r__2;
    pv = qpm * (real)exp((real)((dum - anois_1.du) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sum;
/* Computing 2nd power */
    r__2 = (pv - qpm) * smm;
    anois_1.sygu = (real)sqrt((real)(anois_1.sygu + r__1 * r__1 + r__2 * r__2)
	    );
    pv = qpa * (real)exp((real)((dla - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * sla;
/* Computing 2nd power */
    r__2 = (pv - qpa) * sma;
    anois_1.sygl = r__1 * r__1 + r__2 * r__2;
    pv = qpg * (real)exp((real)((dlg - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * slg;
/* Computing 2nd power */
    r__2 = (pv - qpg) * smg;
    anois_1.sygl = anois_1.sygl + r__1 * r__1 + r__2 * r__2;
/* CCC  SYGL=SYGL+(PV*SLG)**2+((PV-QPG)*SMA)**2    !  as in this commented line */
/*  original code used SMA */
    pv = qpm * (real)exp((real)((dlm - anois_1.dl) * .23026f));
/* Computing 2nd power */
    r__1 = pv * slm;
/* Computing 2nd power */
    r__2 = (pv - qpm) * smm;
    anois_1.sygl = (real)sqrt((real)(anois_1.sygl + r__1 * r__1 + r__2 * r__2)
	    );

/*     RCVR SITE NOISE = TOTAL NOISE + ANTENNA EFFICENCY (ADDED TO */
/*                       SIGNAL WITH GAIN) */

/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------          210 RCNSE = XRNSE + reff */
L210:
    anois_1.rcnse = xrnse;
    ton_1.xnoise = xnois;
/* cc      write(luo,'(''xnois='',5f10.4)') rcnse,rcnse+204.,atnos+204., */
/* cc     +          gnos+204.,xnois+204. */
/* QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ */
    return 0;
} /* genois_old__ */

