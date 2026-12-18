/* ./voacapw/luffy.f -- translated by f2c (version 20200916).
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
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

struct {
    real gaint[13], gainr[13];
} cgains_;

#define cgains_1 cgains_

struct {
    real snxx[13];
} sncom_;

#define sncom_1 sncom_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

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
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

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
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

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
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* Table of constant values */

static integer c__0 = 0;
static integer c__1 = 1;
static integer c__2 = 2;
static doublereal c_b82 = 10.;
static doublereal c_b83 = 37.5;

/* ###luffy.for */
/* Subroutine */ int luffy_(integer *ipflag)
{
    /* Format strings */
    static char fmt_291[] = "(\002 \"LUFFY\"  FREQ=\002,f6.2,\002   DIST="
	    "\002,f7.0,\002   L/S PA\002,\002TH MODEL= \"\002,a1,\002\"\002,/"
	    ",7x,\002Short Path SIG L-Decile=\002,f6.2,5x,\002LONG Path SIG L"
	    "-Decile=\002,f6.2,/,7x,\002Short Path SIG  \002,\002DBW=   \002,"
	    "f6.2,5x,\002LONG Path SIG  DBW=    \002,f6.2,/,7x,\002Sm\002,"
	    "\002oothed SIG L-Decile= \002,f6.2,5x,\002Smoothed SIGPOW\002"
	    ",\002=     \002,\002  \002,f6.2)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1;
    doublereal d__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);
    double pow_dd(doublereal *, doublereal *), r_lg10(real *);

    /* Local variables */
    extern /* Subroutine */ int allmodes_(integer *, real *);
    static integer k, if__, ig, il, is, ip, mspec_temp__;
    static real zdu[13], zdl[13];
    static char itf[1];
    static integer ifx, ili;
    static real hop;
    static integer idx;
    static real xdbu[26]	/* was [13][2] */, ydbw[26]	/* was [13][2]
	     */;
    static integer inhp[26]	/* was [13][2] */;
    static char xmdl[1], mflg[3*3];
    static real pluf;
    static integer ihmx, imap, ixhp, ihop;
    static real fval, delx, flow, rlow, xsndb[26]	/* was [13][2] */, 
	    xsnpr[26]	/* was [13][2] */;
    static char ymode[2*13*2];
    extern /* Subroutine */ int anois1_(void), fobby_(integer *);
    static integer ihmin, iflag;
    extern /* Subroutine */ int findf_(integer *), lecden_(integer *);
    static integer ihsrt, ihstp, ihmax;
    extern /* Subroutine */ int fdist_(integer *, integer *, integer *), 
	    inmuf_(integer *, integer *), esmod_(void), esreg_(void), mpath_(
	    integer *), relbil_(integer *, real *);
    static real slpld;
    static integer inmode[13];
    static real yangle[26]	/* was [13][2] */, xsprob[26]	/* was [13][2]
	     */, ycprob[26]	/* was [13][2] */, ydblos[26]	/* was [13][2]
	     */, ydelay[26]	/* was [13][2] */, yvhigh[26]	/* was [13][2]
	     */, yrgain[26]	/* was [13][2] */, ytgain[26]	/* was [13][2]
	     */, xsnrlw[26]	/* was [13][2] */;
    static char zmoder[2*13];
    static real xsnrup[26]	/* was [13][2] */;
    extern /* Subroutine */ int frqcom_(real *, integer *), selmod_(void), 
	    genion_(integer *), alosfv_(integer *), setlng_(void), sigdis_(
	    void), genois_(void);
    static integer nummod;
    extern /* Subroutine */ int gmloss_(void), seltxr_(void), lngpat_(void), 
	    serprb_(integer *), outall_(integer *);
    static real sspld, delpow, disint, smooth;
    extern real pwrdb_(real *);
    static real fhigh, rhigh, xreliab[26]	/* was [13][2] */, zangler[13]
	    , ydblosl[26]	/* was [13][2] */, ydblosu[26]	/* was [13][2]
	     */, xprobmp[26]	/* was [13][2] */;

    /* Fortran I/O blocks */
    static cilist io___13 = { 0, 99, 0, "(A1,/,10x,23hVCLS VERSION Short Pat"
	    "h)", 0 };
    static cilist io___14 = { 0, 99, 0, "(/,1X,A10,A7,1X,A3,6H  SSN ,F4.0,F6"
	    ".0,5H UT  ,F7.0,    5H KM  ,F8.3,4H MHZ)", 0 };
    static cilist io___15 = { 0, 99, 0, "(A,3(A3,I1,A2,1H=,F7.2,2X),/,1X,66("
	    "1H=))", 0 };
    static cilist io___21 = { 0, 99, 0, "(A,4I3,3F8.2)", 0 };
    static cilist io___25 = { 0, 99, 0, "(1x,66(1h-))", 0 };
    static cilist io___26 = { 0, 99, 0, "(1x,66(1h-))", 0 };
    static cilist io___28 = { 0, 99, 0, "(A1,/,10x,22hVCLS VERSION LONG Path)"
	    , 0 };
    static cilist io___29 = { 0, 99, 0, "(/,1X,A10,A7,1X,A3,6H  SSN ,F4.0,F6"
	    ".0,5H UT  ,F7.0,    5H KM  ,F8.3,4H MHZ)", 0 };
    static cilist io___30 = { 0, 99, 0, "(A,3(A3,I1,A2,1H=,F7.2,2X),/,1X,66("
	    "1H=))", 0 };
    static cilist io___31 = { 0, 99, 0, "(1x,66(1h-))", 0 };
    static cilist io___66 = { 0, 99, 0, "(A1,/,10x,22hVCLS VERS L/S SMOOTHIN"
	    ",        1hG)", 0 };
    static cilist io___67 = { 0, 99, 0, "(/,1x,66(1h=))", 0 };
    static cilist io___68 = { 0, 99, 0, fmt_291, 0 };
    static cilist io___70 = { 0, 99, 0, "(1x,66(1h-))", 0 };


