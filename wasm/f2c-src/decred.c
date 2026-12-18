/* ./voacapw/decred.f -- translated by f2c (version 20200916).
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
    char rundir[128], rootdir[128], areadir[128], areainv[128];
} crun_directory__;

#define crun_directory__1 crun_directory__

struct {
    integer ntp, idx_tp__[911];
} cciraf_tp__;

#define cciraf_tp__1 cciraf_tp__

struct {
    char coeff[4];
} ccoeff_;

#define ccoeff_1 ccoeff_

struct {
    integer idaily[12];
} cdaily_;

#define cdaily_1 cdaily_

struct {
    integer iarea;
} carea_;

#define carea_1 carea_

struct {
    integer i_s_to_i__;
} c_s_to_i__;

#define c_s_to_i__1 c_s_to_i__

struct {
    char model[8];
} cmodel_;

#define cmodel_1 cmodel_

struct {
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[54600]	/* was [30][91][20] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    real pwrkw[20], pwrdba[20];
} pantenna_;

#define pantenna_1 pantenna_

struct {
    integer nhours, ihours[24];
} chours_;

#define chours_1 chours_

struct {
    integer iproj;
    real plat, plon, xmin, xmax, yymin, ymax;
    integer nx, ny;
} rgrid_;

#define rgrid_1 rgrid_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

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
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

struct {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

struct {
    char names[1000], input[85];
} namex_;

#define namex_1 namex_

struct {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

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
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real psc[4], pscb[4];
    integer ipsc;
} psca_;

#define psca_1 psca_

/* Table of constant values */

static integer c__1 = 1;
static integer c__3 = 3;
static integer c__12 = 12;
static integer c__4 = 4;
static integer c__14 = 14;

/* # decred.f */
/* Subroutine */ int decred_(void)
{
    /* Initialized data */

    static char iname1[8] = "BOULDER,";
    static char iname2[8] = " COLO.  ";
    static char jname1[8] = "ST. LOUI";
    static char jname2[8] = "S, MO.  ";
    static integer iwcrd[100] = { 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	    1,1,1,1,1,1,1,1,1,1,1,1 };
    static char ioff[3] = "OFF";
    static char iblank[1] = " ";

    /* Format strings */
    static char fmt_1500[] = "(10x,14i5)";
    static char fmt_1508[] = "(10x,13f5.2)";
    static char fmt_1506[] = "(10x,f5.2,a1,3(f9.2,a1),4x,i5)";
    static char fmt_1507[] = "(10x,f5.2,f5.0,f5.2,f5.0,3f5.2)";
    static char fmt_1510[] = "(10x,4i5,f10.3,1x,a21,1x,f5.1,f10.4)";
    static char fmt_331[] = "(a10,a70)";
    static char fmt_332[] = "(2f5.0,2f7.2,2f10.5)";
    static char fmt_336[] = "(2x,f6.2,(t10,10f7.3))";
    static char fmt_341[] = "(11x,11f6.3)";
    static char fmt_1504[] = "(10x,4a10)";
    static char fmt_1514[] = "(10x,i5,3(f5.2,a1,4x),f5.0,6f5.2)";
    static char fmt_1516[] = "(10x,i5,3(f5.2,2f5.1))";
    static char fmt_1518[] = "(10x,i5,3f5.2,f5.1)";
    static char fmt_1530[] = "(10x,i5,a10)";
    static char fmt_1528[] = "(16f5.2)";
    static char fmt_801[] = "(10x,6f10.0,3i5)";
    static char fmt_1520[] = "(///,\002 NAME IDENTIFIER ERRORS DETECTED ON I"
	    "NPUT FILE\002)";

    /* System generated locals */
    address a__1[3];
    integer i__1, i__2, i__3[3];
    real r__1;
    char ch__1[139];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    integer s_rsfi(icilist *), do_fio(integer *, char *, ftnlen), e_rsfi(void)
	    , s_cmp(char *, char *, ftnlen, ftnlen), i_nint(real *), s_wsfe(
	    cilist *), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen), s_paus(char *
	    , ftnlen), s_stop(char *, ftnlen);
    double r_lg10(real *);
    integer s_wsfi(icilist *), e_wsfi(void);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsfe(cilist *), e_rsfe(void), 
	    f_clos(cllist *);

    /* Local variables */
    static char gainfile[10];
    static integer i__, j, ic, ida;
    static real pwx;
    static integer ihr, jhr, iat, ifk;
    extern /* Subroutine */ int parse_zones__(char *, char *, integer *, 
	    ftnlen, ftnlen), zones_to_tp__(char *, integer *, integer *, 
	    integer *, ftnlen);
    static integer iend;
    static real rsnx, pmpx, dmpx, slat;
    static char zones[4*100], itemp[10], islat[1];
    static integer npago;
    static real xlufp;
    static integer iantr, ifreq;
    static real slong, sglat;
    static integer jsamp, jcard;
    static char cirafz[30], isglat[1];
    static real xmonth[12];
    static char islong[1];
    extern integer monitr_(integer *, integer *);
    static integer monthx, istart, nzones;
    extern /* Subroutine */ int rdciraf_(void);
    extern integer lenchar_(char *, ftnlen);
    static integer minfreq, maxfreq;

    /* Fortran I/O blocks */
    static icilist io___8 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___10 = { 0, namex_1.input, 0, "(10x,a5,13f5.2)", 85, 1 }
	    ;
    static cilist io___15 = { 0, 6, 0, "(' *********************************"
	    "**********************')", 0 };
    static cilist io___16 = { 0, 6, 0, "(' * Warning: Daily predictions spec"
	    "ified in input file. *')", 0 };
    static cilist io___17 = { 0, 6, 0, "(' * forcing use of URSI coefficient"
	    "s.                   *')", 0 };
    static cilist io___18 = { 0, 6, 0, "(' *********************************"
	    "**********************')", 0 };
    static icilist io___19 = { 0, namex_1.input, 0, fmt_1508, 85, 1 };
    static icilist io___20 = { 0, namex_1.input, 0, fmt_1506, 85, 1 };
    static icilist io___21 = { 0, namex_1.input, 0, fmt_1507, 85, 1 };
    static icilist io___27 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___32 = { 0, namex_1.input, 0, fmt_1510, 85, 1 };
    static icilist io___38 = { 0, gainfile, 0, "(4hgain,i2.2,4h.dat)", 10, 1 }
	    ;
    static cilist io___39 = { 0, 0, 0, fmt_331, 0 };
    static cilist io___40 = { 0, 0, 0, fmt_332, 0 };
    static cilist io___42 = { 0, 0, 0, fmt_336, 0 };
    static icilist io___44 = { 0, namex_1.input, 0, fmt_341, 85, 1 };
    static icilist io___46 = { 0, namex_1.input, 0, fmt_1508, 85, 1 };
    static icilist io___47 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___48 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___50 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___51 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___53 = { 0, namex_1.input, 0, fmt_1514, 85, 1 };
    static icilist io___60 = { 0, namex_1.input, 0, fmt_1516, 85, 1 };
    static icilist io___61 = { 0, namex_1.input, 0, fmt_1518, 85, 1 };
    static icilist io___62 = { 0, namex_1.input, 0, fmt_1530, 85, 1 };
    static cilist io___64 = { 0, 0, 0, fmt_1528, 0 };
    static cilist io___65 = { 0, 0, 0, fmt_1528, 0 };
    static icilist io___66 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___67 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___68 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___69 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___70 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static cilist io___71 = { 0, 0, 0, "(11h COMMENT   ,a)", 0 };
    static icilist io___72 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___74 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___75 = { 0, namex_1.input, 0, fmt_1508, 85, 1 };
    static icilist io___76 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___77 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___78 = { 0, namex_1.input, 0, fmt_1504, 85, 1 };
    static icilist io___79 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___80 = { 0, namex_1.input, 0, fmt_1500, 85, 1 };
    static icilist io___81 = { 0, namex_1.input, 0, fmt_801, 85, 1 };
    static icilist io___82 = { 0, namex_1.input, 0, "(10x,i5)", 85, 1 };
    static cilist io___86 = { 0, 0, 0, fmt_1520, 0 };


