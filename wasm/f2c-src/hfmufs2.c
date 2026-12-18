/* ./voacapw/hfmufs2.f -- translated by f2c (version 20200916).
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
    char versn[8];
} cversn_;

#define cversn_1 cversn_

struct {
    integer idistance, ndistance, ihr;
} cdistance_;

#define cdistance_1 cdistance_

struct {
    integer ntime;
} ctime_;

#define ctime_1 ctime_

struct {
    integer nfreqs;
} cnfreqs_;

#define cnfreqs_1 cnfreqs_

struct {
    integer idaily[12];
} cdaily_;

#define cdaily_1 cdaily_

struct {
    integer iday;
} cday_;

#define cday_1 cday_

struct {
    integer nhours, ihours[24];
} chours_;

#define chours_1 chours_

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
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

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
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

struct {
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

/* Table of constant values */

static integer c__50 = 50;
static integer c__1 = 1;

/* ###hfmufs2.for */
/* Subroutine */ int hfmufs2_(char *fileout, ftnlen fileout_len)
{
    /* Format strings */
    static char fmt_21[] = "(\002 Method\002,2i4,1x,a3,i4,\002ssn  Freqs="
	    "\002,11f5.1)";
    static char fmt_103[] = "(\002 24 MODE  MUF   FOT   ANGLE DELAY VHITE MU"
	    "FdayLOSS  \002,\002DBU   SDBW  NDBW  SNR   RPWRG REL   MPROB SPR"
	    "B  \002,\002SIGLW SIGUP SNRLW SNRUP TGAIN RGAIN SNRxx DBM   \002)"
	    ;
    static char fmt_1504[] = "(\002 \002,\002*****END OF RUN*****\002,5x,"
	    "\002VOACAP \002,a8)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1, r__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), i_nint(real *
	    ), e_wsfe(void);

    /* Local variables */
    static integer i__;
    static real rlat_dist__, rlon_dist__;
    static integer if__, jt, iur;
    extern /* Subroutine */ int geom_(void);
    static integer meth;
    extern /* Subroutine */ int sang_(void);
    static integer ipfg;
    extern /* Subroutine */ int f2var_(void), esind_(void);
    static integer ifreq;
    extern /* Subroutine */ int luffy_(integer *), decred_(void), redmap_(
	    real *, integer *), geotim_(integer *);
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int listin_(void), virtim_(void), setout_(void), 
	    distxy_(integer *, integer *, real *, real *, real *, real *, 
	    integer *, real *, real *), timvar_(void), ionset_(void), curmuf_(
	    void), frqcom_(real *, integer *), setluf_(void), outlin_(void), 
	    redaily_(real *, integer *, integer *);
    static integer nch_run__;
    static real tlongdx;
    extern /* Subroutine */ int setvars_(void);

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 6, 0, fmt_21, 0 };
    static cilist io___6 = { 0, 48, 0, "(i5,' distances')", 0 };
    static cilist io___7 = { 0, 48, 0, "(i2,11f7.3)", 0 };
    static cilist io___8 = { 0, 48, 0, "(25i3)", 0 };
    static cilist io___9 = { 0, 48, 0, fmt_103, 0 };
    static cilist io___10 = { 0, 6, 0, "(' Calculating Distance plot')", 0 };
    static cilist io___11 = { 0, 6, 0, "(a)", 0 };
    static cilist io___12 = { 0, 48, 0, "(i2,11f7.3)", 0 };
    static cilist io___13 = { 0, 48, 0, fmt_103, 0 };
    static cilist io___14 = { 0, 6, 0, "(' Calculating Time plot')", 0 };
    static cilist io___15 = { 0, 6, 0, "(a)", 0 };
    static cilist io___19 = { 0, 6, 0, "(i3)", 0 };
    static cilist io___24 = { 0, 6, 0, "(a)", 0 };
    static cilist io___25 = { 0, 0, 0, fmt_1504, 0 };


/* ---- converted from module crun_directory ---- */
/*  for vs DISTANCE & vs TIME plots */
/* ---- converted from module cversn ---- */
/* TODO Do we need fileout any more? */
/*  plot vs distance */
/*  plot vs time */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* -------------------------------- */

/*     THIS IS THE PROGRAM CONTROL SUBROUTINE */
/*     ITRUN CONTROLS PROGRAM TASK, ITOUT CONTROLS PROGRAM OUTPUT. */

/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
/* ------------------------------------------------------------------------ */
/* .....START OF PROGRAM */
/* .....SET THE LOGICAL UNITS FOR SYSTEM INPUT AND OUTPUT FILES. */
/*     THE USER MUST INCLUDE AN "AUXIN" AND/OR AN "AUXOUT" CARD IF THE */
/* .....AUXILIARY INPUT AND/OR OUTPUT FILES ARE TO BE USED. */
    files_1.lui = files_1.lu5;
    files_1.luo = files_1.lu6;
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
    setvars_();
