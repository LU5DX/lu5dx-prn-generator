/* ./voacapw/outlay.f -- translated by f2c (version 20200916).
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
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* Table of constant values */

static integer c__1 = 1;

/* ###outlay.for */
/* Subroutine */ int outlay_(void)
{
    /* Format strings */
    static char fmt_1502[] = "(/,26x,\002ELAYER/F2LAYER\002,28x,\002F1LAYER("
	    "E)/ESLAYER\002,/)";
    static char fmt_1504[] = "(1x,\002 GMT   LMT\002,2(\002   FOT   MUF   HP"
	    "F ANGLE VIRTL  TRUE \002,\002FVERT\002,2x),/)";
    static char fmt_1506[] = "(\002 \002,f4.1,f6.1,2(4f6.1,2f6.0,f6.1,2x))";
    static char fmt_1508[] = "(11x,2(4f6.1,2f6.0,f6.1,2x))";

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer i__;
    extern /* Subroutine */ int outtop_(void);

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 0, fmt_1502, 0 };
    static cilist io___2 = { 0, 0, 0, fmt_1504, 0 };
    static cilist io___3 = { 0, 0, 0, fmt_1506, 0 };
    static cilist io___5 = { 0, 0, 0, fmt_1508, 0 };


/* -------------------------------- */
/* .....THIS ROUTINE TABULATES FOT-MUF (FULL IONOSPHERE) */
    if (outprt_1.lines - outprt_1.linmax >= 0) {
	goto L100;
    } else {
	goto L110;
    }
L100:
    outtop_();
    io___1.ciunit = files_1.luo;
    s_wsfe(&io___1);
    e_wsfe();
    io___2.ciunit = files_1.luo;
    s_wsfe(&io___2);
    e_wsfe();
    outprt_1.lines += 4;
L110:
    io___3.ciunit = files_1.luo;
    s_wsfe(&io___3);
    do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&time_1.xlmt[time_1.it - 1], (ftnlen)sizeof(real));
    for (i__ = 1; i__ <= 2; ++i__) {
	do_fio(&c__1, (char *)&mufs_1.yfot[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.ymuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.yhpf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.delmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.hpmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.htmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.fvmuf[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    io___5.ciunit = files_1.luo;
    s_wsfe(&io___5);
    for (i__ = 3; i__ <= 4; ++i__) {
	do_fio(&c__1, (char *)&mufs_1.yfot[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.ymuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.yhpf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.delmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.hpmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.htmuf[i__ - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&mufs_1.fvmuf[i__ - 1], (ftnlen)sizeof(real));
    }
    e_wsfe();
    outprt_1.lines += 2;
    return 0;
/* .....FORMAT SPECIFICATIONS */
} /* outlay_ */