/* --------------------------------- */

/*     THIS ROUTINE CALLS FUNCTION MONITR TO READ THE CONTROL CARDS. */
/*     THE CARD IMAGES ARE THEN DECODED , PROCESSED AND THE DATA STORED */

/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* *********************************************************************** */

/*     SUBROUTINE REDMAP MAY READ THE IONOSPHERIC LONG TERM DATA BASE */
/*     FILE (LU2) DEPENDENT ON TASK OPTION AND USER DEFINED INPUT */
/*     THE PROGRAM WILL TERMINATE IF AN ERROR OCCURS (SET ITRUN = 0) */

/*     ON THE FIRST CALL TO THIS SUBROUTINE CONTROL PASSES TO STATEMENT */
/*     LABEL  90 TO READ THE FIRST CONTROL CARD FROM LUI WHICH INITIALLY */
/*     IS SET TO LU5.  CONTROL THEN PASSES TO STATEMENT LABEL 105 TO */
/*     BRANCH AND PROCESS THE CONTROL CARD. */

/* *********************************************************************** */
/* jw      nch_run=lcount(rundir,50) */
/* .....EXECUTE PROGRAM IF TWO CONSECUTIVE CARDS WITH SAME NAME */
    if (contrl_1.ired <= 0) {
	goto L105;
    }
L90:
/* .....IF ISPROC = 0, CARDS ARE INPUT FROM THE USER DEFINED FILE (LUI) */
/* .....IF ISPROC = 1, CARDS ARE INPUT FROM THE PROCEDURE FILE (LU35) */
    if (contrl_1.isproc > 0) {
	contrl_1.icard = monitr_(&files_1.lu35, &contrl_1.maxnam);
/*  read from procedure file */
    } else {
	contrl_1.icard = monitr_(&files_1.lui, &contrl_1.maxnam);
/*  read from LUI */
    }
/* cc      write(*,'(''  after monitr='',i3,''  maxnum,numnam='',2i5)') */
/* cc     +                icard,maxnum,numnam */
    if (files_1.lui != files_1.lu15) {
	++contrl_1.kcard;
    }
/* .....ICARD IS AN INDEX OF THE CARD NAME */
L105:
    if (contrl_1.icard > contrl_1.maxnam) {
	goto L910;
    }
    if (contrl_1.icard > contrl_1.numnam) {
	goto L880;
    }
/* .....ICARD = 1   2   3   4   5   6   7   8   9  10  11  12  13  14  15 */
/*            16  17  18  19  20  21  22  23  24  25  26  27  28  29  30 */
/*            31  32  33  34  35  36  37  38  39  40  41  42  43  44  45 */

/*           MET MON MON SUN CIR SYS TIM CCI FRE LAB INT EXE SAM EFV ESV */
/*           EDP AUX AUX ANT OUT COM FRE PRO END NEX QUI FPR TOP BOT INF */
/*           ARE LIN COE ZON */

/* cc      write(*,'('' before GO TO (..) icard='',i5)') icard */
    switch (contrl_1.icard) {
	case 1:  goto L110;
	case 2:  goto L145;
	case 3:  goto L165;
	case 4:  goto L205;
	case 5:  goto L230;
	case 6:  goto L270;
	case 7:  goto L285;
	case 8:  goto L330;
	case 9:  goto L340;
	case 10:  goto L380;
	case 11:  goto L390;
	case 12:  goto L410;
	case 13:  goto L425;
	case 14:  goto L465;
	case 15:  goto L480;
	case 16:  goto L490;
	case 17:  goto L505;
	case 18:  goto L515;
	case 19:  goto L525;
	case 20:  goto L535;
	case 21:  goto L545;
	case 22:  goto L550;
	case 23:  goto L560;
	case 24:  goto L625;
	case 25:  goto L635;
	case 26:  goto L670;
	case 27:  goto L700;
	case 28:  goto L750;
	case 29:  goto L770;
	case 30:  goto L780;
	case 31:  goto L800;
	case 32:  goto L805;
	case 33:  goto L806;
	case 34:  goto L810;
	case 35:  goto L820;
    }
/* *********************************************************************** */
/*     METHOD CARD                                             ICARD = 1 */
/* *********************************************************************** */
/* .....THE METHOD CARD IS USED FOR PROGRAM CONTROL */
L110:
    if (iwcrd[0] <= 0) {
	goto L900;
    }
    s_rsfi(&io___8);
    do_fio(&c__1, (char *)&ion_1.method, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&npago, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&contrl_1.mspec, (ftnlen)sizeof(integer));
    e_rsfi();
/*          PCVOACAP cannot use MSPEC=125 */
    if (ion_1.method > 200) {
	c_s_to_i__1.i_s_to_i__ = 1;
/*  S/I calculations */
	ion_1.method += -200;
    } else if (ion_1.method > 100) {
	carea_1.iarea = 1;
/*  area coverage */
	ion_1.method += -100;
    }
    if (contrl_1.mspec == 125 && s_cmp(cmodel_1.model, "PCVOACAP", (ftnlen)8, 
	    (ftnlen)8) == 0) {
	contrl_1.mspec = 0;
    }
    if (ion_1.method == 30) {
/*  Short/Long Path smoothing */
	contrl_1.mspec = 121;
	ion_1.method = 20;
    }