/* ------------------------------- */

/*     LONG AND SHORT PATH SYSTEM PERFORMANCE AND LUFS. */

/*          IPFG        FUNCTION */
/*          ----        ----------------------------- */
/*           100        SHORT PATH SYSTEM PERFORMANCE */
/*           200        LONG PATH SYSTEM PERFORMANCE */
/*           300        SHORT PATH LUF */
/*           400        LONG PATH LUF */

/*  transmitter & receiver gains */
/* 125PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* 125PC      COMMON/LPALMOT2/zACAV(24,4,2),zASM(24,4,2),zDSL(24,4,2), */
/* 125PC     +zDSU(24,4,2),zYMUF(4,24,4,2),zYFOT(4,24,4,2),zYHPF(4,24,4,2), */
/* 125PC     +zFVMUF(4,24,4,2),zSIGL(4,24,4,2),zSIGU(4,24,4,2) */
/* PC      COMMON/MAPS/VMAP(12,6,50,90),PNT(2,3),ILT,ILG,NLAT,NLON,IMAP */
/* cc      COMMON/MAPS/VMAP(3,3,45,50),PNT(2,3),ILT,ILG,NLAT,NLON,IMAP */
/* .....TEMPORARY STORAGE */
    *(unsigned char *)itf = '\f';
    gh_ipfg__1.ipfg = *ipflag;
    mspec_temp__ = contrl_1.mspec;
/* cc      write(luo,'('' In LUFFY('',2i5,'')  gcdkm='',2f10.2)') */
/* cc     +      mspec,ipfg,gcdkm,gcd */
    if (contrl_1.mspec == 121 && don_1.gcdkm > 1e4f) {
	gh_ipfg__1.ipfg = 200;
    }
/*  use long path method */
    if (contrl_1.mspec == 121 && don_1.gcdkm > 1e4f) {
	contrl_1.mspec = 0;
    }
/* cc      write(luo,'('' In luffy('',2i5,'')  gcdkm='',2f10.2)') */
/* cc     +      mspec,ipfg,gcdkm,gcd */
/*  beyond smoothing distance */
    if (gh_ipfg__1.ipfg > 200) {
/* .......FREQUENCY COMPLEMENT */
	frqcom_(frq_1.frea, &c__0);
	pluf = (real) ion_1.lufp;
/* .......REQUIRED RELIABILITY */
	pluf *= .01f;
    }
/* .....SELECT CONTROLLING SAMPLE AREA */
    selmod_();
/*  GET NOISE VALUE AT 1 MHZ  FOR RCVR SITE */
    anois1_();
L83:
    if (gh_ipfg__1.ipfg == 100 || gh_ipfg__1.ipfg == 300) {
/* .......SET FLAG TO INDICATE SHORT PATH MODEL */
	contrl_1.jlong = -1;
	*(unsigned char *)xmdl = 'S';
/* .......SELECT SHORT PATH CONTROL AREA */
	k = frq_1.jmode;
    } else {
/* .......SET FLAG TO INDICATE LONG PATH MODEL */
	contrl_1.jlong = 1;
	*(unsigned char *)xmdl = 'L';
/* .......SELECT LONG PATH TRANSMITTER AREA */
	k = 1;
	frq_1.itxrcp[0] = 1;
	if (contrl_1.mspec == 121 && frq_1.jmode == k) {
	    goto L85;
	}
/* 125PC        IF(MSPEC.EQ.125.AND.JMODE.EQ.K)GO TO 85 */
/*  C121PC */
    }
/* .....ELECTRON DENSITY PROFILE */
L84:
    lecden_(&k);
/* .....IONOGRAM */
    genion_(&k);
/* .....REFLECTRIX TABLE */
    fobby_(&k);
/* .....DEVIATION LOSS FACTOR */
    alosfv_(&k);
    if (gh_ipfg__1.ipfg == 100 || k > 1) {
	goto L87;
    }
