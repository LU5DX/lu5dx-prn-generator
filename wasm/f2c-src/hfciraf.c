/* ./voacapw/hfciraf.f -- translated by f2c (version 20200916).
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
    integer icancel_batch__;
} ccancel_batch__;

#define ccancel_batch__1 ccancel_batch__

struct {
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    integer ntp, idx_tp__[911];
} cciraf_tp__;

#define cciraf_tp__1 cciraf_tp__

struct {
    integer nciraf_tp__;
    real ciraf_lat__[911], ciraf_lon__[911];
    char ciraf[3644];
} cciraf_;

#define cciraf_1 cciraf_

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
    real xeta, xsig, xeps, xnd, xnl, xnh, tex[4];
    integer itant, irant;
    real reta, rsig, reps, rnd, rnl, rnh, rex[4], teff, reff;
    integer kasant[2], itsant, jtsant;
} rtant_;

#define rtant_1 rtant_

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
    integer iproj;
    real plat, plon, xmin, xmax, yymin, ymax;
    integer nx, ny;
} rgrid_;

#define rgrid_1 rgrid_

struct {
    integer idaily[12];
} cdaily_;

#define cdaily_1 cdaily_

struct {
    integer iday;
} cday_;

#define cday_1 cday_

/* Table of constant values */

static integer c__0 = 0;
static integer c__1 = 1;

/* # hfarea.f */
/* Subroutine */ int hfciraf_(void)
{
    /* Format strings */
    static char fmt_21[] = "(20x,\002 Method\002,i3,1x,a3,i3.2,\002ut\002,"
	    "i4,\002ssn  Freqs=\002,f6.2)";
    static char fmt_22[] = "(20x,\002 Method\002,i3,1x,a3,i3.2,\002ut\002,"
	    "i4,\002ssn  max of\002,i3,\002 Freqs\002)";

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), i_nint(real *
	    ), e_wsfe(void);

    /* Local variables */
    extern /* Subroutine */ int outciraf_(integer *, integer *);
    static integer i__, jt, itp, jtp, iur, meth;
    extern /* Subroutine */ int geom_(void), sang_(void);
    static integer ipfg;
    extern /* Subroutine */ int f2var_(void), esind_(void);
    static integer ifreq;
    extern /* Subroutine */ int luffy_(integer *), redmap_(real *, integer *),
	     geotim_(integer *), virtim_(void), timvar_(void), ionset_(void), 
	    setout_(void), curmuf_(void), setluf_(void), redaily_(real *, 
	    integer *, integer *);

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 6, 0, fmt_21, 0 };
    static cilist io___3 = { 0, 6, 0, fmt_22, 0 };


/* jw      include <windows.ins> */
/*  output routine for CIRAF test points */
/* -------------------------------- */

/*     THIS IS THE PROGRAM CONTROL SUBROUTINE */
/*     ITRUN CONTROLS PROGRAM TASK, ITOUT CONTROLS PROGRAM OUTPUT. */

/* D     COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* D     common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* D    +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* D     integer*2 imddl,igdfx,itlos,ihpfx,lNANG */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* jw      logical doesit*1 */
/* jw      logical*4 fexists@ */
/* ------------------------------------------------------------------------ */
/* .....START OF PROGRAM */
/* .....SET THE LOGICAL UNITS FOR SYSTEM INPUT AND OUTPUT FILES. */
/*     THE USER MUST INCLUDE AN "AUXIN" AND/OR AN "AUXOUT" CARD IF THE */
/* .....AUXILIARY INPUT AND/OR OUTPUT FILES ARE TO BE USED. */
    files_1.lui = files_1.lu5;
    files_1.luo = files_1.lu6;
/* *********************************************************************** */
/* jw      nch_run=lcount(rundir,50) */
    ssp_1.month = contrl_1.months[0];
    don_1.ssn = contrl_1.sunsp[0];
    redmap_(&don_1.ssn, &ssp_1.month);
    cday_1.iday = cdaily_1.idaily[0];
/*  day of the month (if used) */
    if (cday_1.iday != 0) {
	redaily_(&don_1.ssn, &ssp_1.month, &cday_1.iday);
    }
    ton_1.nf = 1;
    for (ton_1.nf = 1; ton_1.nf <= 11; ++ton_1.nf) {
	if (frq_1.frel[ton_1.nf - 1] == 0.f) {
	    goto L6;
	}
/* L5: */
    }
