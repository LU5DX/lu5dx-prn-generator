/* ./voacapw/hfmufs.f -- translated by f2c (version 20200916).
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
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    integer idaily[12];
} cdaily_;

#define cdaily_1 cdaily_

struct {
    integer iday;
} cday_;

#define cday_1 cday_

struct {
    char coeff[4];
} ccoeff_;

#define ccoeff_1 ccoeff_

struct {
    integer ntp, idx_tp__[911];
} cciraf_tp__;

#define cciraf_tp__1 cciraf_tp__

struct {
    integer i_s_to_i__;
} c_s_to_i__;

#define c_s_to_i__1 c_s_to_i__

struct {
    integer iarea;
} carea_;

#define carea_1 carea_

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

/* Table of constant values */

static integer c__50 = 50;
static integer c__64 = 64;
static integer c__3 = 3;
static integer c__1 = 1;

/* ###hfmufs.for */
/* Subroutine */ int hfmufs_(char *fileout, ftnlen fileout_len)
{
    /* Format strings */
    static char fmt_21[] = "(\002 Method\002,i3,1x,a3,i4,\002ssn  Freqs=\002"
	    ",11f5.1)";
    static char fmt_22[] = "(\002Method    \002,4i5,11f7.3)";
    static char fmt_1504[] = "(\002 \002,\002*****END OF RUN*****\002,5x,"
	    "\002VOACAP \002,a8)";

    /* System generated locals */
    address a__1[3];
    integer i__1, i__2[3], i__3, i__4;
    char ch__1[193];
    olist o__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen), s_cat(char *,
	     char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_wsfe(cilist *), do_fio(integer 
	    *, char *, ftnlen), i_nint(real *), e_wsfe(void);

    /* Local variables */
    extern /* Subroutine */ int runfreqs_(integer *, real *);
    static integer i__, if__, jt, nch, ifr, ihr, nfr, iur;
    extern /* Subroutine */ int geom_(void);
    static integer meth;
    extern /* Subroutine */ int sang_(void);
    static integer ipfg;
    extern /* Subroutine */ int f2var_(void);
    static integer ionce;
    extern /* Subroutine */ int esind_(void);
    static integer ifreq;
    extern /* Subroutine */ int luffy_(integer *);
    static integer itemp, jtemp, ktemp;
    extern /* Subroutine */ int decred_(void), hfarea_(void), redmap_(real *, 
	    integer *);
    static integer igraph, metneg;
    extern /* Subroutine */ int geotim_(integer *);
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int listin_(void);
    static integer imonth;
    extern /* Subroutine */ int outant_(void), setout_(void), virtim_(void), 
	    timvar_(void), outpar_(void), ionset_(void), oution_(void), 
	    nommuf_(void), curmuf_(void), frqcom_(real *, integer *), setluf_(
	    void), outlin_(void), outtab_(void), outlay_(void), outmuf_(void),
	     outgph_(void), hfciraf_(void);
    static char file_si__[64];
    extern /* Subroutine */ int redaily_(real *, integer *, integer *);
    static integer nch_run__;
    extern /* Subroutine */ int setvars_(void);

    /* Fortran I/O blocks */
    static cilist io___11 = { 0, 6, 0, fmt_21, 0 };
    static cilist io___13 = { 0, 18, 0, fmt_22, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_1504, 0 };


/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* ---- converted from module cversn ---- */
/* jw      logical doesit*1 */
/* jw      logical*4 fexists@ */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* -------------------------------- */

/*     THIS IS THE PROGRAM CONTROL SUBROUTINE */
/*     ITRUN CONTROLS PROGRAM TASK, ITOUT CONTROLS PROGRAM OUTPUT. */

/*  = 1 = S/I calculation */
/*  see if area coverage */
/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
/* 125PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* 125PC      common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* 125PC     +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* 125PC      integer*2 imddl,igdfx,itlos,ihpfx,lNANG */
/* PC      COMMON/MAPS/VMAP(12,6,50,90),PNT(2,3),ILT,ILG,NLAT,NLON,IMAP */
/* ------------------------------------------------------------------------ */
/* .....START OF PROGRAM */
/* .....SET THE LOGICAL UNITS FOR SYSTEM INPUT AND OUTPUT FILES. */
/*     THE USER MUST INCLUDE AN "AUXIN" AND/OR AN "AUXOUT" CARD IF THE */
/* .....AUXILIARY INPUT AND/OR OUTPUT FILES ARE TO BE USED. */
    files_1.lui = files_1.lu5;
    files_1.luo = files_1.lu6;
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
    carea_1.iarea = 0;
    setvars_();
/* .....CREATE PROCEDURE FILE AND CHECK CONTROL CARD NAMES */
/*  set variables that are undefined */
    listin_();
/* .....TERMINATE PROGRAM IF ANY INVALID CONTROL CARD NAMES OCCUR */
    if (metset_1.itrun <= 0) {
	goto L600;
    }
/* .....INPUT AND PROCESS CONTROL CARDS */
/* .....INPUT IS FORMATTED CARD IMAGES (USES DECODE) */
    ionce = 0;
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
    if (carea_1.iarea != 0) {
/*  area coverage */
	if (cciraf_tp__1.ntp == 0) {
/*  real area coverage */
	    switch (hfarea_()) {
		case 1:  goto L999;
	    }
	} else {
	    switch (hfciraf_()) {
		case 1:  goto L999;
	    }
/*  CIRAf zones for S/I analysis */
	}
	return 0;
    }
    if (c_s_to_i__1.i_s_to_i__ != 0) {
/*  S/I calculation, open output file */
	s_copy(file_si__, fileout, (ftnlen)64, (ftnlen)64);
	nch = lcount_(file_si__, &c__64, (ftnlen)64);
	i__1 = nch - 4;
	s_copy(file_si__ + i__1, ".si ", nch - i__1, (ftnlen)4);
	if (ionce == 0) {
	    o__1.oerr = 0;
	    o__1.ounit = 18;
	    o__1.ofnmlen = nch_run__ + 1 + nch;
/* Writing concatenation */
	    i__2[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
	    i__2[1] = 1, a__1[1] = "/";
	    i__2[2] = nch, a__1[2] = file_si__;
	    s_cat(ch__1, a__1, i__2, &c__3, (ftnlen)193);
	    o__1.ofnm = ch__1;
	    o__1.orl = 0;
	    o__1.osta = 0;
	    o__1.oacc = 0;
	    o__1.ofm = 0;
	    o__1.oblnk = 0;
	    f_open(&o__1);
	    al__1.aerr = 0;
	    al__1.aunit = 18;
	    f_rew(&al__1);
	    ionce = 1;
	}
    }
/* ***************************************************************** */
/*          mate MONTHs to SSNs per VOA request May 1993 */
/*          required major changes to DECRED and following loop */
    igraph = 0;
/*  do frel(1-11) */
    if (frq_1.frel[0] < 0.f) {
	igraph = 1;
    }
/*  do frel=2 - 30 MHz */
    for (imonth = 1; imonth <= 12; ++imonth) {
/* jw      call yieldit               !  yield for Windows operations */
/*          check to see if we should abort processing */
/* cc      inquire(file='voacap.abt',exist=doesit) */
/* jw      doesit=fexists@( */
/* jw     +    rundir(1:nch_run)//'\voacap.abt',error_code4) */
/* jw      if(doesit) then      !  file exists, abort area calculations */
/* jw         call erase@(rundir(1:nch_run)//'\voacap.abt', */
/* jw     +               error_code)   !  delete file first */
/* jw         return 1 */
/* jw      end if */
	ssp_1.month = contrl_1.months[imonth - 1];
	if (ssp_1.month == 0) {
	    goto L100;
	}
/*  no more months */
	don_1.ssn = contrl_1.sunsp[imonth - 1];
/* cc      if(igraph.eq.1) write(luo,9) imonth,month,nint(ssn) */
/* cc9     format(' COMMENT   GROUP ',i2,i5.2,i5,'ssn') */
	redmap_(&don_1.ssn, &ssp_1.month);
	cday_1.iday = cdaily_1.idaily[imonth - 1];
	if (cday_1.iday != 0) {
	    redaily_(&don_1.ssn, &ssp_1.month, &cday_1.iday);
	}
	geom_();
/* ******************************************************* */
	nfr = (igraph << 1) + 1;
/*  (1 for non-graphs   3 for graphs) */
	if (igraph == 1 && ion_1.method == 26) {
	    nfr = 1;
	}
	i__1 = nfr;
	for (ifr = 1; ifr <= i__1; ++ifr) {
	    if (igraph == 1) {
		runfreqs_(&ifr, frq_1.frel);
	    }
/*  freqs to run */
	    for (ton_1.nf = 1; ton_1.nf <= 11; ++ton_1.nf) {
		if (frq_1.frel[ton_1.nf - 1] == 0.f) {
		    goto L20;
		}
/* L10: */
	    }
L20:
	    --ton_1.nf;
	    meth = ion_1.method;
	    if (contrl_1.mspec == 121) {
		meth = 30;
	    }
	    if (cquiet_1.iquiet == 0) {
		s_wsfe(&io___11);
		do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
		do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3)
			;
		i__3 = i_nint(&don_1.ssn);
		do_fio(&c__1, (char *)&i__3, (ftnlen)sizeof(integer));
		i__4 = ton_1.nf;
		for (if__ = 1; if__ <= i__4; ++if__) {
		    do_fio(&c__1, (char *)&frq_1.frel[if__ - 1], (ftnlen)
			    sizeof(real));
		}
		e_wsfe();
	    }
	    if (c_s_to_i__1.i_s_to_i__ != 0) {
/*  S/I calculation, write to output file */
		s_wsfe(&io___13);
		do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&ssp_1.month, (ftnlen)sizeof(integer));
		i__3 = i_nint(&don_1.ssn);
		do_fio(&c__1, (char *)&i__3, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&ton_1.nf, (ftnlen)sizeof(integer));
		i__4 = ton_1.nf;
		for (if__ = 1; if__ <= i__4; ++if__) {
		    do_fio(&c__1, (char *)&frq_1.frel[if__ - 1], (ftnlen)
			    sizeof(real));
		}
		e_wsfe();
	    }
/* ***************************************************************** */

/* .....VALID RUN OPTION, BEGIN PROGRAM ANALYSIS */
/* .....REDUCE ANGLE SCAN FOR THIS DISTANCE */
	    sang_();
/* .....PROCESS AND OUTPUT ANTENNA PATTERNS */
	    if (metset_1.itrun == 6) {
		outant_();
		goto L100;
	    }
/* .....SET OUTPUT ARRAYS */
	    setout_();
/* .....SET CONTROL PARAMETER FOR FREQUENCY COMPLEMENTS */
	    ifreq = frq_1.frel[13];
/* D     IF(MSPEC.EQ.125)THEN */
/* c.......Power set to 1 Watt */
/* D       pwr=.001 */
/* D       ISZ=ISZ+1 */
/* D       IF(ISZ.GT.4)THEN */
/* D         ISP=ISP+1 */
/* D         IF(ISP.GT.2)THEN */
/* D           do 128 ISP=1,2 */
/* D           do 128 ISZ=1,4 */
/* D           do 128 IUR=1,24 */
/* D           do 128 IFQN=1,11 */
/* c````````````````````````````````````````````````````````````````````` */
/* D           do 129 IEND=1,2 */
/* D129        lNANG(IEND,IFQN,IUR,ISZ,ISP)=0 */
/* c------------------------------------------------------------------- */
/* D128        NMS(IFQN,IUR,ISZ,ISP)=-1 */
/* D           ISP=1 */
/* D         ENDIF */
/* D         ISZ=1 */
/* D       ENDIF */
/* D     ENDIF */
/* .....BEGIN HOUR LOOP */
	    i__3 = chours_1.nhours;
	    for (ihr = 1; ihr <= i__3; ++ihr) {
/* jw      call yieldit               !  yield for Windows operations */
		jt = chours_1.ihours[ihr - 1];
		iur = jt;
		time_1.jtx = ihr;
/* .....CONVERT UT TO LMT, ETC. */
		geotim_(&jt);
/* .....WANT TO USE LONG TERM COEFFICIENTS */
		if (contrl_1.krun > 2) {
		    goto L140;
		}
/* .....TIME VARIATION OF MAPS */
/* .....UT VARIATION OF CRITICAL FREQUENCIES, F2M(3000) */
		virtim_();
		if (metset_1.itrun <= 0) {
		    goto L600;
		}
		if (contrl_1.krun > 1) {
		    goto L135;
		}
/* .....LMT DEPENDENCY AND E AND F1 PARAMETERS */
		timvar_();
/* .....F2 PARAMETERS (F1 MAY BE CHANGED) */
		f2var_();
/* .....SPORADIC E PARAMETERS */
		if (contrl_1.krun >= 1) {
		    goto L140;
		}
L135:
		esind_();
/* .....USE ITRUN TO CONTROL PROGRAM EXECUTION */
L140:
		if ((i__4 = metset_1.itrun - 2) < 0) {
		    goto L145;
		} else if (i__4 == 0) {
		    goto L150;
		} else {
		    goto L155;
		}
/* .....IONOSPHERIC PARAMETERS ONLY (ITRUN = 1) */
L145:
		outpar_();
		goto L300;
/* .....IONOGRAMS ONLY (ITRUN = 2) */
L150:
		ionset_();
		oution_();
		goto L300;
/* .....MUF BY CLASSICAL NOMOGRAMS ONLY (ITRUN = 3) */
L155:
		ionset_();
		if (metset_1.itrun == 3) {
		    nommuf_();
		    goto L300;
		}
/* .....MUF BY FULL IONOSPHERE, AND FOT CALCULATION (ITRUN = 4) */
		curmuf_();
		if (metset_1.itrun == 4) {
		    goto L300;
		}
/* .....MUF AS A FUNCTION OF K LINES (ITRUN = 5) (NOT YET DEVELOPED) */
		if (metset_1.itrun == 5) {
		    goto L410;
		}
/* .....FULL SYSTEMS PERFORMANCE MODEL (ITRUN = 7) */
		if (metset_1.itrun != 7) {
		    goto L250;
		}
		if (ifreq <= 0) {
/* ............SET FREQUENCY COMPLEMENT */
		    frqcom_(frq_1.frel, &ifreq);
		} else {
		    frq_1.frel[11] = mufs_1.allmuf[time_1.it - 1];
		}
		if (ion_1.method == 22 || ion_1.method == 25 || 
			contrl_1.mspec == 125) {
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
		    if (contrl_1.mspec != 121 && don_1.gcdkm >= 
			    lpath_1.gcdlng) {
			ipfg = 200;
		    }
		    if (meth == 30 && don_1.gcdkm >= lpath_1.gcdlng) {
			ipfg = 200;
		    }
		}
/* cc      if(mspec.eq.121) */
/* cc     +    write(12 ,111) method,meth,npsl,mspec,gcdkm,frel(12) */
/* cc111   format(' method,npsl,mspec,gcdkm,muf=',4i5,f10.1,f10.3) */
		luffy_(&ipfg);
		setluf_();
		goto L300;
/* .....CALCULATE LUF (ITRUN = 8) */
L250:
		if (metset_1.itrun == 8) {
		    ipfg = 300;
		    if (don_1.gcdkm >= lpath_1.gcdlng) {
			ipfg = 400;
		    }
		    luffy_(&ipfg);
		}
/* L260: */
/* .....USE ITOUT TO CONTROL PROGRAM OUTPUT */

L300:
		if (contrl_1.mspec == 125) {
		    goto L400;
		}
		if (metset_1.itout == 7) {
/*  output printed lines dependent on METHOD */
		    outlin_();
		} else if (metset_1.itout == 8) {
/*  output reliabilities */
		    outtab_();
		} else if (metset_1.itout == 10) {
/*  output FOT-MUF-HPF for full ionosphere */
		    outlay_();
		}
L400:
		;
	    }
/* .....END OF THE HOUR LOOP */
L410:
	    if (metset_1.itout == 3) {
		outmuf_();
		goto L450;
	    }
/* .....OUTPUT DIURNAL PRINTER PLOTS */
	    if (metset_1.itout == 4) {
		outgph_();
		goto L450;
	    }
/* .....OUTPUT FOR MUF AS A FUNCTION OF K. */
/* cc      IF(ITRUN.eq.5) CALL OUTKMF */
/* .....OUTPUT ADDITIONAL DIURNAL GRAPHS IF REQUESTED BY "OUTGRAPH" CARD */
L450:
	    if (contrl_1.isout <= 0) {
		goto L500;
	    }
/* .....IGNORE REQUEST IF CURRENT METHOD DID NOT COMPUTE MUFS OR LUFS */
	    if (metset_1.itrun <= 2) {
		goto L500;
	    }
	    if (metset_1.itrun <= 4) {
		goto L459;
	    }
	    if (metset_1.itrun <= 6) {
		goto L500;
	    }
	    if (metset_1.itrun > 8) {
		goto L500;
	    }
/* .....SAVE THE CURRENT METHOD, RUN AND OUTPUT OPTIONS */
L459:
	    itemp = ion_1.method;
	    jtemp = metset_1.itrun;
	    ktemp = metset_1.itout;
	    for (i__ = 1; i__ <= 12; ++i__) {
		ion_1.method = contrl_1.ktout[i__ - 1];
/* .....IGNORE REQUEST IF IT IS FOR OUTPUT ALREADY SUPPLIED */
		if (ion_1.method == itemp) {
		    goto L495;
		}
/* .....IGNORE REQUEST IF AN INVALID METHOD IS SPECIFIED */
		metneg = 0;
		if (ion_1.method < 0) {
		    goto L465;
		} else if (ion_1.method == 0) {
		    goto L495;
		} else {
		    goto L469;
		}
/* .....INTERCHANGE OUTPUT FILES IF METHOD IS NEGATIVE ON "OUTGRAPH" CARD */
L465:
		metneg = 1;
		ion_1.method = -ion_1.method;
		if (files_1.luo == files_1.lu6) {
		    files_1.luo = files_1.lu16;
		} else {
		    files_1.luo = files_1.lu6;
		}
L469:
		if (ion_1.method >= 30) {
		    goto L490;
		}
		metset_1.itout = metset_1.jtout[ion_1.method - 1];
		metset_1.itrun = metset_1.jtrun[ion_1.method - 1];
/* .....IGNORE THE REQUEST IF OUTPUT OPTION OF METHOD SPECIFIED ISN"T 3or4 */
		if (metset_1.itout - 3 != 0) {
		    goto L475;
		} else {
		    goto L480;
		}
L475:
		if (metset_1.itout - 4 != 0) {
		    goto L490;
		} else {
		    goto L485;
		}
/* .....IGNORE REQUEST IF FOR LUF AND LUF HASN"T BEEN COMPUTED OR SET */
/* .....USING FREQUENCY COMPLEMENT AND RELIABLITIES */
L480:
		if (metset_1.itrun - 8 != 0) {
		    goto L484;
		} else {
		    goto L481;
		}
L481:
		if ((i__3 = jtemp - 7) < 0) {
		    goto L490;
		} else if (i__3 == 0) {
		    goto L484;
		} else {
		    goto L482;
		}
L482:
		if (jtemp - 8 != 0) {
		    goto L490;
		} else {
		    goto L484;
		}
L484:
		outmuf_();
		goto L490;
L485:
		if (metset_1.itrun - 8 != 0) {
		    goto L488;
		} else {
		    goto L486;
		}
L486:
		if ((i__3 = jtemp - 7) < 0) {
		    goto L490;
		} else if (i__3 == 0) {
		    goto L488;
		} else {
		    goto L487;
		}
L487:
		if (jtemp - 8 != 0) {
		    goto L490;
		} else {
		    goto L488;
		}
L488:
		outgph_();
/* .....RESTORE ORIGINAL OUTPUT FILES */
L490:
		if (metneg <= 0) {
		    goto L495;
		}
/* L491: */
		if (files_1.luo == files_1.lu6) {
		    files_1.luo = files_1.lu16;
		} else {
		    files_1.luo = files_1.lu6;
		}
L495:
		;
	    }
/* .....RESTORE THE ORIGINAL METHOD, RUN AND OUTPUT OPTIONS */
	    ion_1.method = itemp;
	    metset_1.itrun = jtemp;
	    metset_1.itout = ktemp;
/* .....END OF EXECUTION (RETURN TO READ NEXT INPUT CARD) */
L500:
/* L540: */
	    ;
	}
/* L550: */
    }
    goto L100;
/* .....END OF RUN */
L600:
    io___23.ciunit = files_1.luo;
    s_wsfe(&io___23);
    do_fio(&c__1, cversn_1.versn, (ftnlen)8);
    e_wsfe();
    return 0;
L999:
    return 1;
/*  area coverage  or batch abort */
} /* hfmufs_ */