/* .....TERMINATE EXECUTION IF METHOD .LE. 0 OR .GT. MAXIMUM METHOD */
/* .....HOWEVER, A "QUIT" CARD IS REQUIRED AS THE LAST CONTROL CARD */
    if (ion_1.method <= contrl_1.maxmet) {
	goto L125;
    }
    metset_1.itrun = 0;
    metset_1.itout = 0;
    goto L920;
/* .....SET RUN AND OUTPUT INDICATORS DEPENDING ON METHOD */
L125:
    metset_1.itrun = metset_1.jtrun[ion_1.method - 1];
    metset_1.itout = metset_1.jtout[ion_1.method - 1];
/* .....SET STARTING PAGE NUMBER FOR OUTPUT FILE */
    if (npago > 0) {
	outprt_1.lpages = npago - 1;
    }
    iwcrd[0] = -1;
    goto L90;
/* *********************************************************************** */
/*     MONTH CARD                                              ICARD = 2 */
/* *********************************************************************** */
L145:
    if (iwcrd[1] <= 0) {
	goto L900;
    }
/* cc      READ(INPUT,1502) NYEAR, (MONTHS(I),I=1,12) */
    s_rsfi(&io___10);
    do_fio(&c__1, alpha_1.nyear, (ftnlen)5);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&xmonth[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfi();
    for (i__ = 1; i__ <= 12; ++i__) {
	if (xmonth[i__ - 1] < .005f) {
/*  no  month */
	    contrl_1.months[i__ - 1] = 0;
	    cdaily_1.idaily[i__ - 1] = 0;
	} else if (xmonth[i__ - 1] < 1.f) {
/*  old month */
	    r__1 = xmonth[i__ - 1] * 100.f;
	    contrl_1.months[i__ - 1] = i_nint(&r__1);
	    cdaily_1.idaily[i__ - 1] = 0;
	} else {
/*  month.day */
	    monthx = xmonth[i__ - 1];
	    r__1 = (xmonth[i__ - 1] - (real) monthx) * 100.f;
	    ida = i_nint(&r__1);
	    cdaily_1.idaily[i__ - 1] = ida;
/*  if <>0, use daily foF2 coeff */
	    contrl_1.months[i__ - 1] = monthx;
	    if (ida > 0) {
		if (s_cmp(ccoeff_1.coeff, "CCIR", (ftnlen)4, (ftnlen)4) == 0) 
			{
		    s_wsfe(&io___15);
		    e_wsfe();
		    s_wsfe(&io___16);
		    e_wsfe();
		    s_wsfe(&io___17);
		    e_wsfe();
		    s_wsfe(&io___18);
		    e_wsfe();
		}
		s_copy(ccoeff_1.coeff, "URSI", (ftnlen)4, (ftnlen)4);
/*  daily MUST use URSI */
	    }
	}
/* L146: */
    }
    iwcrd[1] = -1;
    goto L90;
/* *********************************************************************** */
/*     MONTHLOOP CARD                                          ICARD = 3 */
/* *********************************************************************** */
L165:
    s_paus("MONTHLOOP card no longer valid in VOACAP", (ftnlen)40);
    s_stop("MONTHLOOP card no longer valid in VOACAP", (ftnlen)40);
/* *********************************************************************** */
/*     SUNSPOT CARD                                            ICARD = 4 */
/* *********************************************************************** */
L205:
    if (iwcrd[3] <= 0) {
	goto L900;
    }
    s_rsfi(&io___19);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&contrl_1.sunsp[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfi();
    iwcrd[3] = -1;
    goto L90;
/* *********************************************************************** */
/*     CIRCUIT CARD                                            ICARD = 5 */
/* *********************************************************************** */
L230:
    if (iwcrd[4] <= 0) {
	goto L900;
    }
    s_rsfi(&io___20);
    do_fio(&c__1, (char *)&don_1.tlatd, (ftnlen)sizeof(real));
    do_fio(&c__1, alpha_1.itlat, (ftnlen)1);
    do_fio(&c__1, (char *)&don_1.tlongd, (ftnlen)sizeof(real));
    do_fio(&c__1, alpha_1.itlong, (ftnlen)1);
    do_fio(&c__1, (char *)&don_1.rlatd, (ftnlen)sizeof(real));
    do_fio(&c__1, alpha_1.irlat, (ftnlen)1);
    do_fio(&c__1, (char *)&don_1.rlongd, (ftnlen)sizeof(real));
    do_fio(&c__1, alpha_1.irlong, (ftnlen)1);
    do_fio(&c__1, (char *)&ion_1.npsl, (ftnlen)sizeof(integer));
    e_rsfi();
    iwcrd[4] = -1;
    if (*(unsigned char *)alpha_1.itlat == *(unsigned char *)&iblank[0]) {
	goto L255;
    }
    if (*(unsigned char *)alpha_1.itlong == *(unsigned char *)&iblank[0]) {
	goto L255;
    }
    if (*(unsigned char *)alpha_1.irlat == *(unsigned char *)&iblank[0]) {
	goto L255;
    }
    if (*(unsigned char *)alpha_1.irlong != *(unsigned char *)&iblank[0]) {
	goto L260;
    }
/* .....CIRCUIT TRANSMITTER AND RECEIVER COORDINATES ARE BLANK */
/* .....SET COORDINATES TO THE FOLLOWING DEFAULT CIRCUIT */
/* .....BOULDER, COLORADO TO ST. LOUIS, MO. */
L255:
    don_1.tlatd = 40.03f;
    *(unsigned char *)alpha_1.itlat = *(unsigned char *)outlab_1.inorth;
    don_1.tlongd = 105.3f;
    *(unsigned char *)alpha_1.itlong = *(unsigned char *)outlab_1.iwest;
    don_1.rlatd = 38.67f;
    *(unsigned char *)alpha_1.irlat = *(unsigned char *)outlab_1.inorth;
    don_1.rlongd = 90.25f;
    *(unsigned char *)alpha_1.irlong = *(unsigned char *)outlab_1.iwest;
    s_copy(alpha_1.itran, iname1, (ftnlen)10, (ftnlen)8);
    s_copy(alpha_1.itran + 10, iname2, (ftnlen)10, (ftnlen)8);
    s_copy(alpha_1.ircvr, jname1, (ftnlen)10, (ftnlen)8);
    s_copy(alpha_1.ircvr + 10, jname2, (ftnlen)10, (ftnlen)8);
/* .....OUTPUT IN GEOM */
L260:
    if (*(unsigned char *)alpha_1.itlat == *(unsigned char *)outlab_1.isouth) 
	    {
	don_1.tlatd = -don_1.tlatd;
    }
    if (*(unsigned char *)alpha_1.itlong == *(unsigned char *)outlab_1.iwest) 
	    {
	don_1.tlongd = -don_1.tlongd;
    }
    if (*(unsigned char *)alpha_1.irlat == *(unsigned char *)outlab_1.isouth) 
	    {
	don_1.rlatd = -don_1.rlatd;
    }
    if (*(unsigned char *)alpha_1.irlong == *(unsigned char *)outlab_1.iwest) 
	    {
	don_1.rlongd = -don_1.rlongd;
    }
    goto L90;
/* *********************************************************************** */
/*     SYSTEM CARD                                             ICARD = 6 */
/* *********************************************************************** */
L270:
    if (iwcrd[5] <= 0) {
	goto L900;
    }
    s_rsfi(&io___21);
    do_fio(&c__1, (char *)&pwx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ton_1.xnoise, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&don_1.amind, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&xlufp, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rsnx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&pmpx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&dmpx, (ftnlen)sizeof(real));
    e_rsfi();
/* .....SET VARIABLES TO DEFAULT VALUES IF NOT SET ON SYSTEM CARD */
    iwcrd[5] = -1;
    if (ton_1.xnoise != 0.f) {
	ion_1.noise = ton_1.xnoise;
    }
    ion_1.lufp = xlufp;
    if (don_1.amind <= 0.f) {
	don_1.amind = 3.f;
    }
    don_1.amin = don_1.amind * con_1.d2r;
    if (ion_1.lufp <= 0) {
	ion_1.lufp = 90.f;
    }
/* cc      IF(RSNX.GT.0.) RSN = RSNX */
/* cc      IF(PMPX.NE.0.) PMP = PMPX */
/* cc      IF(DMPX.NE.0.) DMP = DMPX */
    don_1.rsn = rsnx;
    don_1.pmp = pmpx;
    don_1.dmp = dmpx;
    goto L90;
/* *********************************************************************** */
/*     TIME CARD                                               ICARD = 7 */
/* *********************************************************************** */
L285:
    if (iwcrd[6] <= 0) {
	goto L900;
    }
    s_rsfi(&io___27);
    do_fio(&c__1, (char *)&ion_1.ihro, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ion_1.ihre, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&ion_1.ihrs, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&time_1.itim, (ftnlen)sizeof(integer));
    e_rsfi();
    iwcrd[6] = -1;
/* .....SET HOUR INCREMENT TO THE DEFAULT VALUE OF ONE (IF .LE. 0) */
    if (ion_1.ihrs <= 0) {
	ion_1.ihrs = 1;
    }
/*          New TIME concept by Greg Hand 5/17/93 */
/*          Time may now run around midnight (e.g. 22 to 04) */
    istart = ion_1.ihro;
    if (istart == 0) {
	istart = 24;
    }
    iend = ion_1.ihre;
    if (ion_1.ihre < istart) {
	iend += 24;
    }
    chours_1.nhours = 0;
    i__1 = iend;
    i__2 = ion_1.ihrs;
    for (ihr = istart; i__2 < 0 ? ihr >= i__1 : ihr <= i__1; ihr += i__2) {
	jhr = ihr;
	if (jhr > 24) {
	    jhr += -24;
	}
	++chours_1.nhours;
/* L287: */
	chours_1.ihours[chours_1.nhours - 1] = jhr;
    }
    goto L90;
/* *********************************************************************** */
/*     ANTENNA CARD                                            ICARD = 8 */
/* *********************************************************************** */
L330:
    s_rsfi(&io___32);
    do_fio(&c__1, (char *)&iat, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&iantr, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&minfreq, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&maxfreq, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&cantenna_1.designfreq[iantr - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, cantenna_1.antfile + (iantr - 1) * 24, (ftnlen)24);
    do_fio(&c__1, (char *)&cantenna_1.beammain[iantr - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&pantenna_1.pwrkw[iantr - 1], (ftnlen)sizeof(real));
    e_rsfi();
    cantenna_1.iats[iantr - 1] = iat;
    if (iat == 1) {
/*  transmitter, save power */
	if (pantenna_1.pwrkw[iantr - 1] <= 0.f) {
	    pantenna_1.pwrkw[iantr - 1] = 1.f;
	}
	pantenna_1.pwrdba[iantr - 1] = (real)r_lg10(&pantenna_1.pwrkw[iantr - 
		1]) * 10.f + 30.f;
/*  convert to dB */
    }
    if (iantr > cantenna_1.numants) {
	cantenna_1.numants = iantr;
    }
    s_wsfi(&io___38);
    do_fio(&c__1, (char *)&iantr, (ftnlen)sizeof(integer));
    e_wsfi();
/* cc      write(*,'('' opening file='',a)') rundir(1:nch_run)// */
/* cc     +                                         '\'//gainfile */
    o__1.oerr = 0;
    o__1.ounit = files_1.lu26;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 11;
/* Writing concatenation */
    i__3[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__3[1] = 1, a__1[1] = "/";
    i__3[2] = 10, a__1[2] = gainfile;
    s_cat(ch__1, a__1, i__3, &c__3, (ftnlen)139);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = "formatted";
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = files_1.lu26;
    f_rew(&al__1);
    io___39.ciunit = files_1.lu26;
    s_rsfe(&io___39);
    do_fio(&c__1, cantenna_1.anttype + (iantr - 1) * 10, (ftnlen)10);
    do_fio(&c__1, cantenna_1.antname + (iantr - 1) * 70, (ftnlen)70);
    e_rsfe();
    io___40.ciunit = files_1.lu26;
    s_rsfe(&io___40);
    do_fio(&c__1, (char *)&cantenna_1.xfqs[iantr - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cantenna_1.xfqe[iantr - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cantenna_1.beammain[iantr - 1], (ftnlen)sizeof(
	    real));
    do_fio(&c__1, (char *)&cantenna_1.offazim[iantr - 1], (ftnlen)sizeof(real)
	    );
    do_fio(&c__1, (char *)&cantenna_1.cond[iantr - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cantenna_1.diel[iantr - 1], (ftnlen)sizeof(real));
    e_rsfe();
    if (cantenna_1.offazim[iantr - 1] == -999.f) {
/*          change made 8/31/95 for Windows version because gains are */
/*          stored in the correct arrays in antcalc */
/* cc         read(lu26,'(25x,f10.3)') aeff(1,iantr) */
/* cc         do 334 iazim=1,360 */
/* cc         read(lu26,333) (array91(ielev),ielev=1,91) */
/* cc333      format(9x,10f7.3) */
/* cc         do 334 ielev=1,91              !  store in INTEGER*2 to save space */
/* cc         gain=array91(ielev) */
/* cc         if(gain.gt. 300.) gain= 300. */
/* cc         if(gain.lt.-300.) gain=-300. */
/* cc334      iarray360(iazim,ielev,iantr)=gain*100. */
/*  area coverage */
    } else {
	for (ifreq = 1; ifreq <= 30; ++ifreq) {
/* L335: */
	    io___42.ciunit = files_1.lu26;
	    s_rsfe(&io___42);
	    do_fio(&c__1, (char *)&cantenna_1.aeff[ifreq + iantr * 30 - 31], (
		    ftnlen)sizeof(real));
	    for (j = 1; j <= 91; ++j) {
		do_fio(&c__1, (char *)&cantenna_1.array[ifreq + (j + iantr * 
			91) * 30 - 2761], (ftnlen)sizeof(real));
	    }
	    e_rsfe();
	}
    }
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu26;
    cl__1.csta = 0;
    f_clos(&cl__1);
    goto L90;
/* *********************************************************************** */
/*     FREQUENCY CARD                                          ICARD = 9 */
/* *********************************************************************** */
L340:
    if (iwcrd[8] <= 0) {
	goto L900;
    }
    if (*(unsigned char *)&namex_1.input[10] == '$') {
/*  get 3 sig digits in frequency */
	s_rsfi(&io___44);
	for (ifk = 1; ifk <= 11; ++ifk) {
	    do_fio(&c__1, (char *)&frq_1.frel[ifk - 1], (ftnlen)sizeof(real));
	}
	e_rsfi();
    } else {
	s_rsfi(&io___46);
	for (ifk = 1; ifk <= 11; ++ifk) {
	    do_fio(&c__1, (char *)&frq_1.frel[ifk - 1], (ftnlen)sizeof(real));
	}
	e_rsfi();
    }
    iwcrd[8] = -1;
/* .....SET REST OF FREQUENCY ARRAY */
    for (ifk = 12; ifk <= 29; ++ifk) {
/* L350: */
	frq_1.frel[ifk - 1] = 0.f;
    }
/* .....SET FREL(14) AS A FLAG */
    if (frq_1.frel[0] == 0.f) {
	if (frq_1.frel[1] <= 0.f) {
/* .....SET FLAG TO CALCULATE FREQUENCY COMPLEMENT IN FRQCOM EACH HOUR */
	    frq_1.frel[13] = -1.f;
	} else {
/* .....SET FLAG TO USE FOT AS FIRST FREQUENCY FOR EACH HOUR */
	    frq_1.frel[13] = -10.f;
	}
    } else {
/* .....SET FLAG TO USE INPUT DATA */
	frq_1.frel[13] = 1.f;
    }
    goto L90;
/* *********************************************************************** */
/*     LABEL CARD                                              ICARD = 10 */
/* *********************************************************************** */
L380:
    if (iwcrd[9] <= 0) {
	goto L900;
    } else {
	goto L385;
    }
L385:
    s_rsfi(&io___47);
    do_fio(&c__1, alpha_1.itran, (ftnlen)10);
    do_fio(&c__1, alpha_1.itran + 10, (ftnlen)10);
    do_fio(&c__1, alpha_1.ircvr, (ftnlen)10);
    do_fio(&c__1, alpha_1.ircvr + 10, (ftnlen)10);
    e_rsfi();
    iwcrd[9] = -1;
    goto L90;
/* *********************************************************************** */
/*     INTEGRATE CARD                                          ICARD = 11 */
/* *********************************************************************** */
/* .....THE "INTEGRATE" CARD INDICATES WHAT KIND OF INTEGRATION IS USED */
/* .....INTEG = -1 FOR ALWAYS GAUSSIAN, */
/* .....INTEG .GE. 0 FOR MODEL SEGMENT WHEN NO F1 LAYER */
L390:
    s_rsfi(&io___48);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    contrl_1.integ = 1;
    mfac_1.iedp = 1;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) == 0) {
	goto L90;
    }
    s_rsfi(&io___50);
    do_fio(&c__1, (char *)&contrl_1.integ, (ftnlen)sizeof(integer));
    e_rsfi();
    mfac_1.iedp = contrl_1.integ;
    goto L90;
/* *********************************************************************** */
/*     EXECUTE CARD                                            ICARD = 12 */
/* *********************************************************************** */
/* .....THE "EXECUTE" CARD CAUSES PROGRAM EXECUTION */
L410:
    s_rsfi(&io___51);
    do_fio(&c__1, (char *)&contrl_1.krun, (ftnlen)sizeof(integer));
    e_rsfi();
    contrl_1.ired = 1;
L415:
    i__2 = contrl_1.maxnam;
    for (ic = 1; ic <= i__2; ++ic) {
/* L420: */
	iwcrd[ic - 1] = 1;
    }
    goto L920;
/* *********************************************************************** */
/*     SAMPLE CARD                                             ICARD = 13 */
/* *********************************************************************** */
/* .....SAMPLE FOR GEOGRAPHICAL VARIABLES */
L425:
/* .....THE USER MAY RUN METHOD= 1 TO OBTAIN THESE VALUES FROM THE */
/* .....IONOSPHERIC LONG TERM DATA BASE FILE (LU2) . HE MAY THEN PUNCH THE */
/* .....VALUES ON DATA CARDS INSTEAD OF READING THE DATA BASE FILE. */
/* L430: */
    s_rsfi(&io___53);
    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&slat, (ftnlen)sizeof(real));
    do_fio(&c__1, islat, (ftnlen)1);
    do_fio(&c__1, (char *)&slong, (ftnlen)sizeof(real));
    do_fio(&c__1, islong, (ftnlen)1);
    do_fio(&c__1, (char *)&sglat, (ftnlen)sizeof(real));
    do_fio(&c__1, isglat, (ftnlen)1);
    do_fio(&c__1, (char *)&ron_1.rd[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.gyz[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.clck[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.gmdip[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.artic[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.sigpat[i__ - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&geog_1.epspat[i__ - 1], (ftnlen)sizeof(real));
    e_rsfi();
    if (*(unsigned char *)islat == *(unsigned char *)outlab_1.isouth) {
	slat = -slat;
    }
    ron_1.clat[i__ - 1] = slat * con_1.d2r;
    if (*(unsigned char *)islong == *(unsigned char *)outlab_1.iwest) {
	slong = -slong;
    }
    ron_1.clong[i__ - 1] = slong * con_1.d2r;
    if (*(unsigned char *)isglat == *(unsigned char *)outlab_1.isouth) {
	sglat = -sglat;
    }
    ron_1.glat[i__ - 1] = sglat * con_1.d2r;
    goto L90;
/* *********************************************************************** */
/*     EFVAR CARD                                              ICARD = 14 */
/* *********************************************************************** */
/* .....SAMPLE FOR E, F1, F2 LAYERS, FREQ, SEMI-THICKNESS, HEIGHT OF MAX */
L465:
/* .....THE USER MAY RUN METHOD= 1 TO OBTAIN THESE VALUES FROM THE */
/* .....IONOSPHERIC LONG TERM DATA BASE FILE (LU2) . HE MAY THEN PUNCH THE */
/* .....VALUES ON DATA CARDS INSTEAD OF READING THE DATA BASE FILE. */
/* L470: */
    s_rsfi(&io___60);
    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    for (j = 1; j <= 3; ++j) {
	do_fio(&c__1, (char *)&ron_1.fi[j + i__ * 3 - 4], (ftnlen)sizeof(real)
		);
	do_fio(&c__1, (char *)&ron_1.yi[j + i__ * 3 - 4], (ftnlen)sizeof(real)
		);
	do_fio(&c__1, (char *)&ron_1.hi[j + i__ * 3 - 4], (ftnlen)sizeof(real)
		);
    }
    e_rsfi();
    mfac_1.f2m3[i__ - 1] = 1490.f / (ron_1.hi[i__ * 3 - 1] + 176.f);
    mfac_1.hpf2[i__ - 1] = ron_1.hi[i__ * 3 - 1];
    goto L90;
/* *********************************************************************** */
/*     ESVAR CARD                                              ICARD = 15 */
/* *********************************************************************** */
/* .....SAMPLE FOR ES LAYER, LOW, MIDDLE, HIGH, VIRTUAL HEIGHT */
L480:
/* .....THE USER MAY RUN METHOD= 1 TO OBTAIN THESE VALUES FROM THE */
/* .....IONOSPHERIC LONG TERM DATA BASE FILE (LU2) . HE MAY THEN PUNCH THE */
/* .....VALUES ON DATA CARDS INSTEAD OF READING THE DATA BASE FILE. */
/* L485: */
    s_rsfi(&io___61);
    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&es_1.fs[i__ * 3 - 3], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&es_1.fs[i__ * 3 - 2], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&es_1.fs[i__ * 3 - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&es_1.hs[i__ - 1], (ftnlen)sizeof(real));
    e_rsfi();
    goto L90;
/* *********************************************************************** */
/*     EDP CARD                                                ICARD = 16 */
/* *********************************************************************** */
/* .....THE "EDP" CARD ALLOWS THE USER TO READ IN AND USE AN EXTERNAL */
/* .....ELECTRON DENSITY PROFILE FOR A SPECIFIED SAMPLE AREA */
/* .....(FOR ONE HOP PATH ONLY) */
L490:
    s_rsfi(&io___62);
    do_fio(&c__1, (char *)&jsamp, (ftnlen)sizeof(integer));
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
/* .....ASSUME THE DEFAULT SAMPLE AREA = 1 */
/* .....IF THE SPECIFIED SAMPLE AREA ISN"T 1, 2 OR 3 */
    if (jsamp <= 0) {
	goto L494;
    } else {
	goto L492;
    }
L492:
    if (jsamp - 3 <= 0) {
	goto L496;
    } else {
	goto L494;
    }
L494:
    jsamp = 1;
L496:
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) != 0) {
	goto L500;
    }
/* .....USE THE INTERNAL ELECTRON DENSITY PROFILE INSTEAD OF THE ONE READ */
    contrl_1.ielect[jsamp - 1] = 0;
    goto L90;
/* .....READ THE EXTERNAL ELECTRON DENSITY PROFILE */
L500:
    contrl_1.ielect[jsamp - 1] = 1;
/* .....N O T E    CHANGED TO HTR(50,3) AND FNSQ(50,3) */
    io___64.ciunit = files_1.lui;
    s_rsfe(&io___64);
    for (i__ = 1; i__ <= 50; ++i__) {
	do_fio(&c__1, (char *)&ron_1.htr[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
    io___65.ciunit = files_1.lui;
    s_rsfe(&io___65);
    for (i__ = 1; i__ <= 50; ++i__) {
	do_fio(&c__1, (char *)&ron_1.fnsq[i__ - 1], (ftnlen)sizeof(real));
    }
    e_rsfe();
    goto L90;
/* *********************************************************************** */
/*     AUXIN CARD                                              ICARD = 17 */
/* *********************************************************************** */
/* .....THE "AUXIN" CARD CAUSES INPUT CARD IMAGES TO BE READ FROM THE */
/* .....AUXILLARY INPUT FILE */
L505:
    s_rsfi(&io___66);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    files_1.lui = files_1.lu15;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) != 0) {
	goto L90;
    }
    files_1.lui = files_1.lu5;
    goto L90;
/* *********************************************************************** */
/*     AUXOUT CARD                                             ICARD = 18 */
/* *********************************************************************** */
/* .....THE "AUXOUT" CARD CAUSES THE OUTPUT FILE TO BE CHANGED FROM THE */
/* .....STANDARD OUTPUT FILE TO THE ALTERNATE OUTPUT FILE */
L515:
    s_rsfi(&io___67);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    files_1.luo = files_1.lu16;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) != 0) {
	goto L90;
    }
    files_1.luo = files_1.lu6;
    goto L90;
/* *********************************************************************** */
/*     ANTOUT CARD                                             ICARD = 19 */
/* *********************************************************************** */
/* .....THE "ANTOUT" CARD INDICATES THE ANTENNA PATTERNS CREATED */
/* .....ARE TO BE WRITTEN ON A FILE FOR LATER USE */
L525:
    s_rsfi(&io___68);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    contrl_1.iantou = 1;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) != 0) {
	goto L90;
    }
    contrl_1.iantou = 0;
    goto L90;
/* *********************************************************************** */
/*     OUTGRAPH CARD                                           ICARD = 20 */
/* *********************************************************************** */
/* .....THE "OUTGRAPH" CARD ALLOWS THE USER TO REQUEST OUTPUT OF SEVERAL */
/* .....DIFFERENT METHODS THAT HAVE OUTPUT OPTIONS 3 OR 4 */
L535:
    s_rsfi(&io___69);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    contrl_1.isout = 0;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) == 0) {
	goto L90;
    }
    contrl_1.isout = 1;
    s_rsfi(&io___70);
    do_fio(&c__12, (char *)&contrl_1.ktout[0], (ftnlen)sizeof(integer));
    e_rsfi();
    goto L90;
/* *********************************************************************** */
/*     COMMENT CARD                                            ICARD = 21 */
/* *********************************************************************** */
/* .....THE "COMMENT" CARD ALLOWS THE USER TO PUT COMMENTS IN THE INPUT */
/* .....FILE. IT HAS NO EFFECT ON PROGRAM EXECUTION */
L545:
    if (s_cmp(namex_1.input + 10, "GROU", (ftnlen)4, (ftnlen)4) == 0) {
	io___71.ciunit = files_1.luo;
	s_wsfe(&io___71);
	do_fio(&c__1, namex_1.input + 10, (ftnlen)75);
	e_wsfe();
    }
    goto L90;
/* *********************************************************************** */
/*     FREEFORM                                                ICARD = 22 */
/* *********************************************************************** */
/* .....THE "FREEFORM" CARD INDICATES THAT THE INPUT CONSISTES OF */
/* .....FREEFORM CARD IMAGES */
/*     XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX */
/*     N O T E - THE FREEFORM INPUT ANALYSER IS NOT YET DEVELOPED */
/*     XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX */
L550:
    s_rsfi(&io___72);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    contrl_1.itype = 1;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) != 0) {
	goto L90;
    }
    contrl_1.itype = 0;
    goto L90;
/* *********************************************************************** */
/*     PROCEDURE CARD                                          ICARD = 23 */
/* *********************************************************************** */
/* .....THE "PROCEDURE" CARD ALLOWS THE USER TO DEFINE A PROCEDURE */
/* .....THE PROCEDURE IS STORED ON LU35 AND WHEN A CALL TO THE PROCEDURE */
/* .....OCCURS (IE THE USER SPECIFIES THE NAME OF THE PROCEDURE ON AN */
/* .....INPUT CARD) THE PROGRAM READS THE PROCEDURE FILE AND REPLACES */
/* .....THE PROCEDURE CALL WITH THE PROCEDURE DEFINITION */
L560:
/* .....PROCEDURE FILE HAS ALREADY BEEN CREATED IN SUBROUTINE LISTIN */
/* .....IGNORE THE PROCEDURE DEFINITION ON THE INPUT FILE */
L590:
    jcard = monitr_(&files_1.lui, &contrl_1.maxnam);
    ++contrl_1.kcard;
/* .....SKIP PAST THE "END" CARD */
    if (jcard - 24 != 0) {
	goto L590;
    } else {
	goto L90;
    }
/* *********************************************************************** */
/*     END CARD                                                ICARD = 24 */
/* *********************************************************************** */
/* .....THE "END" CARD IS USED TO END A PROCEDURE DEFINITION */
L625:
    contrl_1.isproc = 0;
    goto L90;
/* *********************************************************************** */
/*     NEXT CARD                                               ICARD = 25 */
/* *********************************************************************** */
/* .....THE "NEXT" CARD TERMINATES A MONTH SUNSPOT LOOP */
L635:
    s_paus("NEXT card no longer valid in VOACAP", (ftnlen)35);
    s_stop("NEXT card no longer valid in VOACAP", (ftnlen)35);
/* cc      GO TO 90 */
/* *********************************************************************** */
/*     QUIT CARD                                               ICARD = 26 */
/* *********************************************************************** */
/* .....THE "QUIT" CARD IS USED TO TERMINATE PROGRAM EXECUTION */
L670:
    metset_1.itrun = 0;
    goto L920;
/* *********************************************************************** */
/*     FPROB CARD                                              ICARD = 27 */
/* *********************************************************************** */
/* .....THE "FPROB" CARD ALLOWS THE USER TO ALTER THE PREDICTED CRITICAL */
/* .....FREQUENCIES. EACH CRITICAL FREQUENCY IS MULTIPLIED BY PSC(N), */
/* .....WHERE N = 1 IS E, N=2 IS F1, N=3 IS F2 AND N=4 IS ES. */
/* .....(N O T E -  E AND F2 ARE NECESSARY) */
L700:
    s_rsfi(&io___74);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) == 0) {
	goto L720;
    }
    psca_1.ipsc = 1;
    s_rsfi(&io___75);
    do_fio(&c__4, (char *)&psca_1.psc[0], (ftnlen)sizeof(real));
    e_rsfi();
    if (psca_1.psc[0] <= 0.f) {
	psca_1.psc[0] = psca_1.pscb[0];
    }
    if (psca_1.psc[1] < 0.f) {
	psca_1.psc[1] = psca_1.pscb[1];
    }
    if (psca_1.psc[2] <= 0.f) {
	psca_1.psc[2] = psca_1.pscb[2];
    }
    if (psca_1.psc[3] < 0.f) {
	psca_1.psc[3] = psca_1.pscb[3];
    }
    goto L90;