L6:
    --ton_1.nf;
    i__1 = -cciraf_tp__1.ntp;
    outciraf_(&i__1, &c__0);
/*  output headers */
    meth = ion_1.method;
    if (contrl_1.mspec == 121) {
	meth = 30;
    }
/*  smoothing method */
    if (ton_1.nf == 1) {
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___2);
	    do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	    do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	    do_fio(&c__1, (char *)&ion_1.ihro, (ftnlen)sizeof(integer));
	    i__1 = i_nint(&don_1.ssn);
	    do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&frq_1.frel[0], (ftnlen)sizeof(real));
	    e_wsfe();
	}
    } else {
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___3);
	    do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	    do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	    do_fio(&c__1, (char *)&ion_1.ihro, (ftnlen)sizeof(integer));
	    i__1 = i_nint(&don_1.ssn);
	    do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&ton_1.nf, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
    }
/* ***************************************************************** */
    i__1 = cciraf_tp__1.ntp;
    for (itp = 1; itp <= i__1; ++itp) {
/*          check to see if we should abort processing */
/* jw      doesit=fexists@(rundir(1:nch_run)//'\voaarea.abt',error_code4) */
/* jw      if(doesit) then      !  file exists, abort area calculations */
/* jw         call erase@(rundir(1:nch_run)//'\voaarea.abt', */
/* jw     +                  error_code)   !  delete file first */
/* jw         return 1 */
/* jw      end if */
/*  loop through CIRAF test points */
	if (ccancel_batch__1.icancel_batch__ != 0) {
	    return 0;
	}
/* jw      call yieldit    !  yield for Windows */
/*  other cancel button picked */
	jtp = cciraf_tp__1.idx_tp__[itp - 1];
/*  get CIRAF test point number */
	don_1.rlongd = cciraf_1.ciraf_lon__[jtp - 1];
	don_1.rlatd = cciraf_1.ciraf_lat__[jtp - 1];
	if ((r__1 = don_1.rlatd - don_1.tlatd, abs(r__1)) < .05f && (r__2 = 
		don_1.rlongd - don_1.tlongd, abs(r__2)) <= .05f) {
	    don_1.rlongd = don_1.tlongd + .05f;
	}
	for (i__ = 1; i__ <= 24; ++i__) {
/* L10: */
	    mufs_1.allmuf[i__ - 1] = -1.f;
	}
/* cc      NPSL=0            !  shortest path  (get NPSL from CIRCUIT card) */
/* cc      NPSL=1            !  thru antipode */
/* ================================================================== */
	geom_();
	sang_();
/* .....SET OUTPUT ARRAYS */
/*  reduce angle scan for this distance */
	setout_();
/* .....SET CONTROL PARAMETER FOR FREQUENCY COMPLEMENTS */
	ifreq = 1;
/* .....BEGIN HOUR LOOP */
	jt = ion_1.ihro;
	iur = jt;
	time_1.jtx = jt;
	geotim_(&jt);
/* .....WANT TO USE LONG TERM COEFFICIENTS */
/* .....TIME VARIATION OF MAPS */
/*  convert UT to LMT, etc */
	virtim_();
/*  UT variation of critical frequencies, F2M(3000) */
	timvar_();
/*  LMT dependency and E and F1 parameters */
	f2var_();
/*  F2 parameters (F1 may be changed) */
	esind_();
/*  Sporatic E parameters */
	ionset_();
	curmuf_();
/*  MUF by full ionosphere, and FOT calculation */
	frq_1.frel[11] = mufs_1.allmuf[time_1.it - 1];
	if (ion_1.method == 22 || ion_1.method == 25 || contrl_1.mspec == 125)
		 {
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
/* cc      write(luo,111) ix,iy,method,npsl,ipfg,gcdkm,frel(12) */
/* cc111   format(5i5,f10.1,f10.3) */
	luffy_(&ipfg);
	setluf_();
	outciraf_(&itp, &jtp);
/* ================================================================== */
/* L900: */
    }
/* ****************************************************************** */
/* .....END OF RUN */
    return 0;
} /* hfciraf_ */

