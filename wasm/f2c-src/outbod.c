/* ./voacapw/outbod.f -- translated by f2c (version 20200916).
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
    integer idistance, ndistance, ihr;
} cdistance_;

#define cdistance_1 cdistance_

struct {
    integer ntime;
} ctime_;

#define ctime_1 ctime_

struct {
    integer i_s_to_i__;
} c_s_to_i__;

#define c_s_to_i__1 c_s_to_i__

struct {
    integer iharris;
} charris_;

#define charris_1 charris_

struct {
    real snxx[13];
} sncom_;

#define sncom_1 sncom_

struct {
    real gaint[13], gainr[13];
} cgains_;

#define cgains_1 cgains_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real du_nois__[13], dl_nois__[13];
} dudl_nois__;

#define dudl_nois__1 dudl_nois__

union {
    struct {
	char kline[156];
    } _1;
    struct {
	integer kline[26];
    } _2;
} outfmt_;

#define outfmt_1 (outfmt_._1)
#define outfmt_2 (outfmt_._2)

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    integer nfreqs;
} cnfreqs_;

#define cnfreqs_1 cnfreqs_

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;
static integer c__23 = 23;
static integer c__3 = 3;
static integer c__4 = 4;
static integer c__5 = 5;
static integer c__6 = 6;
static integer c__7 = 7;
static integer c__8 = 8;
static integer c__9 = 9;
static integer c__10 = 10;
static integer c__11 = 11;
static integer c__12 = 12;
static integer c__13 = 13;
static integer c__14 = 14;
static integer c__15 = 15;
static integer c__16 = 16;
static integer c__17 = 17;
static integer c__24 = 24;
static integer c__18 = 18;
static integer c__25 = 25;
static integer c__19 = 19;
static integer c__20 = 20;
static integer c__21 = 21;
static integer c__22 = 22;

/* # outbod.f */
/* Subroutine */ int outbod_(void)
{
    /* Initialized data */

    static integer nd = 11;

    /* Format strings */
    static char fmt_1502[] = "(/,\002 \002,1x,f4.1,12f5.1,\002 FREQ\002,4x,3"
	    "(f4.1,1x))";
    static char fmt_226[] = "(\002(6x,\002,i2,\002(1x,i2,a2),\002,i2,\002(1x"
	    ",a4),1x,a6)\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void),
	     s_wsfi(icilist *), e_wsfi(void);

    /* Local variables */
    static integer i__, iq, ifq, lin;
    static char jfmt[40], slmdl[9];
    static integer ifreq;
    extern /* Subroutine */ int out_si__(void), outbod2_(integer *, char *, 
	    ftnlen), outbod3_(void), outbod4_(void);

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 0, 0, fmt_1502, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_1502, 0 };
    static icilist io___9 = { 0, jfmt, 0, fmt_226, 40, 1 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE VARIABLES SET IN SUBROUTINE SETOUT */
/*     DEPENDENT ON METHOD BUT THE USER MAY SPECIFY HIS OWN CHOICE OF */
/*     VARIABLES TO OUTPUT BY INCLUDING A "BOTLINES" CONTROL CARD AND */
/*     RUNNING METHOD 23.  THE ROUTINE USES A VECTORED FORMAT SCHEME AND */
/*     CALLS SUBROUTINES FIXLIN AND FLOLIN TO OUTPUT THE LINE */

/*  plot vs distance */
/*  plot vs time */
/*  = 1 = S/I calculation */
/*  =1=harris99.exe exists */
/* .....THIS PROGRAM WILL WRITE 2 PLUS LINBOT(26) LINES. IT IS */
/*     ASSUMED THAT THE LINE COUNT WAS CHECKED BY THE CALLING PROGRAM. */
    ifreq = 1;
    if (cdistance_1.ndistance != 1) {
	outbod3_();
/*  output for Plots vs DISTANCE */
	return 0;
    }
    if (ctime_1.ntime != 0) {
	outbod4_();
/*  output for Plots vs TIME */
	return 0;
    }
/* cc      IF(LINES.gt.LINTOP(15)) go to 200 */
/* cc      if(MSPEC.eq.121)then */
/* cc        WRITE(LUO,1501) */
/* cc 1501 FORMAT(/,' ',3X,'UT  MUF ',5x,'***MODEL  S=Short path  L=LONG Pa', */
/* cc     +'th  M=Smoothed(VOA)') */
/* cc      else */
/* cc        WRITE(LUO,1500) */
/* cc 1500 FORMAT(/,' ',3X,'UT  MUF ') */
/* cc      ENDIF */
/* cc      LINES=LINES+2 */
/* L200: */
    if (contrl_1.mspec != 121) {
	s_copy(slmdl, "         ", (ftnlen)9, (ftnlen)9);
    } else {
	if (*(unsigned char *)&son_1.mdl[12] == 'S') {
	    s_copy(slmdl, "/SP-Model", (ftnlen)9, (ftnlen)9);
	} else if (*(unsigned char *)&son_1.mdl[12] == 'L') {
	    s_copy(slmdl, "/LP-Model", (ftnlen)9, (ftnlen)9);
	} else {
	    s_copy(slmdl, "/Model***", (ftnlen)9, (ftnlen)9);
	}
    }
/* cc      WRITE(LUO,1502)GMT,ALLMUF(IT),MDL(12),(FREL(IQ),MDL(IQ),IQ=1,ND), */
/* cc     +slmdl */
/* cc 1502 FORMAT(/,' ',1X,F4.1,1X,12(F4.1,A1),'FREQ',a9) */
/* cc       changes made at VOA request 9/8/95 */
/* c      WRITE(LUO,1502)GMT,ALLMUF(IT),(FREL(IQ),IQ=1,ND) */
/* c 1502 FORMAT(/,' ',1X,F4.1,12F5.1,' FREQ') */
/* *****Begin HARRIS RF Mod by CJK 8/1/96************************************ */
    if (charris_1.iharris == 0) {
	io___4.ciunit = files_1.luo;
	s_wsfe(&io___4);
	do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.allmuf[time_1.it - 1], (ftnlen)sizeof(
		real));
	i__1 = nd;
	for (iq = 1; iq <= i__1; ++iq) {
	    do_fio(&c__1, (char *)&frq_1.frel[iq - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
/* 1502  FORMAT(/,' ',1X,F4.1,12F5.1,' FREQ') */
    } else {
	io___6.ciunit = files_1.luo;
	s_wsfe(&io___6);
	do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.allmuf[time_1.it - 1], (ftnlen)sizeof(
		real));
	i__1 = nd;
	for (iq = 1; iq <= i__1; ++iq) {
	    do_fio(&c__1, (char *)&frq_1.frel[iq - 1], (ftnlen)sizeof(real));
	}
	do_fio(&c__1, (char *)&time_1.xlmt[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&mufs_1.fot[time_1.it - 1], (ftnlen)sizeof(real)
		);
	do_fio(&c__1, (char *)&mufs_1.xluf[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
    }
/* *****End HARRIS RF Mod**************************************************** */
    if (mufs_1.allmuf[time_1.it - 1] > 30.f) {
/*  no antenna support */
	son_1.nhp[11] = 0;
	s_copy(alpha_1.mode + 22, "NA", (ftnlen)2, (ftnlen)2);
	s_copy(alpha_1.moder + 22, "NA", (ftnlen)2, (ftnlen)2);
	son_1.angle[11] = 99.9f;
	son_1.delay[11] = 99.9f;
	son_1.vhigh[11] = 1e3f;
	son_1.dblos[11] = 1e3f;
	son_1.dbu[11] = -999.f;
	son_1.dbw[11] = -999.f;
	son_1.sndb[11] = -999.f;
	son_1.snpr[11] = -999.f;
	son_1.reliab[11] = 0.f;
	son_1.probmp[11] = 0.f;
	son_1.sprob[11] = 0.f;
	sncom_1.snxx[11] = -999.f;
    }
    i__1 = nd;
    for (ifq = 2; ifq <= i__1; ++ifq) {
	if (frq_1.frel[ifq - 1] > 0.f) {
	    ifreq = ifq;
	}
/* L210: */
    }
    contrl_1.jfreq = -1;
    i__1 = ifreq;
    for (ifq = 1; ifq <= i__1; ++ifq) {
	if (son_1.nhp[ifq - 1] > 0) {
	    contrl_1.jfreq = ifq;
	}
/* L225: */
    }
/* Computing MIN */
    i__1 = nd + 1;
    contrl_1.jfreq = min(i__1,contrl_1.jfreq);
    if (contrl_1.jfreq <= 0) {
/*  write all dashes */
	outprt_1.lines += 3;
	return 0;
    }
    if (contrl_1.jfreq >= nd) {
/*  write no dashes */
	s_copy(jfmt, "(6x,12(1x,i2,a2),1x,a6)", (ftnlen)40, (ftnlen)23);
	contrl_1.jdash = -1;
    } else {
/*  write some dashes */
	contrl_1.jdash = nd - contrl_1.jfreq;
	s_wsfi(&io___9);
	i__1 = contrl_1.jfreq + 1;
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&contrl_1.jdash, (ftnlen)sizeof(integer));
	e_wsfi();
    }
    if (ion_1.method == 23 || outprt_1.linbyp != 0) {
/*  output controlled by BOTLINES */
	outprt_1.linbot[25] = 0;
	for (i__ = 1; i__ <= 14; ++i__) {
	    lin = outprt_1.linbd[i__ - 1];
	    if (lin > 0) {
		outbod2_(&lin, jfmt, (ftnlen)40);
		++outprt_1.linbot[25];
	    }
/* L510: */
	}
    } else {
	for (lin = 1; lin <= 22; ++lin) {
/*  output in order on OUTLINES card */
	    if (outprt_1.linbot[lin - 1] > 0) {
		outbod2_(&lin, jfmt, (ftnlen)40);
	    }
/*  output this parameter */
/* L500: */
	}
    }
    outprt_1.lines = outprt_1.lines + outprt_1.linbot[25] + 2;
    if (c_s_to_i__1.i_s_to_i__ != 0) {
	out_si__();
    }
/*  = 1 = S/I calculation */
    return 0;
} /* outbod_ */

/* -------------------------------- */
/* # outbod2.f */
/* Subroutine */ int outbod2_(integer *lin, char *jfmt, ftnlen jfmt_len)
{
    /* Initialized data */

    static char ndash[4] = "  - ";
    static integer imuf = 12;

    /* System generated locals */
    integer i__1, i__2;
    real r__1;
    cilist ci__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    double r_nint(real *);

    /* Local variables */
    static integer id, ii, ifq, itmp[13];
    extern /* Subroutine */ int flolin_(char *, integer *, real *, integer *, 
	    ftnlen), fixlin_(char *, integer *, integer *, ftnlen);

/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE VARIABLES SET IN SUBROUTINE SETOUT */
/*     DEPENDENT ON METHOD BUT THE USER MAY SPECIFY HIS OWN CHOICE OF */
/*     VARIABLES TO OUTPUT BY INCLUDING A "BOTLINES" CONTROL CARD AND */
/*     RUNNING METHOD 23.  THE ROUTINE USES A VECTORED FORMAT SCHEME AND */
/*     CALLS SUBROUTINES FIXLIN AND FLOLIN TO OUTPUT THE LINE */

/*  = 1 = S/I calculation */
/* .....THIS PROGRAM WILL WRITE 2 PLUS LINBOT(26) LINES. IT IS */
/*     ASSUMED THAT THE LINE COUNT WAS CHECKED BY THE CALLING PROGRAM. */
    switch (*lin) {
	case 1:  goto L1;
	case 2:  goto L2;
	case 3:  goto L3;
	case 4:  goto L4;
	case 5:  goto L5;
	case 6:  goto L6;
	case 7:  goto L7;
	case 8:  goto L8;
	case 9:  goto L9;
	case 10:  goto L10;
	case 11:  goto L11;
	case 12:  goto L12;
	case 13:  goto L13;
	case 14:  goto L14;
	case 15:  goto L15;
	case 16:  goto L16;
	case 17:  goto L17;
	case 18:  goto L18;
	case 19:  goto L19;
	case 20:  goto L20;
	case 21:  goto L21;
	case 22:  goto L22;
    }
L1:
/*  MODE */
    if (contrl_1.jlong < 0) {
/*  short path */
	s_copy(jfmt + 7, "1x,i2,a2", (ftnlen)8, (ftnlen)8);
	ci__1.cierr = 0;
	ci__1.ciunit = files_1.luo;
	ci__1.cifmt = jfmt;
	s_wsfe(&ci__1);
	do_fio(&c__1, (char *)&son_1.nhp[imuf - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, alpha_1.mode + (imuf - 1 << 1), (ftnlen)2);
	i__1 = contrl_1.jfreq;
	for (ifq = 1; ifq <= i__1; ++ifq) {
	    do_fio(&c__1, (char *)&son_1.nhp[ifq - 1], (ftnlen)sizeof(integer)
		    );
	    do_fio(&c__1, alpha_1.mode + (ifq - 1 << 1), (ftnlen)2);
	}
	i__2 = contrl_1.jdash;
	for (id = 1; id <= i__2; ++id) {
	    do_fio(&c__1, ndash, (ftnlen)4);
	}
	do_fio(&c__1, outfmt_1.kline, (ftnlen)6);
	e_wsfe();
    } else {
/*  long path */
	s_copy(jfmt + 7, "1x,a2,a2", (ftnlen)8, (ftnlen)8);
	ci__1.cierr = 0;
	ci__1.ciunit = files_1.luo;
	ci__1.cifmt = jfmt;
	s_wsfe(&ci__1);
	do_fio(&c__1, alpha_1.mode + (imuf - 1 << 1), (ftnlen)2);
	do_fio(&c__1, alpha_1.moder + (imuf - 1 << 1), (ftnlen)2);
	i__1 = contrl_1.jfreq;
	for (ifq = 1; ifq <= i__1; ++ifq) {
	    do_fio(&c__1, alpha_1.mode + (ifq - 1 << 1), (ftnlen)2);
	    do_fio(&c__1, alpha_1.moder + (ifq - 1 << 1), (ftnlen)2);
	}
	i__2 = contrl_1.jdash;
	for (id = 1; id <= i__2; ++id) {
	    do_fio(&c__1, ndash, (ftnlen)4);
	}
	do_fio(&c__1, outfmt_1.kline, (ftnlen)6);
	e_wsfe();
    }
    goto L500;
L2:
    flolin_(jfmt, &c__1, son_1.angle, &c__2, jfmt_len);
/*  ANGLE */
    if (contrl_1.jlong > 0) {
	flolin_(jfmt, &c__1, son_1.angler, &c__23, jfmt_len);
    }
/*  long path ANGLE */
    goto L500;
L3:
    flolin_(jfmt, &c__1, son_1.delay, &c__3, jfmt_len);
/*  DELAY */
    goto L500;
L4:
    for (ii = 1; ii <= 13; ++ii) {
/*  V HITE */
/* L104: */
	itmp[ii - 1] = (real)r_nint(&son_1.vhigh[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__4, jfmt_len);
    goto L500;
L5:
    flolin_(jfmt, &c__2, son_1.cprob, &c__5, jfmt_len);
/* cc      write(luo,'(''cprob='',13f8.5)') (cprob(ii),ii=1,jfreq) */
/*  F DAYS */
    goto L500;
L6:
    for (ii = 1; ii <= 13; ++ii) {
/*  LOSS */
/* L106: */
	itmp[ii - 1] = (real)r_nint(&son_1.dblos[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__6, jfmt_len);
    goto L500;
L7:
    for (ii = 1; ii <= 13; ++ii) {
/*  dBu */
/* L107: */
	itmp[ii - 1] = (real)r_nint(&son_1.dbu[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__7, jfmt_len);
    goto L500;
L8:
    for (ii = 1; ii <= 13; ++ii) {
/*  S dBw */
/* L108: */
	itmp[ii - 1] = (real)r_nint(&son_1.dbw[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__8, jfmt_len);
    goto L500;
L9:
    for (ii = 1; ii <= 13; ++ii) {
/*  N dBw */
/* L109: */
	r__1 = son_1.xnynois[ii - 1] + son_1.rneff[ii - 1];
	itmp[ii - 1] = (real)r_nint(&r__1);
    }
    fixlin_(jfmt, itmp, &c__9, jfmt_len);
    goto L500;
L10:
    for (ii = 1; ii <= 13; ++ii) {
/*  SNR median */
/* L110: */
	itmp[ii - 1] = (real)r_nint(&son_1.sndb[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__10, jfmt_len);
    goto L500;
L11:
    for (ii = 1; ii <= 13; ++ii) {
/*  RPWRG */
/* L111: */
	itmp[ii - 1] = (real)r_nint(&son_1.snpr[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__11, jfmt_len);
    goto L500;
L12:
    flolin_(jfmt, &c__2, son_1.reliab, &c__12, jfmt_len);
/*  REL */
    goto L500;
L13:
    flolin_(jfmt, &c__2, son_1.probmp, &c__13, jfmt_len);
/*  MPROB */
    goto L500;
L14:
    flolin_(jfmt, &c__2, son_1.sprob, &c__14, jfmt_len);
/*  SPRB */
    goto L500;
L15:
    flolin_(jfmt, &c__1, son_1.dblosl, &c__15, jfmt_len);
/*  SIGLW */
    goto L500;
L16:
    flolin_(jfmt, &c__1, son_1.dblosu, &c__16, jfmt_len);
/*  SIGUP */
    goto L500;
L17:
    if (c_s_to_i__1.i_s_to_i__ == 0) {
/*  not S/I output */
	flolin_(jfmt, &c__1, son_1.snrlw, &c__17, jfmt_len);
/*  SNRLW */
    } else {
	flolin_(jfmt, &c__1, dudl_nois__1.dl_nois__, &c__24, jfmt_len);
/*  Noise dl */
    }
    goto L500;
L18:
    if (c_s_to_i__1.i_s_to_i__ == 0) {
/*  not S/I output */
	flolin_(jfmt, &c__1, son_1.snrup, &c__18, jfmt_len);
/*  SNRUP */
    } else {
	flolin_(jfmt, &c__1, dudl_nois__1.du_nois__, &c__25, jfmt_len);
/*  Noise du */
    }
    goto L500;
L19:
    flolin_(jfmt, &c__1, cgains_1.gaint, &c__19, jfmt_len);
/*  T gain */
    goto L500;
L20:
    flolin_(jfmt, &c__1, cgains_1.gainr, &c__20, jfmt_len);
/*  R gain */
    goto L500;
L21:
    for (ii = 1; ii <= 13; ++ii) {
/*  SNR xx */
/* L121: */
	itmp[ii - 1] = (real)r_nint(&sncom_1.snxx[ii - 1]);
    }
    fixlin_(jfmt, itmp, &c__21, jfmt_len);
    goto L500;
L22:
    for (ii = 1; ii <= 13; ++ii) {
/*  dBm = S DBW + 30 */
/* L122: */
	r__1 = son_1.dbw[ii - 1] + 30.f;
	itmp[ii - 1] = (real)r_nint(&r__1);
    }
    fixlin_(jfmt, itmp, &c__22, jfmt_len);
L500:
    return 0;
} /* outbod2_ */

/* -------------------------------- */
/* # outbod3.f */
/* Subroutine */ int outbod3_(void)
{
    /* Initialized data */

    static integer nvals = 21;

    /* System generated locals */
    integer i__1, i__2, i__3;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), s_wsfi(icilist *), do_fio(integer 
	    *, char *, ftnlen), e_wsfi(void), s_wdue(cilist *), do_uio(
	    integer *, char *, ftnlen), e_wdue(void);

    /* Local variables */
    static integer i__, irec;
    static real vals[21], xmuf, xfot, xlat, xlon;
    static char xmode[4];
    static integer ifreq;

    /* Fortran I/O blocks */
    static cilist io___19 = { 0, 0, 0, "('**********')", 0 };
    static icilist io___23 = { 0, xmode, 0, "(i2,a2)", 4, 1 };
    static icilist io___24 = { 0, xmode, 0, "(a2,a2)", 4, 1 };
    static cilist io___30 = { 0, 49, 0, 0, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE VARIABLES SET IN SUBROUTINE SETOUT */
/*     DEPENDENT ON METHOD BUT THE USER MAY SPECIFY HIS OWN CHOICE OF */
/*     VARIABLES TO OUTPUT BY INCLUDING A "BOTLINES" CONTROL CARD AND */
/*     RUNNING METHOD 23.  THE ROUTINE USES A VECTORED FORMAT SCHEME AND */
/*     CALLS SUBROUTINES FIXLIN AND FLOLIN TO OUTPUT THE LINE */

/*  plot vs distance */
/*  = 1 = S/I calculation */
    if (cdistance_1.idistance * cdistance_1.ihr == 1) {
	io___19.ciunit = files_1.luo;
	s_wsfe(&io___19);
	e_wsfe();
    }
    i__1 = cnfreqs_1.nfreqs;
    for (ifreq = 1; ifreq <= i__1; ++ifreq) {
	irec = ((cdistance_1.ihr - 1) * cdistance_1.ndistance + 
		cdistance_1.idistance - 1) * cnfreqs_1.nfreqs + ifreq;
/* cc      irec=((ihr-1)*nfreqs + ifreq-1)*ndistance + idistance */
	if (contrl_1.jlong < 0) {
/*  short path algorithm */
	    s_wsfi(&io___23);
	    i__3 = (i__2 = son_1.nhp[ifreq - 1], abs(i__2));
	    do_fio(&c__1, (char *)&i__3, (ftnlen)sizeof(integer));
	    do_fio(&c__1, alpha_1.mode + (ifreq - 1 << 1), (ftnlen)2);
	    e_wsfi();
	} else {
/*  long path algorithm */
	    s_wsfi(&io___24);
	    do_fio(&c__1, alpha_1.mode + (ifreq - 1 << 1), (ftnlen)2);
	    do_fio(&c__1, alpha_1.moder + (ifreq - 1 << 1), (ftnlen)2);
	    e_wsfi();
	}
	xmuf = mufs_1.allmuf[time_1.it - 1];
	xfot = mufs_1.fot[time_1.it - 1];
	vals[0] = son_1.angle[ifreq - 1];
/*  ANGLE */
	vals[1] = son_1.delay[ifreq - 1];
/*  DELAY */
	vals[2] = son_1.vhigh[ifreq - 1];
/*  V HITE */
	vals[3] = son_1.cprob[ifreq - 1];
/*  MUFday */
	vals[4] = son_1.dblos[ifreq - 1];
/*  LOSS */
	vals[5] = son_1.dbu[ifreq - 1];
/*  DBU */
	vals[6] = son_1.dbw[ifreq - 1];
/*  S DBW */
	vals[7] = son_1.xnynois[ifreq - 1] + son_1.rneff[ifreq - 1];
/*  N DBW */
	vals[8] = son_1.sndb[ifreq - 1];
/*  SNR median */
	vals[9] = son_1.snpr[ifreq - 1];
/*  RPWRG */
	vals[10] = son_1.reliab[ifreq - 1];
/*  REL */
	vals[11] = son_1.probmp[ifreq - 1];
/*  MPROB */
	vals[12] = son_1.sprob[ifreq - 1];
/*  S PRB */
	vals[13] = son_1.dblosl[ifreq - 1];
/*  SIG LW */
	vals[14] = son_1.dblosu[ifreq - 1];
/*  SIG UP */
	vals[15] = son_1.snrlw[ifreq - 1];
/*  SNR LW */
	vals[16] = son_1.snrup[ifreq - 1];
/*  SNR UP */
	vals[17] = cgains_1.gaint[ifreq - 1];
/*  T gain */
	vals[18] = cgains_1.gainr[ifreq - 1];
/*  R gain */
	vals[19] = sncom_1.snxx[ifreq - 1];
/*  SNRxx */
	vals[20] = son_1.dbw[ifreq - 1] + 30.f;
/*  DBM */
	xlat = don_1.rlat * con_1.r2d;
	xlon = don_1.rlong * con_1.r2d;
	io___30.cirec = irec;
	s_wdue(&io___30);
	do_uio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&xlat, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&xlon, (ftnlen)sizeof(real));
	do_uio(&c__1, xmode, (ftnlen)4);
	do_uio(&c__1, (char *)&xmuf, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&xfot, (ftnlen)sizeof(real));
	i__2 = nvals;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_uio(&c__1, (char *)&vals[i__ - 1], (ftnlen)sizeof(real));
	}
	e_wdue();
/* cc      write(LUO,99) ifreq,ihr,idistance,irec,xlat,xlon, */
/* cc     +            xmode,xmuf,(vals(i),i=1,6) */
/* cc 99   format(3i3,i5,1h=,f6.2,f7.3,1h=,a4,f8.3,2f5.1,f5.0,f5.3,2f6.1) */
/* L100: */
    }
    return 0;
} /* outbod3_ */

/* -------------------------------- */
/* # outbod4.f */
/* Subroutine */ int outbod4_(void)
{
    /* Initialized data */

    static integer nvals = 21;

    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), s_wsfi(icilist *), do_fio(integer 
	    *, char *, ftnlen), e_wsfi(void), s_wdue(cilist *), do_uio(
	    integer *, char *, ftnlen), e_wdue(void);

    /* Local variables */
    static integer i__, irec;
    static real vals[21], xmuf, xfot, xlat, xlon;
    static char xmode[4];
    static integer ifreq;

    /* Fortran I/O blocks */
    static cilist io___33 = { 0, 0, 0, "('**********')", 0 };
    static icilist io___37 = { 0, xmode, 0, "(i2,a2)", 4, 1 };
    static icilist io___38 = { 0, xmode, 0, "(a2,a2)", 4, 1 };
    static cilist io___44 = { 0, 49, 0, 0, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE VARIABLES SET IN SUBROUTINE SETOUT */
/*     DEPENDENT ON METHOD BUT THE USER MAY SPECIFY HIS OWN CHOICE OF */
/*     VARIABLES TO OUTPUT BY INCLUDING A "BOTLINES" CONTROL CARD AND */
/*     RUNNING METHOD 23.  THE ROUTINE USES A VECTORED FORMAT SCHEME AND */
/*     CALLS SUBROUTINES FIXLIN AND FLOLIN TO OUTPUT THE LINE */

/*  plot vs distance */
/*  = 1 = S/I calculation */
    if (cdistance_1.ihr == 1) {
	io___33.ciunit = files_1.luo;
	s_wsfe(&io___33);
	e_wsfe();
    }
    i__1 = cnfreqs_1.nfreqs;
    for (ifreq = 1; ifreq <= i__1; ++ifreq) {
	irec = (cdistance_1.ihr - 1) * cnfreqs_1.nfreqs + ifreq;
	if (contrl_1.jlong < 0) {
/*  short path algorithm */
	    s_wsfi(&io___37);
	    do_fio(&c__1, (char *)&son_1.nhp[ifreq - 1], (ftnlen)sizeof(
		    integer));
	    do_fio(&c__1, alpha_1.mode + (ifreq - 1 << 1), (ftnlen)2);
	    e_wsfi();
	} else {
/*  long path algorithm */
	    s_wsfi(&io___38);
	    do_fio(&c__1, alpha_1.mode + (ifreq - 1 << 1), (ftnlen)2);
	    do_fio(&c__1, alpha_1.moder + (ifreq - 1 << 1), (ftnlen)2);
	    e_wsfi();
	}
	xmuf = mufs_1.allmuf[time_1.it - 1];
	xfot = mufs_1.fot[time_1.it - 1];
	vals[0] = son_1.angle[ifreq - 1];
/*  ANGLE */
	vals[1] = son_1.delay[ifreq - 1];
/*  DELAY */
	vals[2] = son_1.vhigh[ifreq - 1];
/*  V HITE */
	vals[3] = son_1.cprob[ifreq - 1];
/*  MUFday */
	vals[4] = son_1.dblos[ifreq - 1];
/*  LOSS */
	vals[5] = son_1.dbu[ifreq - 1];
/*  DBU */
	vals[6] = son_1.dbw[ifreq - 1];
/*  S DBW */
	vals[7] = son_1.xnynois[ifreq - 1] + son_1.rneff[ifreq - 1];
/*  N DBW */
	vals[8] = son_1.sndb[ifreq - 1];
/*  SNR median */
	vals[9] = son_1.snpr[ifreq - 1];
/*  RPWRG */
	vals[10] = son_1.reliab[ifreq - 1];
/*  REL */
	vals[11] = son_1.probmp[ifreq - 1];
/*  MPROB */
	vals[12] = son_1.sprob[ifreq - 1];
/*  S PRB */
	vals[13] = son_1.dblosl[ifreq - 1];
/*  SIG LW */
	vals[14] = son_1.dblosu[ifreq - 1];
/*  SIG UP */
	vals[15] = son_1.snrlw[ifreq - 1];
/*  SNR LW */
	vals[16] = son_1.snrup[ifreq - 1];
/*  SNR UP */
	vals[17] = cgains_1.gaint[ifreq - 1];
/*  T gain */
	vals[18] = cgains_1.gainr[ifreq - 1];
/*  R gain */
	vals[19] = sncom_1.snxx[ifreq - 1];
/*  SNRxx */
	vals[20] = son_1.dbw[ifreq - 1] + 30.f;
/*  DBM */
	xlat = don_1.rlat * con_1.r2d;
	xlon = don_1.rlong * con_1.r2d;
	io___44.cirec = irec;
	s_wdue(&io___44);
	do_uio(&c__1, xmode, (ftnlen)4);
	do_uio(&c__1, (char *)&xmuf, (ftnlen)sizeof(real));
	do_uio(&c__1, (char *)&xfot, (ftnlen)sizeof(real));
	i__2 = nvals;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_uio(&c__1, (char *)&vals[i__ - 1], (ftnlen)sizeof(real));
	}
	e_wdue();
/* cc      write(LUO,99) ifreq,ihr,irec, */
/* cc     +            xmode,xmuf,(vals(i),i=1,6) */
/* cc 99   format(3i3,1h=,a4,f8.3,2f5.1,f5.0,f5.3,2f6.1) */
/* L100: */
    }
    return 0;
} /* outbod4_ */