L720:
    psca_1.ipsc = 0;
    for (i__ = 1; i__ <= 4; ++i__) {
/* L730: */
	psca_1.psc[i__ - 1] = psca_1.pscb[i__ - 1];
    }
    goto L90;
/* *********************************************************************** */
/*     TOPLINES CARD                                           ICARD = 28 */
/* *********************************************************************** */
/* .....THE "TOPLINES" CARD ALLOWS THE USER TO SPECIFY THE LINES PRINTED */
/*     IN SUBROUTINE OUTTOP (WHENEVER METHOD = 23) */
L750:
    s_rsfi(&io___76);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    outprt_1.lintyp = 0;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) == 0) {
	goto L90;
    }
    outprt_1.lintyp = 1;
    s_rsfi(&io___77);
    do_fio(&c__14, (char *)&outprt_1.lintp[0], (ftnlen)sizeof(integer));
    e_rsfi();
    goto L90;
/* *********************************************************************** */
/*     BOTLINES CARD                                           ICARD = 29 */
/* *********************************************************************** */
/* .....THE "BOTLINES" CARD ALLOWS THE USER TO SPECIFY THE LINES PRINTED */
/*     IN SUBROUTINE OUTBOD (WHENEVER METHOD = 23) */
L770:
    s_rsfi(&io___78);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfi();
    outprt_1.linbyp = 0;
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)3) == 0) {
	goto L90;
    }
    outprt_1.linbyp = 1;
    s_rsfi(&io___79);
    do_fio(&c__14, (char *)&outprt_1.linbd[0], (ftnlen)sizeof(integer));
    e_rsfi();
    goto L90;
