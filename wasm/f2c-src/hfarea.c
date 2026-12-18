/* ./voacapw/hfarea.f -- translated by f2c (version 20200916).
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
    integer icancel_batch__;
} ccancel_batch__;

#define ccancel_batch__1 ccancel_batch__

struct {
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    char areach[1];
} careach_;

#define careach_1 careach_

struct {
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[60060]	/* was [30][91][22] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    integer iround;
} cround_;

#define cround_1 cround_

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

static integer c__1 = 1;
static integer c__9 = 9;

/* # hfarea.f */
/* Subroutine */ int hfarea_(void)
{
    /* Initialized data */

    static real d2r = .01745329f;

    /* Format strings */
    static char fmt_21[] = "(20x,\002 Method\002,i3,1x,a3,i3.2,\002ut\002,"
	    "i4,\002ssn  Freqs=\002,f6.2)";
    static char fmt_22[] = "(20x,\002 Method\002,i3,1x,a3,i3.2,\002ut\002,"
	    "i4,\002ssn  max of\002,i3,\002 Freqs\002)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1, r__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), i_nint(real *
	    ), e_wsfe(void), s_wsle(cilist *), do_lio(integer *, integer *, 
	    char *, ftnlen), e_wsle(void);

    /* Local variables */
    static integer i__, jt, ix, iy, iur, meth;
    static real ztaz, dist;
    extern /* Subroutine */ int geom_(void), sang_(void);
    static integer ipfg;
    extern /* Subroutine */ int f2var_(void), esind_(void);
    static integer ifreq;
    extern /* Subroutine */ int luffy_(integer *), dazel0_(real *, real *, 
	    real *, real *, real *, real *), redmap_(real *, integer *), 
	    geotim_(integer *), gridxy_(integer *, integer *, real *, real *),
	     virtim_(void), setout_(void), timvar_(void), ionset_(void), 
	    curmuf_(void), setluf_(void), redaily_(real *, integer *, integer 
	    *), outarea_(integer *, integer *);

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 6, 0, fmt_21, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_22, 0 };
    static cilist io___5 = { 0, 6, 0, "('Area Inverse')", 0 };
    static cilist io___7 = { 0, 6, 0, "(i3, ' rows ')", 0 };
    static cilist io___8 = { 0, 6, 0, "('[', i4)", 0 };
    static cilist io___9 = { 0, 6, 0, "(i4)", 0 };
    static cilist io___10 = { 0, 6, 0, 0, 0 };
    static cilist io___11 = { 0, 6, 0, "(A)", 0 };
    static cilist io___20 = { 0, 6, 0, 0, 0 };


/* ---- converted from module crun_directory ---- */
/* jw      include <windows.ins> */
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
    i__1 = -rgrid_1.nx;
    i__2 = -rgrid_1.ny;
    outarea_(&i__1, &i__2);
/*  output headers */
    meth = ion_1.method;
    if (contrl_1.mspec == 121) {
	meth = 30;
    }
/*  smoothing method */
    if (ton_1.nf == 1) {
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___3);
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
	    s_wsfe(&io___4);
	    do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	    do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	    do_fio(&c__1, (char *)&ion_1.ihro, (ftnlen)sizeof(integer));
	    i__1 = i_nint(&don_1.ssn);
	    do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&ton_1.nf, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
    }
    don_1.tlat = don_1.tlatd * d2r;
    don_1.tlong = don_1.tlongd * d2r;
    don_1.rlat = don_1.rlatd * d2r;
    don_1.rlong = don_1.rlongd * d2r;
    if (*(unsigned char *)careach_1.areach == 'I') {
/*  inverse area coverage */
	don_1.rlat = don_1.tlat;
	don_1.rlong = don_1.tlong;
	don_1.rlatd = don_1.tlatd;
	don_1.rlongd = don_1.tlongd;
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___5);
	    e_wsfe();
	}
    }