/* .....FIND LONG PATH RECEIVER INDEX */
L85:
    k = ron_1.kfx;
    frq_1.itxrcp[1] = ron_1.kfx;
    if (contrl_1.mspec == 121 && frq_1.jmode == k) {
	goto L87;
    }
/* 125PC      IF(MSPEC.EQ.125.AND.JMODE.EQ.K)GO TO 87 */
/*  C121PC */
    if (ron_1.kfx == 1) {
	frq_1.itxrcp[1] = 2;
	goto L87;
    }
    goto L84;
/* .....CAN RUN FOR SHORT PATHS ALSO */
/* .....SO SET ALL SAMPLE AREAS */
L87:
    setlng_();
/* .....SET ABSORPTION LOSS PARAMETERS, ADJUST SIGNAL DISTRIBUTION TABLES */
/* cc      write(*,'(''before sigdis'')') */
    sigdis_();
/* ``````````````````````````````````````````````````````````````` */
/* 125SPLP      IF(MSPEC.EQ.125.AND.GCDKM.GE.7000.)THEN */
/* 125SPLP        zacav(IUR,ISZ,ISP)=acav */
/* 125SPLP        zasm(IUR,ISZ,ISP)=asm */
/* 125SPLP        zdsl(IUR,ISZ,ISP)=dsl */
/* 125SPLP        zdsu(IUR,ISZ,ISP)=dsu */
/* 125SPLP        do 88 ILY=1,4 */
/* 125SPLP        zymuf(ILY,IUR,ISZ,ISP)=ymuf(ILY) */
/* 125SPLP        zyfot(ILY,IUR,ISZ,ISP)=yfot(ILY) */
/* 125SPLP        zyhpf(ILY,IUR,ISZ,ISP)=yhpf(ILY) */
/* 125SPLP        zfvmuf(ILY,IUR,ISZ,ISP)=fvmuf(ILY) */
/* 125SPLP        zSIGL(ILY,IUR,ISZ,ISP)=SIGL(ILY) */
/* 125SPLP        zSIGU(ILY,IUR,ISZ,ISP)=SIGU(ILY) */
/* 125SPLP   88   continue */
/* 125SPLP      ENDIF */
/* ----------------------------------------------- */
    ihmin = mufs_1.nhopmf[0];
    if (mufs_1.nhopmf[1] > 0 && mufs_1.nhopmf[1] < ihmin) {
	ihmin = mufs_1.nhopmf[1];
    }
    if (mufs_1.nhopmf[2] < ihmin) {
	ihmin = mufs_1.nhopmf[2];
    }
    ihmx = mufs_1.nhopmf[0];
    if (mufs_1.nhopmf[1] > 0 && mufs_1.nhopmf[1] > ihmx) {
	ihmx = mufs_1.nhopmf[1];
    }
    if (mufs_1.nhopmf[2] > ihmx) {
	ihmx = mufs_1.nhopmf[2];
    }