/* *********************************************************************** */
/*     INFORMATION CARD                                        ICARD = 30 */
/* *********************************************************************** */
/*     N O T E - THIS OPTION IS NOT AVAILABLE TO ALL USERS AND IF NOT */
/*     AVAILABLE ACTS AS A "DO-NOTHING" CARD AND IS IGNORED */

/*     1.  MODE GENERATION SUBROUTINE.                     SHORT */
/*     2.  OVER-THE-MUF ABSORPTION RATES.                  BOTH */
/*     4.  SELTXR (0.05 to 0.5) CHANGE RESULTS.            LONG */
/*         or LUCAS' LETTER FOR HIGH ORDER MUFS ONLY       SHORT */
/*     8.  LUCAS' LETTER CHANGE RESULTS.                   BOTH */
/*    16.  LONG PATH/SHORT PATH SMOOTHING VALUES.          BOTH (MSPEC=121) */
/*    32.  RAYSET (PAGE 23)                                BOTH */
/*    64.  V. IONOGRAM AND REFLECTRIX (PAGE 21)            BOTH */
/*   128.  EXTRA LONG PATH PARAMETERS                      LONG */

L780:
    s_rsfi(&io___80);
    do_fio(&c__1, (char *)&inform_1.info, (ftnlen)sizeof(integer));
    e_rsfi();
    inform_1.ihshr = (inform_1.info & 1) + (inform_1.info & 2) + (
	    inform_1.info & 32) + (inform_1.info & 128);
    inform_1.ihlng = (inform_1.info & 2) + (inform_1.info & 8) + (
	    inform_1.info & 32) + (inform_1.info & 128);
    goto L90;