/*  set variables that are undefined */
    listin_();
/* .....TERMINATE PROGRAM IF ANY INVALID CONTROL CARD NAMES OCCUR */
/*  create procedure file & check control card names */
    if (metset_1.itrun <= 0) {
	goto L600;
    }
/* .....INPUT AND PROCESS CONTROL CARDS */
/* .....INPUT IS FORMATTED CARD IMAGES (USES DECODE) */
    for (i__ = 1; i__ <= 12; ++i__) {
/* L95: */
	cdaily_1.idaily[i__ - 1] = 0;
    }
L100:
    decred_();
/* .....RETURN IF RUN OPTION IS .LE. 0 */
    if (metset_1.itrun <= 0) {
	goto L600;
    }
/* ***************************************************************** */
    ssp_1.month = contrl_1.months[0];
/*  only use 1st month/SSN */
    don_1.ssn = contrl_1.sunsp[0];
    redmap_(&don_1.ssn, &ssp_1.month);
    cday_1.iday = cdaily_1.idaily[0];
    if (cday_1.iday != 0) {
	redaily_(&don_1.ssn, &ssp_1.month, &cday_1.iday);
    }
    geom_();
/* ******************************************************* */
    for (cnfreqs_1.nfreqs = 1; cnfreqs_1.nfreqs <= 11; ++cnfreqs_1.nfreqs) {
	if (frq_1.frel[cnfreqs_1.nfreqs - 1] == 0.f) {
	    goto L20;
	}
/* L10: */
    }
L20:
    --cnfreqs_1.nfreqs;
    meth = ion_1.method;
    if (contrl_1.mspec == 121) {
	meth = 30;
    }
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___4);
	do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&contrl_1.mspec, (ftnlen)sizeof(integer));
	do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	i__1 = i_nint(&don_1.ssn);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	i__2 = cnfreqs_1.nfreqs;
	for (if__ = 1; if__ <= i__2; ++if__) {
	    do_fio(&c__1, (char *)&frq_1.frel[if__ - 1], (ftnlen)sizeof(real))
		    ;
	}
	e_wsfe();
    }