/* ----------------------------------------------- */
/* .....START FREQUENCY LOOP */
    son_1.nhp[12] = -1;
    *(unsigned char *)&son_1.mdl[12] = *(unsigned char *)xmdl;
    for (ifx = 1; ifx <= 12; ++ifx) {
/* L90: */
	*(unsigned char *)&son_1.mdl[ifx - 1] = ' ';
    }
    for (ifx = 1; ifx <= 12; ++ifx) {
	imap = 0;
/* cc      IF(IMAP.GT.0.AND.IFX.GT.2)THEN */
/* cc        IF(IFX.LT.12)GO TO 265 */
/* cc      ENDIF */
/*  force IMAP=0 */
	gh_ipfg__1.ipfg = *ipflag;
	if (gh_ipfg__1.ipfg < 300) {
/* .......PRESET IN COMMON/SON/ */
	    son_1.nhp[ifx - 1] = -1;
	    son_1.sprob[ifx - 1] = 0.f;
	    son_1.probmp[ifx - 1] = 0.f;
	    if (frq_1.frel[ifx - 1] <= 0.f) {
		goto L265;
	    }
/*  no frequency */
	    frq_1.freq = frq_1.frel[ifx - 1];
	} else {
	    frq_1.freq = frq_1.frea[ifx - 1];
	    son_1.reliab[ifx - 1] = 0.f;
	}
/* -------------------------------------------------- */
	iflag = 0;
/* cc        IFQN=IFX */
	allmodes_(&iflag, &frq_1.freq);
/* 125PC      ENDIF */
/* .....NOISE DISTRIBUTION */
/* cc      write(*,'(''before genois'')') */
	genois_();
	if (gh_ipfg__1.ipfg == 100 || gh_ipfg__1.ipfg == 300) {
	    if (inform_1.ihshr > 0 || (inform_1.info & 8) > 0) {
		for (ili = 1; ili <= 3; ++ili) {
/* L121: */
		    s_copy(mflg + (ili - 1) * 3, "   ", (ftnlen)3, (ftnlen)3);
		}
		s_copy(mflg + (mufs_1.modmuf - 1) * 3, "(*)", (ftnlen)3, (
			ftnlen)3);
		if (ifx == 1) {
		    s_wsfe(&io___13);
		    e_wsfe();
		}
		s_wsfe(&io___14);
		do_fio(&c__1, itf, (ftnlen)1);
		do_fio(&c__2, alpha_1.itran, (ftnlen)10);
		do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3)
			;
		do_fio(&c__1, (char *)&don_1.ssn, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
		e_wsfe();
		s_wsfe(&io___15);
		do_fio(&c__1, "  CIRCUIT(*) MUFS   ", (ftnlen)20);
		for (il = 1; il <= 3; ++il) {
		    do_fio(&c__1, mflg + (il - 1) * 3, (ftnlen)3);
		    do_fio(&c__1, (char *)&mufs_1.nhopmf[il - 1], (ftnlen)
			    sizeof(integer));
		    do_fio(&c__1, outlab_1.laytyp + (il - 1 << 1), (ftnlen)2);
		    do_fio(&c__1, (char *)&mufs_1.ymuf[il - 1], (ftnlen)
			    sizeof(real));
		}
		e_wsfe();
	    }
/* .......RAY SET TABLE */
	    findf_(&k);
	    if (reflx_1.dmaxkm[k - 1] <= 0.f) {
		goto L122;
	    } else {
		goto L123;
	    }
L122:
	    if (gh_ipfg__1.ipfg == 300) {
		goto L265;
	    } else {
/* ----------------------------------------------- */
/* .......ONLY ONE OVER THE MUF MODE */
/* ?????????????????????????????????????????? */
		ihsrt = ihmin;
		ihstp = ihmin;
	    }
	    goto L124;
/* .......UP TO THREE HOPS */
L123:
	    ihsrt = don_1.gcdkm / reflx_1.dmaxkm[k - 1] + 1.f;
	    ihmax = don_1.gcdkm / reflx_1.dskpkm[k - 1];
	    if (ihsrt < ihmin) {
		ihsrt = ihmin;
	    }
	    if (ihmax < ihsrt) {
		ihmax = ihsrt;
	    }
/* Computing MIN */
	    i__1 = ihmax, i__2 = ihsrt + 2;
	    ihstp = min(i__1,i__2);
	    if (ihsrt > ihmin) {
/* Computing MAX */
		i__1 = ihmin, i__2 = ihstp - 2;
		ihsrt = max(i__1,i__2);
	    }
/* ----------------------------------------------- */
L124:
	    ixhp = 0;
/* .......HOP LOOP */
	    if ((inform_1.info & 1) > 0) {
		s_wsfe(&io___21);
		do_fio(&c__1, "  IHMIN,IHMAX,IHSRT,IHSTP,DMAX,DSKP,DKM", (
			ftnlen)39);
		do_fio(&c__1, (char *)&ihmin, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&ihmax, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&ihsrt, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&ihstp, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&reflx_1.dmaxkm[k - 1], (ftnlen)sizeof(
			real));
		do_fio(&c__1, (char *)&reflx_1.dskpkm[k - 1], (ftnlen)sizeof(
			real));
		do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
		e_wsfe();
	    }
/* cc      write(*,'(''before do 262'')') */
	    i__1 = ihstp;
	    for (ihop = ihsrt; ihop <= i__1; ++ihop) {
		++ixhp;
		hop = (real) ihop;
/* .......HOP DISTANCE */
/* cc       write(*,'(''ihop,gcd='',i5,f10.2)') ihop,gcd */
		modes_1.ghop = don_1.gcd / hop;
/* .......FIND UP TO SIX MODES */
		fdist_(&ihop, &k, &nummod);
		inmuf_(&ihop, &nummod);
/* .......SAVE ALL MODES AVAILABLE */
		allmodes_(&gh_ipfg__1.ipfg, &hop);
		if (inform_1.ihshr > 0) {
		    s_wsfe(&io___25);
		    e_wsfe();
		}
/* L262: */
	    }
/* cc      write(*,'(''after  do 262'')') */
/* .......END OF THE HOP LOOP */
/* .......UP TO 2 ES MODES */
	    esmod_();
/* .......ONE ES - F MODES */
	    esreg_();
	    if ((inform_1.info & 8) > 0) {
		s_wsfe(&io___26);
		e_wsfe();
	    }
	    fval = 999.f;
/* 125SPLP        IF(MSPEC.EQ.125.AND.GCDKM.GE.7000.)FVAL=990. */
	    allmodes_(&c__2, &fval);
	} else {
	    if (inform_1.ihlng > 0) {
		if (ifx == 1) {
		    s_wsfe(&io___28);
		    do_fio(&c__1, itf, (ftnlen)1);
		    e_wsfe();
		}
		for (ili = 1; ili <= 3; ++ili) {
/* L263: */
		    s_copy(mflg + (ili - 1) * 3, "   ", (ftnlen)3, (ftnlen)3);
		}
		s_copy(mflg + (mufs_1.modmuf - 1) * 3, "(*)", (ftnlen)3, (
			ftnlen)3);
		s_wsfe(&io___29);
		do_fio(&c__2, alpha_1.itran, (ftnlen)10);
		do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3)
			;
		do_fio(&c__1, (char *)&don_1.ssn, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
		e_wsfe();
		s_wsfe(&io___30);
		do_fio(&c__1, "  CIRCUIT(*) MUFS   ", (ftnlen)20);
		for (il = 1; il <= 3; ++il) {
		    do_fio(&c__1, mflg + (il - 1) * 3, (ftnlen)3);
		    do_fio(&c__1, (char *)&mufs_1.nhopmf[il - 1], (ftnlen)
			    sizeof(integer));
		    do_fio(&c__1, outlab_1.laytyp + (il - 1 << 1), (ftnlen)2);
		    do_fio(&c__1, (char *)&mufs_1.ymuf[il - 1], (ftnlen)
			    sizeof(real));
		}
		e_wsfe();
	    }
/* .......AREA COVERAGE, TRANSMITTER END */
	    findf_(frq_1.itxrcp);
/* .......AREA COVERAGE, RECEIVER END */
	    findf_(&frq_1.itxrcp[1]);
/* .......GAIN MINUS LOSS */
	    gmloss_();
/* 125SPLP        IF(MSPEC.EQ.125)THEN */
/* 125SPLP          CALL ALLMODES(ipfg,999.) */
/* 125SPLP          GO TO 265 */
/* 125SPLP        ENDIF */
/* ```````````````````````````````````````````````````````````````````````` */
/* .......SELECT OPTIMUM AT TRANSMITTER/RECEIVER ENDS */
	    seltxr_();
/* .......DO MODE CALCULATIONS */
/* cc      write(luo,'(''calling LNGPAT'')') */
	    lngpat_();
	    if (inform_1.ihlng > 0) {
		s_wsfe(&io___31);
		e_wsfe();
	    }
	}
/* 125PC      IF(MSPEC.EQ.125)GO TO 265 */
/* .....COMBINED RELIABILITY */
/* cc      write(*,'(''before genois2'')') */
	genois_();
/* cc      write(luo,'(''before relbil'')') */
	relbil_(&ifx, &frq_1.freq);
	if (gh_ipfg__1.ipfg < 300) {
/* .......CHECK TO SEE IF SERVICE PROBABILITIES ARE TO BE OUTPUT */
	    if (outprt_1.linbot[13] <= 0) {
		goto L285;
	    } else {
		goto L280;
	    }
/* .......CALCULATE SERVICE PROBABILITIES */
L280:
	    serprb_(&ifx);
L285:
	    if (gh_ipfg__1.ipfg == 100) {
/* .........CALCULATE MULTIPATH */
		mpath_(&ifx);
	    } else {
/* .........SET RECEIVER END */
		is = allmode_1.nmode[1];
		s_copy(alpha_1.moder + (ifx - 1 << 1), outlab_1.laytyp + (is 
			- 1 << 1), (ftnlen)2, (ftnlen)2);
		son_1.angler[ifx - 1] = allmode_1.b[1];
	    }
/* .......normal ALL MODE OUTPUT */
	    outall_(&ifx);
	} else {
/* .......TEST RELIABILITY */
	    if (son_1.reliab[ifx - 1] >= pluf) {
		goto L165;
	    }
	}
/* 121PC      ****************************************************** */
/* cc      write(luo,'(''before IF, mspec,ipflag='',2i5)') mspec,ipflag */
/* cc      write(luo,'(''angle('',i2,'')='',2f10.3)') */
/* cc     +        ifx,angle(ifx),dblos(ifx) */
	if (contrl_1.mspec == 121) {
	    idx = (*ipflag + 1) / 100;
/* cc        idx=(ipfg+1)/100 */
/* cc      write(luo,'(''ifx,idx,ipflag,ipfg='',4i5)') ifx,idx,ipflag,ipfg */
	    yangle[ifx + idx * 13 - 14] = son_1.angle[ifx - 1];
	    ycprob[ifx + idx * 13 - 14] = son_1.cprob[ifx - 1];
	    ydblos[ifx + idx * 13 - 14] = son_1.dblos[ifx - 1];
	    ydblosl[ifx + idx * 13 - 14] = son_1.dblosl[ifx - 1];
	    ydblosu[ifx + idx * 13 - 14] = son_1.dblosu[ifx - 1];
	    ydelay[ifx + idx * 13 - 14] = son_1.delay[ifx - 1];
	    ydbw[ifx + idx * 13 - 14] = son_1.dbw[ifx - 1];
	    inhp[ifx + idx * 13 - 14] = son_1.nhp[ifx - 1];
	    yvhigh[ifx + idx * 13 - 14] = son_1.vhigh[ifx - 1];
	    s_copy(ymode + (ifx + idx * 13 - 14 << 1), alpha_1.mode + (ifx - 
		    1 << 1), (ftnlen)2, (ftnlen)2);
	    xdbu[ifx + idx * 13 - 14] = son_1.dbu[ifx - 1];
	    xreliab[ifx + idx * 13 - 14] = son_1.reliab[ifx - 1];
	    xsndb[ifx + idx * 13 - 14] = son_1.sndb[ifx - 1];
	    xsnpr[ifx + idx * 13 - 14] = son_1.snpr[ifx - 1];
	    xsnrlw[ifx + idx * 13 - 14] = son_1.snrlw[ifx - 1];
	    xsnrup[ifx + idx * 13 - 14] = son_1.snrup[ifx - 1];
	    xsprob[ifx + idx * 13 - 14] = son_1.sprob[ifx - 1];
	    xprobmp[ifx + idx * 13 - 14] = son_1.probmp[ifx - 1];
	    ytgain[ifx + idx * 13 - 14] = allmode_1.tgain[0];
	    yrgain[ifx + idx * 13 - 14] = allmode_1.rgain[0];
/* cc        write(luo,'('' saving gains('',2i3,2h)=,5f10.4)') */
/* cc     +    ifx,idx,tgain(1),rgain(1),angle(ifx)!  ,tgain(ifx),rgain(ifx) */
/* cc      if(ipflag.eq.200) write(luo,1234) du,dl,angler(ifx) */
/* cc1234  format('ipflag=200=',3f10.3) */
	    if (*ipflag == 200) {
/* .........SAVE LONG PATH PARAMETERS */
		zdu[ifx - 1] = anois_1.du;
		zdl[ifx - 1] = anois_1.dl;
		inmode[ifx - 1] = allmode_1.nmode[0];
/* cc      write(luo,'(''save long path='',i5,f10.3)') ifx,angler(ifx) */
		zangler[ifx - 1] = son_1.angler[ifx - 1];
/* cc          ZRGAIN(IFX)=RGAIN(1) */
		s_copy(zmoder + (ifx - 1 << 1), alpha_1.moder + (ifx - 1 << 1)
			, (ftnlen)2, (ftnlen)2);
	    }
	}
/* cc      write(*,'(''before 265'')') */
/* 121PC      ****************************************************** */
L265:
	;
    }