/* *********************************************************************** */
/*     AREA    CARD                                            ICARD = 31 */
/* *********************************************************************** */
/* .....AREA    card reads area coverage center and limits */
L800:
    rgrid_1.nx = 0;
    rgrid_1.ny = 0;
    s_rsfi(&io___81);
    do_fio(&c__1, (char *)&rgrid_1.plat, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.plon, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.xmin, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.xmax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.yymin, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.ymax, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rgrid_1.nx, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&rgrid_1.ny, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&contrl_1.itype, (ftnlen)sizeof(integer));
    e_rsfi();
    if (rgrid_1.nx == 0) {
	rgrid_1.nx = 5;
    }
    if (rgrid_1.ny == 0) {
	rgrid_1.ny = 5;
    }
    rgrid_1.iproj = 7;
/*  great circle projection */
    if (contrl_1.itype != 0) {
	rgrid_1.iproj = 8;
    }
/*  lat/lon for GRIB format */
    carea_1.iarea = 1;
    goto L90;
/* *********************************************************************** */
/*     LINEMAX CARD                                            ICARD = 32 */
/* *********************************************************************** */
/* .....LINEMAX card reads maximum lines per page */
L805:
    s_rsfi(&io___82);
    do_fio(&c__1, (char *)&outprt_1.linmax, (ftnlen)sizeof(integer));
    e_rsfi();
    if (outprt_1.linmax < 30) {
	outprt_1.linmax = 55;
    }
    goto L90;
