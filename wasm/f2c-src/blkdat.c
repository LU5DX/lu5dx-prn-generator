/* ./voacapw/blkdat.f -- translated by f2c (version 20200916).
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

struct ccoeff_1_ {
    char coeff[4];
};

#define ccoeff_1 (*(struct ccoeff_1_ *) &ccoeff_)

struct {
    real gamma[6];
} a11_;

#define a11_1 a11_

struct alpha_1_ {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
};

#define alpha_1 (*(struct alpha_1_ *) &alpha_)

struct anois_1_ {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
};

#define anois_1 (*(struct anois_1_ *) &anois_)

struct con_1_ {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
};

#define con_1 (*(struct con_1_ *) &con_)

struct contrl_1_ {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
};

#define contrl_1 (*(struct contrl_1_ *) &contrl_)

struct datr_1_ {
    real wt[20], xt[20];
    integer nt, npl;
    real xnpl, twdiv;
};

#define datr_1 (*(struct datr_1_ *) &datr_)

struct don_1_ {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
};

#define don_1 (*(struct don_1_ *) &don_)

struct {
    real anew[3], bnew[3], achi[2], bchi[2];
} fone_;

#define fone_1 fone_

struct outlab_1_ {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
};

#define outlab_1 (*(struct outlab_1_ *) &outlab_)

struct es_1_ {
    real fs[15]	/* was [3][5] */, hs[5];
};

#define es_1 (*(struct es_1_ *) &es_)

struct files_1_ {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
};

#define files_1 (*(struct files_1_ *) &files_)

struct frq_1_ {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
};

#define frq_1 (*(struct frq_1_ *) &frq_)

struct geog_1_ {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
};

#define geog_1 (*(struct geog_1_ *) &geog_)

struct inform_1_ {
    integer info, ihshr, ihlng;
};

#define inform_1 (*(struct inform_1_ *) &inform_)

struct ion_1_ {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
};

#define ion_1 (*(struct ion_1_ *) &ion_)