/* .....END OF FREQUENCY LOOP */
/* cc      IF(IMAP.GT.0)THEN */
/* ccC.......IF IMAP SAVE DATA */
/* cc        VMAP(JTX,3,ILT,ILG)=ALLMUF(IT) */
/* cc        DO 266 IF=1,2 */
/* cc        IF(FREL(IF).GT.0.)THEN */
/* cc          VMAP(JTX,IF,ILT,ILG)=RSN-SNPR(IF) */
/* cc        ENDIF */
/* cc  266   CONTINUE */
/* cc        RETURN */
/* cc      ENDIF */
/* .....IF ALLMODES AND DIST GT 7000 RECYCLE TO CALCULATE LONG PATH MODEL */
/* 125PC      if(MSPEC.eq.125)THEN */
/* 125SPLP        IF(GCDKM.GE.7000..AND.IPFLAG.EQ.100)THEN */
/* 125SPLP          IPFLAG=200 */
/* 125SPLP          IPFG=200 */
/* 125SPLP          GO TO 83 */
/* 125SPLP        ENDIF */
/* ADD IAND(INFO,16) HERE, IF L/S OUTPUT DESIRED FOR MSPEC 125 */
/* 125PC        RETURN */
/* 125PC      ENDIF */
    if (ion_1.method == 25) {
	goto L999;
    }