/* *********************************************************************** */
/*     COEFFS  CARD                                            ICARD = 33 */
/* *********************************************************************** */
/* .....COEFFS card allows either CCIR or URSI88 foF2 coefficients */
L806:
    s_copy(ccoeff_1.coeff, namex_1.input + 10, (ftnlen)4, (ftnlen)4);
    if (s_cmp(ccoeff_1.coeff, "URSI", (ftnlen)4, (ftnlen)4) != 0) {
	s_copy(ccoeff_1.coeff, "CCIR", (ftnlen)4, (ftnlen)4);
    }
    goto L90;
/* *********************************************************************** */
/*     (ZONES) CARD                                            ICARD = 34 */
/* *********************************************************************** */
/* .....CIRAF zone list to calculate values at CIRAF test points */
L810:
    rdciraf_();
/*  read the 911 CIRAF test points */
    s_copy(cirafz, namex_1.input + 10, (ftnlen)30, (ftnlen)30);
    parse_zones__(cirafz, zones, &nzones, (ftnlen)30, (ftnlen)4);
    zones_to_tp__(zones, &nzones, cciraf_tp__1.idx_tp__, &cciraf_tp__1.ntp, (
	    ftnlen)4);
/*  convert zones to Test Points */
    goto L90;
/* *********************************************************************** */
/*     (BLANK) CARD                                            ICARD = 35 */
/* *********************************************************************** */
/* .....A "(BLANK)" CARD ACTS AS A "DO-NOTHING" CARD AND IS IGNORED */
L820:
    goto L90;