struct {
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

struct lpath_1_ {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
};

#define lpath_1 (*(struct lpath_1_ *) &lpath_)

struct metset_1_ {
    integer itrun, itout, jtrun[40], jtout[40];
};

#define metset_1 (*(struct metset_1_ *) &metset_)

struct mfac_1_ {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
};

#define mfac_1 (*(struct mfac_1_ *) &mfac_)

struct {
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

struct {
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

struct namex_1_ {
    char names[1000], input[85];
};

#define namex_1 (*(struct namex_1_ *) &namex_)

struct outfmt_1_ {
    char kline[156];
};

#define outfmt_1 (*(struct outfmt_1_ *) &outfmt_)

struct outgh_1_ {
    real ploti[24], plotj[24], plotk[24], xout[13];
    integer nplots;
};

#define outgh_1 (*(struct outgh_1_ *) &outgh_)

struct outprt_1_ {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
};

#define outprt_1 (*(struct outprt_1_ *) &outprt_)

struct psca_1_ {
    real psc[4], pscb[4];
    integer ipsc;
};

#define psca_1 (*(struct psca_1_ *) &psca_)

struct rays_1_ {
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
};

#define rays_1 (*(struct rays_1_ *) &rays_)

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

struct ron_1_ {
    real clat[5], clong[5], glat[5], rd[5], fi[15]	/* was [3][5] */, yi[
	    15]	/* was [3][5] */, hi[15]	/* was [3][5] */, hprim[150]	
	    /* was [30][5] */, htrue[150]	/* was [30][5] */, fvert[150]	
	    /* was [30][5] */;
    integer km, kfx;
    real afac[150]	/* was [30][5] */, htr[150]	/* was [50][3] */, 
	    fnsq[150]	/* was [50][3] */;
};

#define ron_1 (*(struct ron_1_ *) &ron_)

struct {
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

struct ssp_1_ {
    real sun[24]	/* was [2][12] */;
    integer month;
};

#define ssp_1 (*(struct ssp_1_ *) &ssp_)

struct time_1_ {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
};

#define time_1 (*(struct time_1_ *) &time_)

struct ton_1_ {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
};

#define ton_1 (*(struct ton_1_ *) &ton_)

struct {
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

struct allmode_1_ {
    real abps[20], crel[20], fldst[20], hn[20], hp[20], prob[20], rely[20], 
	    rgain[20], sigpow[20], sn[20], spro[20], tgain[20], timed[20], 
	    tloss[20], b[20], fslos[20], grlos[20], adv[20], obf[20];
    integer nmode[20];
    real tllow[20], tlhgh[20], eff[20];
    integer nrel, nmmod;
};

#define allmode_1 (*(struct allmode_1_ *) &allmode_)

/* Initialized data */

struct {
    char e_1[4];
    } ccoeff_ = { "CCIR" };

struct {
    real e_1[15];
    integer fill_2[5];
    } es_ = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
	     0.f, 0.f };

struct {
    integer e_1[11];
    } files_ = { 15, 16, 2, 11, 12, 15, 16, 20, 25, 26, 35 };

struct {
    integer fill_1[26];
    real e_2;
    integer fill_3[19];
    } frq_ = { {0}, -1.f };

struct {
    real e_1[5];
    integer fill_2[5];
    real e_3[5];
    integer fill_4[15];
    real e_5[10];
    } geog_ = { 1.358f, 0.f, 0.f, 0.f, 0.f, {0}, .959931f, 0.f, 0.f, 0.f, 0.f,
	     {0}, .001f, .001f, .001f, .001f, .001f, 4.f, 4.f, 4.f, 4.f, 4.f }
	    ;

struct {
    integer e_1;
    integer fill_2[2];
    } inform_ = { 0 };

struct {
    integer e_1[3];
    integer fill_2[1];
    integer e_3[3];
    } ion_ = { 24, 12, 12, {0}, -1, -4, 0 };

struct {
    real e_1;
    integer fill_2[90];
    real e_3[3];
    integer e_4[2];
    } lpath_ = { 1e4f, {0}, 3.f, 3.f, .1f, 1, 1 };

struct {
    integer e_1[82];
    } metset_ = { 0, 0, 1, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 5, 6, 6, 6, 7, 7, 7, 
	    7, 7, 7, 7, 7, 7, 7, 8, 8, 8, 8, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
	    1, 2, 3, 4, 4, 4, 10, 4, 4, 4, 4, 5, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7,
	     7, 8, 9, 3, 4, 4, 4, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

struct {
    integer fill_1[20];
    integer e_2;
    integer fill_3[3];
    } mfac_ = { {0}, -1 };

struct {
    char e_1[76];
    char fill_2[72];
    char e_3[4];
    char fill_4[2];
    char e_5[5];
    } alpha_ = { "JanFebMarAprMayJunJulAugSepOctNovDecBOULDER, COLORADO   ST"
	    ". LOUIS, MISSOURI ", {0}, "NWNW", {0}, "     " };

struct {
    char e_1[1000];
    char fill_2[85];
    } namex_ = { "METHOD    MONTH     MONTHLOOP SUNSPOT   CIRCUIT   SYSTEM  "
	    "  TIME      ANTENNA   FREQUENCY LABEL     INTEGRATE EXECUTE   SA"
	    "MPLE    EFVAR     ESVAR     EDP       AUXIN     AUXOUT    ANTOUT"
	    "    OUTGRAPH  COMMENT   FREEFORM  PROCEDURE END       NEXT      "
	    "QUIT      FPROB     TOPLINES  BOTLINES  INFORM    AREA      LINE"
	    "MAX   COEFFS    ZONES                                           "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                                                "
	    "                                              " };

struct {
    char e_1[156];
    } outfmt_ = { "MODE  TANGLEDELAY V HITEMUFdayLOSS  DBU   S DBW N DBW SNR"
	    "   RPWRG REL   MPROB S PRB SIG LWSIG UPSNR LWSNR UPTGAIN RGAIN S"
	    "NRxx DBM   RANGLEN dl  N du        " };

struct {
    integer fill_1[85];
    integer e_2;
    } outgh_ = { {0}, 0 };

struct {
    integer fill_1[70];
    integer e_2[7];
    } outprt_ = { {0}, 20, 0, 55, 55, 0, 0, 55 };

struct {
    real e_1[8];
    integer e_2;
    } psca_ = { 1.f, 1.f, 1.f, .7f, 1.f, 1.f, 1.f, .7f, 0 };

struct {
    real e_1[40];
    integer fill_2[6000];
    integer e_3;
    } rays_ = { 0.f, .5f, 1.f, 2.f, 3.f, 4.f, 5.f, 6.f, 8.f, 10.f, 12.f, 14.f,
	     16.f, 18.f, 20.f, 22.f, 24.f, 26.f, 28.f, 30.f, 32.f, 34.f, 36.f,
	     38.f, 40.f, 42.f, 44.f, 46.f, 48.f, 50.f, 52.f, 54.f, 56.f, 60.f,
	     65.f, 70.f, 75.f, 80.f, 85.f, 89.99f, {0}, 0 };

struct {
    real e_1[65];
    integer fill_2[450];
    integer e_3[2];
    integer fill_4[450];
    } ron_ = { .691011f, 0.f, 0.f, 0.f, 0.f, -1.70495f, 0.f, 0.f, 0.f, 0.f, 
	    .862245f, 0.f, 0.f, 0.f, 0.f, .102127f, 0.f, 0.f, 0.f, 0.f, 0.f, 
	    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, .2f, .2f, .2f, .2f, 
	    .2f, 20.f, 20.f, 20.f, 20.f, 20.f, 0.f, 0.f, 0.f, 0.f, 0.f, 100.f,
	     100.f, 100.f, 100.f, 100.f, 110.f, 110.f, 110.f, 110.f, 110.f, 
	    0.f, 0.f, 0.f, 0.f, 0.f, 300.f, 300.f, 300.f, 300.f, 300.f, {0}, 
	    1, 1 };

struct {
    real e_1[10];
    integer e_2[2];
    } anois_ = { -204.f, -204.f, 1.f, 1.f, -204.f, 9.f, 4.f, 1.5f, 1.f, 1.f, 
	    1, 1 };

struct {
    real e_1[24];
    integer e_2;
    } ssp_ = { -23.05f, -17.31f, -17.3f, -7.89f, -7.88f, 4.21f, 4.26f, 14.83f,
	     14.84f, 21.93f, 21.93f, 23.45f, 23.15f, 18.23f, 18.2f, 8.68f, 
	    8.55f, -2.86f, -2.9f, -14.16f, -14.2f, -21.68f, -21.66f, -23.45f, 
	    0 };

struct {
    integer e_1;
    integer fill_2[50];
    integer e_3[2];
    } time_ = { 1, {0}, -1, 1 };

struct {
    real e_1[12];
    integer e_2;
    } ton_ = { 1.f, 1.f, 1.f, 1.f, .01f, 1.f, 1.f, .01f, 1.f, 1.f, 1.f, 
	    -204.f, 1 };

struct {
    integer fill_1[460];
    integer e_2[2];
    } allmode_ = { {0}, 1, 1 };

struct {
    real e_1[9];
    } con_ = { .01745329251f, 1.28f, .57721566f, 3.1415926f, 6.283185307f, 
	    1.570796326f, 57.295779513f, 6370.f, 299.79246f };

struct {
    integer e_1[3];
    integer fill_2[36];
    integer e_3[8];
    integer fill_4[1];
    integer e_5[14];
    } contrl_ = { 0, 0, 0, {0}, 0, 0, 1, 1, 0, 0, 0, 0, {0}, 0, -1, 0, 0, -1, 
	    100, 0, 0, 0, 34, 0, 30, 0, 75 };

struct {
    real e_1[40];
    integer fill_2[4];
    } datr_ = { .077505948f, .0770398182f, .0761103619f, .0747231691f, 
	    .0728865824f, .0706116474f, .0679120458f, .0648040135f, 
	    .0613062425f, .0574397691f, .053227847f, .0486958076f, 
	    .0438709082f, .038782168f, .0334601953f, .027937007f, 
	    .0222458492f, .0164210584f, .0104982845f, .0045212771f, 
	    .0387724175f, .1160840707f, .1926975807f, .268152185f, 
	    .3419940908f, .4137792043f, .4830758017f, .5494671251f, 
	    .6125538897f, .6719566846f, .7273182552f, .7783056514f, 
	    .8246122308f, .8659595032f, .902098807f, .9328128083f, 
	    .9579168192f, .97725995f, .9907262387f, .9982377097f };

struct {
    real e_1[5];
    integer fill_2[1];
    real e_3[18];
    integer fill_4[4];
    real e_5;
    integer fill_6[6];
    } don_ = { 39.592f, .05236f, 3.f, 1.60291f, 91.84f, {0}, .85f, 1.f, 
	    .204254f, 1301.1f, 10.f, 1.f, .6986553f, 40.03f, -1.837308f, 
	    105.3f, 1.f, 1.f, .6749188f, 38.67f, -1.57516f, 90.25f, 281.42f, 
	    1.f, {0}, 0.f };

struct {
    char e_1[69];
    char fill_2[15];
    } outlab_ = { "  ANG EMUFESMUF  FOTF1MUFF2MUF  HPF  LUF MODE  MUF      E"
	    "F1F2ES NENSW" };


/* -------------------------------- */
/* -------------------------------- */
/*  OUTPUT OF NUMERICAL MAPS (SEE SUBROUTINE VERCY) */
/*  NOISE VALUES, SUBRS ANOIS1 AND GENOIS. */
/* CONSTANTS,SET BELOW. */
/* WEIGHTS AND ABSCISSCAE FOR 40 POINT GUASSIAN SET BELOW. */
/* GENERAL GEOGRAPHIC VARIABLES, SEE SUBR GEOM AND HFMUFES. */
/* SPORADIC E LAYER, SEE SUBR. ESIND. */
/*  INPUT AND OUTPUT FILE NUMBERS */
/* FREQUENCY COMPLEMENT,SEE SUBR. HFMUFES. */
/* GEOGRAPHIC VARIABLES AT SAMPLE AREAS,SEE GEOM,TIMVAR,MAGVAR AND   LUFFY. */
/*  LONG PATH PARAMETERS,SEE SUBR LNGPAT. */
/*  PROGRAM VERSION NUMBER, PROGRAM CONTROL VARIABLES */
/*  F2 LAYER PARAMETERS (SEE SUBROUTINE F2VAR) */
/*  CIRCUIT MUFS */
/*  INPUT/OUTPUT CONTROL PARAMETERS */
/*  PARAMETERS FOR LINE PRINTER PLOTS */
/*  LAT AND LONG DIRECTION INDICATORS, LINE NUMBER AND MAXIMUM LINES */
/*  PREDICTED CRITICAL FREQUENCY MULTIPLIERS */
/* OBLIQUE FREQUENCIES,SEE BELOW AND SUBR. GENION */
/* GEOGRAPHIC AND IONSPHERIC DATA AT SAMPLE AREAS,SEE GEOM AND GENION. */
/* LATITUDES OF SUBSOLAR POINTS AND MONTH,SEE BELOW AND SUBR. HFMUFES */
/* TIME VARIABLES, SEE HFMUFES. */
/* AURORAL LOSS, POWER AND NOISE DATA, SEE SYSSY, HFMUFES AND RELBIL. */
/*  LONG TERM NOISE DATA */
/*  LOSSES ETC. FOR MODES.  SEE SUBR. REGMOD. SEE ALSO COMMON/ZON/. */
/* ALL MODES OUTPUT ARRAYS */
/* PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* PC      COMMON/SPALMOUT/RNZ(11,24,4,2),DUZ(11,24,4,2),DLZ(11,24,4,2), */
/* PC     -ZTL(20,11,24,4,2),BBZ(20,11,24,4,2), ZLO(20,11,24,4,2), */
/* PC     -ZHG(20,11,24,4,2) */
/* PC      COMMON/LPALMOT2/zACAV(24,4,2),zASM(24,4,2),zDSL(24,4,2), */
/* PC     +zDSU(24,4,2),zYMUF(4,24,4,2),zYFOT(4,24,4,2),zYHPF(4,24,4,2), */
/* PC     +zFVMUF(4,24,4,2),zSIGL(4,24,4,2),zSIGU(4,24,4,2) */
/* PC      common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* PC     +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* PC      integer*2 imddl,igdfx,itlos,ihpfx,lNANG */

/* SET PREDEFINED CONSTANTS. */

/*     CONSTANTS */
/* 125PC      DATA ISP,ISZ,IFQN,IUR /2,4,2*0/, INFO/0/ */
/*  default coefficients */
/* %lc:gsp, change 1b     12 Jan 1995,                          blockdata blkdat */
/* %lc      fdays basis changed to hop muf, not path. Name changed accordingly. */
/* %lc      DATA KLINE/'MODE  ','ANGLE ','DELAY ','V HITE','F DAYS', */
/* %lc. end change 1b */
/*  default=remote */

/*     PRESET TO BOULDER, COLO. TO ST. LOUIS, MO. SO THAT A CIRCUIT CARD */
/*     IS NOT NECESSARY. */
/* .....ELIMINATE D-REGION ABSORPTION ON ES ONLY */
/* .....PRESET FOR EFFECTIVE ELIMINATION OF LAYERS USING "KRUN" OPTION */

/* --------------------------------- */

/*     PROGRAM VERSION NUMBER */


/* C--------------------------------- */
/* cc      DATA VERSN /95.0512/         !  Changes external to propagation */
/* cc      DATA VERSN /95.0501/         !  Changes external to propagation */
/* cc      DATA VERSN /95.0428/         !  Fix METHOD 30 (SMOOTHING) for area calc */
/* cc      DATA VERSN /95.0411/         !  Changes external to propagation */
/* cc      DATA VERSN /95.0327/         !  Changes external to propagation */
/* cc      DATA VERSN /95.0314/         !  Changes external to propagation */
/* cc      DATA VERSN /95.0222/         !  Additional LUCAS change that was missed */
/* cc      DATA VERSN /95.0215/         !  changes to make DOS & UNIX same code */
/*                                      & allow maximum of frequency complement */
/* cc      DATA VERSN /95.0120/         !  LUCAS changes incorporated */
/* cc      DATA VERSN /95.0109/         !  Changed REDMAP for standard coeff files */
/* cc      DATA VERSN /95.0105/         !  Changed Man-Made Noise defaults */
/* cc      DATA VERSN /94.1114/         !  Changed SNR90 to SNRxx */
/* cc      DATA VERSN /94.1103/         !  fixed coeff error (115.2 > 11.52) */
/* cc      DATA VERSN /94.0902/         !  method 30 (smoothing) activated */
/* cc      DATA VERSN /94.0526/ */
/* --------------------------------- */

/*   VOACAP VERSION 92.0515 of   15 May 1992  is the initial interactive */
/*   version of VOACAP (EUIP) to be tested by VOA. */

/* --------------------------------- */

/*      ADD COMMENTS ON OTHER VERSIONS */

/* --------------------------------- */

/*   VOACAP VERSION 91.0821 of   21 Aug 1991   contains two significant */
/*   modifications since Vers. 91.0510. */

/*          1)  This is the first version to contain an interactive entry */
/*     of data in lieu of the older card image file format. */
/*          2)  The calling sequency to find OVER-THE-MUF modes was changed */
/*     to assure at least an over-the-muf mode for each layer.  The old call */
/*     sequence was (starting in the hop loop in LUFFY) LUFFY called REGMOD */
/*     which in turn called FDIST then INMUF before RETURNing to LUFFY with */
/*     up to 6 modes for each hop. In LUFFY after exiting the hop loop, if */
/*     no modes were found for the three hop numbers, then INMOD was called */
/*     which found one over-the-muf mode AND no more. In the new sequence */
/* xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx continue here */

/* --------------------------------- */

/*   VOACAP VERSION 91.0701 of    1 JUL 1991   contains three significant */
/*   modifications, a cosmetic change, a clerical change, AND one puristic. */

/*          1)  It is the iniTIAL version to provide an option to smooth */
/*     prediction results between the Short path model AND the Long path */
/*     model for distances between 7000 AND 10000 kilometers.  This is */
/*     implemented per VOA Memo of 15 January 1991 by selecting method */
/*     121 in columns 23 thru 25 on the method card.  All parameters needed */
/*     in IONANT for this smoothing are automatically output in the binary */
/*     file when the all modes option is selected by placing 125 in columns */
/*     23 thru 25. */
/*          2)  The VHF test output lines have been completely eliminated. */
/*          3)  Subroutines LNGOUT AND OUTLNG were incomplete AND were */
/*     never called so they were deleted. */
/*          4)  This version is the first to have its version number updated */
/*     with each modification AND to contain a comment section, namely this, */
/*     which briefly describes the current changes. */
/*          5)  All output pages generated using this version will automati- */
/*     cally bear this new version number for reference. The two most signif- */
/*     icant digits of the version number are the year of the modification, */
/*     the next two significant digits are the month AND the two least sig- */
/*     nificant are the day. */
/*          6)  An option to force an all modes method (METHOD=25) for paths */
/*     greater than 10,000 kilometers has been added. However when this is */
/*     selected the short path model is used AND NOT the long path model. */

/* --------------------------------- */