/*  done */
    if (gh_ipfg__1.ipfg >= 300) {
	goto L300;
    }
/* 121PC  ************************************************************ */
/*           Smoothing ONLY for distances  7000 - 10000 km */
    if (contrl_1.mspec != 121) {
	goto L999;
    }
/* cc      write(luo,'(''smoothing?'',f10.2)') gcdkm */
/*  done */
    if (don_1.gcdkm < 7e3f) {
	goto L999;
    }
/*  done */
    if (don_1.gcdkm > 1e4f) {
	goto L999;
    }
/* .........Do LONG and Short Path Model */
/* !  why was this commented out? */
    if (*ipflag == 100) {
	*ipflag = 200;
	gh_ipfg__1.ipfg = 200;
/* cc            call outlin */
	goto L83;
    }
/* cc            call outlin */
/* ...........Use LONG Path/Short Path Smoothing From VOA Memo  15 Jan 1991 */
    *(unsigned char *)&son_1.mdl[12] = 'M';
/* cc      write(luo,111) */
/* cc111   format(' Path     gcdkm      if  Freq    ydbw    ', */
/* cc     +       'ydblosl   s?pld   delpow') */
    for (if__ = 1; if__ <= 12; ++if__) {
	*(unsigned char *)&son_1.mdl[if__ - 1] = ' ';
	frq_1.freq = frq_1.frel[if__ - 1];
	if (frq_1.freq <= 0.f) {
	    goto L290;
	}
	slpld = ydbw[if__ + 12] - (r__1 = ydblosl[if__ + 12], abs(r__1));
/*  abs added 9/14/94 per VOA */
	sspld = ydbw[if__ - 1] - (r__1 = ydblosl[if__ - 1], abs(r__1));
/*  abs added 9/14/94 per VOA */
	delpow = slpld - sspld;
/* cc      write(luo,112) gcdkm,if,freq,ydbw(if,1),ydblosl(if,1),sspld,delpow */
/* cc112   format(' Short=',f10.2,i5,f7.3,4f9.3) */
/* cc      write(luo,113)               ydbw(if,2),ydblosl(if,2),slpld */
/* cc113   format(' Long =',22x,3f9.3) */
/* cc            if(delpow.lt.0. .and. gcdkm.le.10000.)then */
/*          for distances > 10000km, use higher signal level */
	if (delpow < 0.f) {
/* .............Use short path */
	    idx = 1;
	    *(unsigned char *)&son_1.mdl[if__ - 1] = 'S';
	    s_copy(alpha_1.moder + (if__ - 1 << 1), ymode + (if__ - 1 << 1), (
		    ftnlen)2, (ftnlen)2);
	    son_1.angler[if__ - 1] = yangle[if__ - 1];
	    allmode_1.tgain[if__ - 1] = ytgain[if__ - 1];
	    allmode_1.rgain[if__ - 1] = yrgain[if__ - 1];
	    cgains_1.gaint[if__ - 1] = allmode_1.tgain[if__ - 1];
/*  this is what is really printed */
	    cgains_1.gainr[if__ - 1] = allmode_1.rgain[if__ - 1];
/*  this is what is really printed */
	    sncom_1.snxx[if__ - 1] = don_1.rsn - xsnpr[if__ - 1];
/* cc              write(luo,'('' short smoothing gains='',2f10.4,i5)') */
/* cc     +                   tgain(if),rgain(if),if */
/*  save short path for printing */
	} else {
/* .............Use LONG Path or Use Smoothing if Dist LT 10000 */
	    idx = 2;
	    *(unsigned char *)&son_1.mdl[if__ - 1] = 'L';
	    s_copy(alpha_1.moder + (if__ - 1 << 1), zmoder + (if__ - 1 << 1), 
		    (ftnlen)2, (ftnlen)2);
	    son_1.angler[if__ - 1] = zangler[if__ - 1];
	    anois_1.du = zdu[if__ - 1];
	    anois_1.dl = zdl[if__ - 1];
	    allmode_1.b[0] = yangle[if__ + 12];
	    allmode_1.tllow[0] = ydblosl[if__ + 12];
	    allmode_1.tlhgh[0] = ydblosu[if__ + 12];
	    allmode_1.timed[0] = ydelay[if__ + 12];
	    allmode_1.hn[0] = (real) inhp[if__ + 12];
	    allmode_1.hp[0] = yvhigh[if__ + 12];
	    allmode_1.prob[0] = ycprob[if__ + 12];
	    allmode_1.nmode[0] = inmode[if__ - 1];
/* cc              rgain(1)=ZRGAIN(IF) */
	    allmode_1.tgain[0] = ytgain[if__ + 12];
	    allmode_1.rgain[0] = yrgain[if__ + 12];
/* cc              write(luo,'('' long smoothing gains='',2f10.4,i5)') */
/* cc     +                   tgain(1),rgain(1),if */
	    allmode_1.eff[0] = son_1.rneff[if__ - 1];
/* cc      write(luo,'(''eff='',f10.3)') eff(1) */
	}
	s_copy(alpha_1.mode + (if__ - 1 << 1), ymode + (if__ + idx * 13 - 14 
		<< 1), (ftnlen)2, (ftnlen)2);
	son_1.angle[if__ - 1] = yangle[if__ + idx * 13 - 14];
	son_1.cprob[if__ - 1] = ycprob[if__ + idx * 13 - 14];
	son_1.dblos[if__ - 1] = ydblos[if__ + idx * 13 - 14];
	son_1.dblosl[if__ - 1] = ydblosl[if__ + idx * 13 - 14];
	son_1.dblosu[if__ - 1] = ydblosu[if__ + idx * 13 - 14];
	son_1.delay[if__ - 1] = ydelay[if__ + idx * 13 - 14];
	son_1.dbw[if__ - 1] = ydbw[if__ + idx * 13 - 14];
	son_1.nhp[if__ - 1] = inhp[if__ + idx * 13 - 14];
	anois_1.rcnse = son_1.xnynois[if__ - 1];
	son_1.vhigh[if__ - 1] = yvhigh[if__ + idx * 13 - 14];
	son_1.dbu[if__ - 1] = xdbu[if__ + idx * 13 - 14];
	son_1.reliab[if__ - 1] = xreliab[if__ + idx * 13 - 14];
	son_1.sndb[if__ - 1] = xsndb[if__ + idx * 13 - 14];
	son_1.snpr[if__ - 1] = xsnpr[if__ + idx * 13 - 14];
	son_1.snrlw[if__ - 1] = xsnrlw[if__ + idx * 13 - 14];
	son_1.snrup[if__ - 1] = xsnrup[if__ + idx * 13 - 14];
	son_1.sprob[if__ - 1] = xsprob[if__ + idx * 13 - 14];
	son_1.probmp[if__ - 1] = xprobmp[if__ + idx * 13 - 14];
	if (delpow >= 0.f && don_1.gcdkm < 1e4f) {
/* cc      write(*,'(''delpow>0  gcdkm<10000.'')') */
/* .............Use Smoothing From VOA Memo  15 Jan 1991 */
	    *(unsigned char *)&son_1.mdl[if__ - 1] = 'M';
	    disint = (don_1.gcdkm - 7e3f) / 3e3f;
/* cc      write(*,'(''disint='',e15.7,f10.3)') disint,delpow */
	    if (delpow > 375.f) {
		delx = (real)pow_dd(&c_b82, &c_b83);
/*  avoid overflow problem */
	    } else {
		d__1 = (doublereal) (delpow / 10.f);
		delx = (real)pow_dd(&c_b82, &d__1);
	    }
/* cc      write(*,'(''delx='',e15.7)') delx */
	    r__1 = disint * (delx - 1.f) + 1.f;
	    smooth = sspld + (real)r_lg10(&r__1) * 10.f;
	    allmode_1.sigpow[0] = smooth + allmode_1.tllow[0];
	    allmode_1.tloss[0] = (real)pwrdb_(&frq_1.freq) - allmode_1.sigpow[
		    0];
	    allmode_1.sn[0] = allmode_1.sigpow[0] - anois_1.rcnse - 
		    allmode_1.eff[0];
	    allmode_1.fldst[0] = (real)pwrdb_(&frq_1.freq) + 107.2f + (real)
		    r_lg10(&frq_1.freq) * 20.f - allmode_1.tloss[0] - 
		    allmode_1.rgain[0];
	    allmode_1.nmmod = 1;
	    genois_();
	    relbil_(&if__, &frq_1.freq);
	    if (outprt_1.linbot[13] > 0) {
		serprb_(&if__);
	    }
	}
	if ((inform_1.info & 16) > 0) {
	    if (if__ == 1) {
		s_wsfe(&io___66);
		do_fio(&c__1, itf, (ftnlen)1);
		e_wsfe();
	    }
	    s_wsfe(&io___67);
	    e_wsfe();
	    s_wsfe(&io___68);
	    do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
	    do_fio(&c__1, son_1.mdl + (if__ - 1), (ftnlen)1);
	    do_fio(&c__1, (char *)&sspld, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&slpld, (ftnlen)sizeof(real));
	    for (ip = 1; ip <= 2; ++ip) {
		do_fio(&c__1, (char *)&ydbw[if__ + ip * 13 - 14], (ftnlen)
			sizeof(real));
	    }
	    do_fio(&c__1, (char *)&smooth, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&allmode_1.sigpow[0], (ftnlen)sizeof(real));
	    e_wsfe();
	    s_wsfe(&io___70);
	    e_wsfe();
	}
L290:
	;
    }
