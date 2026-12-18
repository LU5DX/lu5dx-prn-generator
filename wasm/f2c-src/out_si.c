/* ./voacapw/out_si.f -- translated by f2c (version 20200916).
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
    real du_nois__[13], dl_nois__[13];
} dudl_nois__;

#define dudl_nois__1 dudl_nois__

struct {
    real snxx[13];
} sncom_;

#define sncom_1 sncom_

struct {
    real gaint[13], gainr[13];
} cgains_;

#define cgains_1 cgains_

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

/* Table of constant values */

static integer c__1 = 1;

/* # out_si.f */
/* Subroutine */ int out_si__(void)
{
    /* Initialized data */

    static integer lu18 = 18;

    /* Format strings */
    static char fmt_1[] = "(a6,12f10.4)";

    /* System generated locals */
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__;

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 0, 0, "('Time =',i5)", 0 };
    static cilist io___3 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___5 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___7 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___9 = { 0, 0, 0, fmt_1, 0 };
    static cilist io___10 = { 0, 0, 0, fmt_1, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE VARIABLES needed for S/I calculations */

    io___2.ciunit = lu18;
    s_wsfe(&io___2);
    do_fio(&c__1, (char *)&time_1.it, (ftnlen)sizeof(integer));
    e_wsfe();
    io___3.ciunit = lu18;
    s_wsfe(&io___3);
    do_fio(&c__1, "S DBW ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&son_1.dbw[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___5.ciunit = lu18;
    s_wsfe(&io___5);
    do_fio(&c__1, "N DBW ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	r__1 = son_1.xnynois[i__ - 1] + son_1.rneff[i__ - 1];
	do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___6.ciunit = lu18;
    s_wsfe(&io___6);
    do_fio(&c__1, "SNRxx ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&sncom_1.snxx[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___7.ciunit = lu18;
    s_wsfe(&io___7);
    do_fio(&c__1, "N dl  ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&dudl_nois__1.dl_nois__[i__ - 1], (ftnlen)
		sizeof(real));
    }
    e_wsfe();
    io___8.ciunit = lu18;
    s_wsfe(&io___8);
    do_fio(&c__1, "N du  ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&dudl_nois__1.du_nois__[i__ - 1], (ftnlen)
		sizeof(real));
    }
    e_wsfe();
    io___9.ciunit = lu18;
    s_wsfe(&io___9);
    do_fio(&c__1, "SIGLW ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&son_1.dblosl[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___10.ciunit = lu18;
    s_wsfe(&io___10);
    do_fio(&c__1, "SIGUP ", (ftnlen)6);
    for (i__ = 1; i__ <= 12; ++i__) {
	do_fio(&c__1, (char *)&son_1.dblosu[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    return 0;
} /* out_si__ */