/* cc      write(72,'(''Tx, Rx='',4f12.4)') tlatd,tlongd,rlatd,rlongd */
/* ***************************************************************** */
    i__1 = rgrid_1.ny;
    for (iy = 1; iy <= i__1; ++iy) {
/* jw      if(iquiet.eq.0) then */
/* jw         if(iy.eq.1) then */
/* jw            write(alf,'(i3,'' rows['',i2)') ny,iy */
/* jw         else */
/* jw            write(alf,'(i3)') iy */
/* jw         end if */
/* jw         call soua@(alf) */
/* jw         if(mod(iy,20).eq.0) then */
/* jw            call sou@(' ')            !  cause a <new line> */
/* jw            call coua@('        ')    !  space over to line things up */
/* jw         end if */
/* jw       end if */
	if (cquiet_1.iquiet == 0) {
	    if (iy == 1) {
		s_wsfe(&io___7);
		do_fio(&c__1, (char *)&rgrid_1.ny, (ftnlen)sizeof(integer));
		e_wsfe();
/* jw */
		s_wsfe(&io___8);
		do_fio(&c__1, (char *)&iy, (ftnlen)sizeof(integer));
		e_wsfe();
/* jw */
	    } else {
		s_wsfe(&io___9);
		do_fio(&c__1, (char *)&iy, (ftnlen)sizeof(integer));
		e_wsfe();
/* jw */
	    }
	    if (iy % 15 == 0) {
/* jw */
		s_wsle(&io___10);
		do_lio(&c__9, &c__1, " ", (ftnlen)1);
		e_wsle();
/*  cause a <new line> */
		s_wsfe(&io___11);
		do_fio(&c__1, " ", (ftnlen)1);
		e_wsfe();
	    }
	}
/*          check to see if we should abort processing */
/* jw      doesit=fexists@(rundir(1:nch_run)//'\voaarea.abt',error_code4) */
/* jw      if(doesit) then      !  file exists, abort area calculations */
/* jw         call erase@(rundir(1:nch_run)//'\voaarea.abt', error_code)   !  delete file first */
/* jw         call unlink(rundir(1:nch_run)//'\voaarea.abt', error_code)   !  delete file first */
/* jw         return 1 */
/* jw      end if */
	if (ccancel_batch__1.icancel_batch__ != 0) {
	    return 0;
	}
/*  other cancel button picked */
	i__2 = rgrid_1.nx;
	for (ix = 1; ix <= i__2; ++ix) {
/* jw      call yieldit    !  yield for Windows */
	    if (*(unsigned char *)careach_1.areach != 'I') {
/*  normal area coverage */
		gridxy_(&ix, &iy, &don_1.rlongd, &don_1.rlatd);
/* cc         if(iround.ne.0) then */
/* cc            rlongd=roundit(rlongd)   !  round to nearest .01 deg */
/* cc            rlatd=roundit(rlatd)    !  round to nearest .01 deg */
/* cc         end if */
/*  GET LON/LAT of RECEIVER */
		if ((r__1 = don_1.rlatd - don_1.tlatd, abs(r__1)) < .05f && (
			r__2 = don_1.rlongd - don_1.tlongd, abs(r__2)) <= 
			.05f) {
		    don_1.rlongd = don_1.tlongd + .05f;
		    if (don_1.rlongd >= 360.f) {
			don_1.rlongd += -360.f;
		    }
		}
		if (abs(don_1.rlatd) > 89.9f) {
		    don_1.rlongd = 0.f;
		}
/*  at poles, force longitude=0 */
		don_1.rlong = don_1.rlongd * d2r;
		don_1.rlat = don_1.rlatd * d2r;
	    } else {
/*  Inverse Area Coverage */
		gridxy_(&ix, &iy, &don_1.tlongd, &don_1.tlatd);
/*  GET LON/LAT of RECEIVER */
		if ((r__1 = don_1.tlatd - don_1.rlat / d2r, abs(r__1)) < .05f 
			&& (r__2 = don_1.tlongd - don_1.rlong / d2r, abs(r__2)
			) <= .05f) {
		    don_1.tlongd = don_1.rlong / d2r + .05f;
		    if (don_1.tlongd >= 360.f) {
			don_1.tlongd += -360.f;
		    }
		}
		if (abs(don_1.tlatd) > 89.9f) {
		    don_1.tlongd = 0.f;
		}
/*  at poles, force longitude=0 */
		don_1.tlong = don_1.tlongd * d2r;
		don_1.tlat = don_1.tlatd * d2r;
		dazel0_(&don_1.tlatd, &don_1.tlongd, &don_1.rlatd, &
			don_1.rlongd, &ztaz, &dist);
		cantenna_1.beammain[0] = ztaz;
/*  set main beam antenna direction */
	    }
	    for (i__ = 1; i__ <= 24; ++i__) {
/* L10: */
		mufs_1.allmuf[i__ - 1] = -1.f;
	    }
/* cc      NPSL=0            !  shortest path  (get NPSL from CIRCUIT card) */
/* cc      NPSL=1            !  thru antipode */
/* cc      write( *,711) ix,iy,tlong/d2r,tlat/d2r,rlong/d2r,rlat/d2r */
/* cc      write(72,711) ix,iy,tlong/d2r,tlat/d2r,rlong/d2r,rlat/d2r */
/* cc711   format(2i5,4f12.4) */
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
		if (contrl_1.mspec != 121 && don_1.gcdkm > lpath_1.gcdlng) {
		    ipfg = 200;
		}
		if (don_1.gcdkm > lpath_1.gcdlng) {
		    ipfg = 200;
		}
	    }
/* cc      write(luo,111) ix,iy,method,npsl,ipfg,gcdkm,frel(12) */
/* cc111   format(5i5,f10.1,f10.3) */
	    luffy_(&ipfg);
	    setluf_();
	    outarea_(&ix, &iy);
/* ================================================================== */
/* L900: */
	}
    }
/* jw      if(iquiet.eq.0) call sou@(']') */
    if (cquiet_1.iquiet == 0) {
	s_wsle(&io___20);
	do_lio(&c__9, &c__1, "]", (ftnlen)1);
	e_wsle();
    }
/* ****************************************************************** */
/* .....END OF RUN */
/* jw */
    return 0;
} /* hfarea_ */

/* -------------------------------- */
real roundit_(real *x)
{
    /* System generated locals */
    real ret_val;

    /* Local variables */
    static integer ix;

/*  round to nearest .01 deg */
    ix = abs(*x) * 100.f + .5f;
    ret_val = (real) ix / 100.f;
    if (*x < 0.f) {
	ret_val = -ret_val;
    }
    return ret_val;
} /* roundit_ */