/* 121PC  ************************************************************ */
    goto L999;
/*     NO LUF FOUND. ,FIND HIGHEST RELIABILITY AND QUIT. */
/*  done */
L300:
    ig = 1;
    ton_1.rel = son_1.reliab[0];
    for (if__ = 2; if__ <= 12; ++if__) {
	if (son_1.reliab[if__ - 1] > ton_1.rel) {
/*  is this really correct or should the */
	    ig = if__;
/*  test be RELIAB(IF).gt.RELIAB(IG) */
	}
/* L160: */
    }
    mufs_1.xluf[time_1.it - 1] = -frq_1.frea[ig - 1];
    frq_1.frea[12] = frq_1.frea[ig - 1];
    goto L999;
/* ******************************************************** */
/*  done */
L165:
    if__ = ifx;
    if (if__ == 1) {
/*  1st frequency is good */
	mufs_1.xluf[time_1.it - 1] = frq_1.freq;
    } else {
/*  NO ITERATION, SELECT THE FREQUENCY COMPLEMENT FIRST */
	flow = frq_1.frea[if__ - 2];
	fhigh = frq_1.frea[if__ - 1];
	rlow = son_1.reliab[if__ - 2];
	rhigh = son_1.reliab[if__ - 1];
	if__ = 13;
/* .....USE LINEAR INTERPOLATION */
	mufs_1.xluf[time_1.it - 1] = flow + (fhigh - flow) * (pluf - rlow) / (
		rhigh - rlow);
    }
    frq_1.frea[12] = mufs_1.xluf[time_1.it - 1];
L999:
    contrl_1.mspec = mspec_temp__;
    return 0;
} /* luffy_ */