/* ***************************************************************** */
    if (cdistance_1.ndistance != 1) {
/*  plots vs DISTANCE */
	s_wsfe(&io___6);
	do_fio(&c__1, (char *)&cdistance_1.ndistance, (ftnlen)sizeof(integer))
		;
	e_wsfe();
	s_wsfe(&io___7);
	do_fio(&c__1, (char *)&cnfreqs_1.nfreqs, (ftnlen)sizeof(integer));
	i__1 = cnfreqs_1.nfreqs;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    do_fio(&c__1, (char *)&frq_1.frel[i__ - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
	s_wsfe(&io___8);
	do_fio(&c__1, (char *)&chours_1.nhours, (ftnlen)sizeof(integer));
	i__1 = chours_1.nhours;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    do_fio(&c__1, (char *)&chours_1.ihours[i__ - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsfe();
	s_wsfe(&io___9);
	e_wsfe();
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___10);
	    e_wsfe();
	    s_wsfe(&io___11);
	    do_fio(&c__1, " UT[", (ftnlen)4);
	    e_wsfe();
	}
    }
    if (ctime_1.ntime != 0) {
/*  plots vs TIME */
	s_wsfe(&io___12);
	do_fio(&c__1, (char *)&cnfreqs_1.nfreqs, (ftnlen)sizeof(integer));
	i__1 = cnfreqs_1.nfreqs;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    do_fio(&c__1, (char *)&frq_1.frel[i__ - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
	s_wsfe(&io___13);
	e_wsfe();
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___14);
	    e_wsfe();
	    s_wsfe(&io___15);
	    do_fio(&c__1, " UT[", (ftnlen)4);
	    e_wsfe();
	}
    }
    rlat_dist__ = don_1.rlat;
    rlon_dist__ = don_1.rlong;
    i__1 = chours_1.nhours;
    for (cdistance_1.ihr = 1; cdistance_1.ihr <= i__1; ++cdistance_1.ihr) {
/*  put hour as outside loop */
	jt = chours_1.ihours[cdistance_1.ihr - 1];
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___19);
	    do_fio(&c__1, (char *)&jt, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
	i__2 = cdistance_1.ndistance;
	for (cdistance_1.idistance = 1; cdistance_1.idistance <= i__2; 
		++cdistance_1.idistance) {
	    if (cdistance_1.idistance == 1) {
		don_1.rlatd = rlat_dist__ / con_1.d2r;
		don_1.rlongd = rlon_dist__ / con_1.d2r;
	    } else {
		distxy_(&cdistance_1.idistance, &cdistance_1.ndistance, &
			don_1.tlat, &don_1.tlong, &rlat_dist__, &rlon_dist__, 
			&ion_1.npsl, &don_1.rlatd, &don_1.rlongd);
		tlongdx = don_1.tlongd;
		if (tlongdx < 0.f) {
		    tlongdx += 360.f;
		}
/*  between 0 & 360 */
		if ((r__1 = don_1.rlatd - don_1.tlatd, abs(r__1)) < .02f && (
			r__2 = don_1.rlongd - tlongdx, abs(r__2)) <= .02f) {
/*  Tx & Rx cannot be same point */
		    don_1.rlongd = tlongdx + .02f;
		    if (don_1.rlongd >= 360.f) {
			don_1.rlongd += -360.f;
		    }
		}
		don_1.rlong = don_1.rlongd * con_1.d2r;
		don_1.rlat = don_1.rlatd * con_1.d2r;
		if (abs(don_1.rlatd) > 89.9f) {
		    don_1.rlong = 0.f;
		}
/*  at poles, force long=0 */
	    }
	    if (cdistance_1.ndistance == 1) {
		if (cdistance_1.ihr == 1) {
		    geom_();
		    sang_();
		    setout_();
		}
	    } else {
		geom_();
		sang_();
		setout_();
	    }
/* ***************************************************************** */
	    ifreq = frq_1.frel[13];
/* jw      call yieldit               !  yield for Windows operations */
/*  set control parameter for frequency complements */
	    iur = jt;
	    time_1.jtx = cdistance_1.ihr;
	    geotim_(&jt);
/* .....WANT TO USE LONG TERM COEFFICIENTS */
/* .....TIME VARIATION OF MAPS */
/*  convert UT to LMT, etc. */
	    virtim_();
/*  UT VARIATION OF CRITICAL FREQUENCIES, F2M(3000) */
	    timvar_();
/*  LMT dependency & E & F1 parameters */
	    f2var_();
/*  F2 parameters (F1 may be changed) */
	    esind_();
/*  Sporadic E parameters */
	    ionset_();
/* .....MUF BY FULL IONOSPHERE, AND FOT CALCULATION (ITRUN = 4) */
	    curmuf_();
/* .....FULL SYSTEMS PERFORMANCE MODEL (ITRUN = 7) */
	    if (ifreq <= 0) {
/* ............SET FREQUENCY COMPLEMENT */
		frqcom_(frq_1.frel, &ifreq);
	    } else {
		frq_1.frel[11] = mufs_1.allmuf[time_1.it - 1];
	    }
	    if (ion_1.method == 22 || ion_1.method == 25 || contrl_1.mspec == 
		    125) {
/* .......FORCE SHORT PATH MODEL */
		ipfg = 100;
	    } else if (ion_1.method == 21) {
		if (contrl_1.mspec == 121) {
/* .........SET FOR SHORT PATH AND USE LONGPATH/SHORTPATH SMOOTHING */
		    ipfg = 100;
		} else {
/* .........FORCE LONG PATH MODEL */
		    ipfg = 200;
		}
	    } else {
/* .......FORCE LONG PATH MODEL IF PATH LENGTH .GT. SPECIFIED LIMIT */
		ipfg = 100;
		if (contrl_1.mspec != 121 && don_1.gcdkm >= lpath_1.gcdlng) {
		    ipfg = 200;
		}
	    }
	    if (meth == 30 && don_1.gcdkm >= lpath_1.gcdlng) {
		ipfg = 200;
	    }
	    if (don_1.gcdkm >= lpath_1.gcdlng) {
		ipfg = 200;
	    }
/* cc      IF(GCDKM.GE.GCDLNG) mspec=0 */
	    if (meth == 21) {
		ipfg = 200;
	    }
/*  forced long path */
	    if (meth == 22) {
		ipfg = 100;
	    }
/* cc      write(* ,111) method,meth,mspec,npsl,ipfg,gcdkm,frel(12) */
/* cc111   format(' method,meth,mspec,npsl,gcdkm,muf=',5i5,f10.1,f10.3) */
/*  forced short path */
	    luffy_(&ipfg);
	    setluf_();

	    outlin_();
/* L400: */
	}
/*  end of DISTANCE loop */
/* L405: */
    }
/*  end of   HOUR   loop */
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___24);
	do_fio(&c__1, " ]", (ftnlen)2);
	e_wsfe();
    }
/* Close the progress display and newline */
    ion_1.method = meth;
/*  reset METHOD */
    goto L100;
/* .....END OF RUN */
L600:
/* cc      write(*,601) meth,method,mspec,gcdkm,gcdlng */
/* cc601   format('601=',3i5,2f10.2) */
    io___25.ciunit = files_1.luo;
    s_wsfe(&io___25);
    do_fio(&c__1, cversn_1.versn, (ftnlen)8);
    e_wsfe();
    return 0;
} /* hfmufs2_ */