/* *********************************************************************** */
/*     (USER DEFINED PROCEDURE NAME) CARD */
/* *********************************************************************** */
/* .....THE "(USER DEFINED PROCEDURE NAME)" CARD PLACES THE CARD IMAGES */
/*     DEFINED BY THE USER PROCEDURE INTO THE INPUT STREAM */
L880:
    al__1.aerr = 0;
    al__1.aunit = files_1.lu35;
    f_rew(&al__1);
    contrl_1.isproc = 1;
/* .....LOCATE THE DESIRED PROCEDURE ON THE PROCEDURE FILE */
L890:
    jcard = monitr_(&files_1.lu35, &contrl_1.maxnam);
    if (jcard - contrl_1.icard != 0) {
	goto L890;
    } else {
	goto L90;
    }
/* .....END OF NAMES */
/* .....EXECUTE PROGRAM IF TWO CONSECUTIVE CARDS WITH THE SAME NAME */
L900:
    contrl_1.ired = -1;
    goto L415;
/* .....E R R O R IN THE INPUT - CARD NAME NOT FOUND IN THE CARD NAME LIST */
L910:
    io___86.ciunit = files_1.luo;
    s_wsfe(&io___86);
    e_wsfe();
    metset_1.itrun = 0;
L920:
    for (i__ = 1; i__ <= 12; ++i__) {
/*  if any daily predictions, must use URSI */
	if (cdaily_1.idaily[i__ - 1] != 0) {
	    s_copy(ccoeff_1.coeff, "URSI", (ftnlen)4, (ftnlen)4);
	}
/* L930: */
    }
    return 0;
/* .....FORMAT SPECIFICATIONS */
/* L1401: */
/* L1402: */
/* L1403: */
/* L1406: */
/* L1502: */
} /* decred_ */

