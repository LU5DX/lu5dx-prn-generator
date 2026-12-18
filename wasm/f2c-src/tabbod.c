/* ./voacapw/tabbod.f -- translated by f2c (version 20200916).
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
    real ploti[24], plotj[24], plotk[24], xout[13];
    integer nplots;
} outgh_;

#define outgh_1 outgh_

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

/* ###tabbod.for */
/* Subroutine */ int tabbod_(void)
{
    /* Initialized data */

    static char igmt[5] = "  GMT";
    static char ilmt[5] = "  LMT";
    static char imuf[5] = "  MUF";
    static char nfmt[6*11] = "(     " "  ,2X " "3F5.1 " ",3X,  " "2H-   " 
	    ",F5.2 " "3A5   " ",F5.1 " "      " ",F6.2)" ",A5,/)";

    /* Format strings */
    static char fmt_141[] = "(/,27x,\002FREQUENCY / RELIABILITY\002,/)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);

    /* Local variables */
    static integer j, ifq, knt;
    static char ifmt[6*26];
    static real xfmt[13];
    static integer ifreq;

    /* Fortran I/O blocks */
    static cilist io___7 = { 0, 0, 0, fmt_141, 0 };
    static cilist io___12 = { 0, 0, 0, ifmt, 0 };
    static cilist io___13 = { 0, 0, 0, ifmt, 0 };
    static cilist io___14 = { 0, 0, 0, ifmt, 0 };
    static cilist io___15 = { 0, 0, 0, ifmt, 0 };


/* -------------------------------- */
/* .....THIS ROUTINE TABULATES A VARIABLE SET IN OUTTAB USING A VECTORED */
/* .....FORMAT SCHEME WHICH PRINTS A DASH IF THE VARIABLE .LE. 0 AND THE */
/* .....VALUE OTHERWISE */
    outprt_1.jout = files_1.luo;
    if (time_1.utime[time_1.it - 1] <= 0.f) {
	goto L500;
    }
/*  return if TIME set negative */
    if (mufs_1.allmuf[time_1.it - 1] <= 1.f) {
	goto L500;
    }
/* .....SET THE ENTIRE LINE TO PRINT DASHES (CHANGE LATER WHERE NECESSARY) */
/*  return if MUF = 1.0 */
    s_copy(ifmt, nfmt, (ftnlen)6, (ftnlen)6);
    for (j = 4; j <= 24; j += 2) {
/* L120: */
	s_copy(ifmt + (j - 1) * 6, nfmt + 18, (ftnlen)6, (ftnlen)6);
    }
    for (j = 5; j <= 25; j += 2) {
/* L130: */
	s_copy(ifmt + (j - 1) * 6, nfmt + 24, (ftnlen)6, (ftnlen)6);
    }
/* .....PRINT HEADING IF OUTTOP JUST PRINTED */
    if (outprt_1.lines > 9) {
	goto L220;
    }
    io___7.ciunit = outprt_1.jout;
    s_wsfe(&io___7);
    e_wsfe();
/* .....PRINT FREQUENCIES ( OR DASHES IF THEY AREN"T SET) */
    ifreq = 0;
    s_copy(ifmt + 6, nfmt + 36, (ftnlen)6, (ftnlen)6);
    s_copy(ifmt + 12, nfmt + 6, (ftnlen)6, (ftnlen)6);
    s_copy(ifmt + 150, nfmt + 60, (ftnlen)6, (ftnlen)6);
    if (frq_1.frel[13] <= -2.f) {
	goto L192;
    }
    for (ifq = 1; ifq <= 11; ++ifq) {
	if (frq_1.frel[ifq - 1] <= 0.f) {
	    goto L170;
	}
	++ifreq;
	xfmt[ifreq - 1] = frq_1.frel[ifq - 1];
L170:
	;
    }
    knt = 4;
    i__1 = ifreq;
    for (ifq = 1; ifq <= i__1; ++ifq) {
	s_copy(ifmt + (knt - 1) * 6, nfmt + 42, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + knt * 6, nfmt + 48, (ftnlen)6, (ftnlen)6);
	knt += 2;
/* L180: */
    }
    if (ifreq <= 0) {
	goto L195;
    }
/*  TEMP FIX WHEN FOT IS INSERTED */
L192:
    if (frq_1.frel[13] > 0.f) {
	goto L200;
    }
    xfmt[0] = 0.f;
    goto L200;
L195:
    io___12.ciunit = outprt_1.jout;
    s_wsfe(&io___12);
    do_fio(&c__1, igmt, (ftnlen)5);
    do_fio(&c__1, ilmt, (ftnlen)5);
    do_fio(&c__1, imuf, (ftnlen)5);
    do_fio(&c__1, imuf, (ftnlen)5);
    e_wsfe();
    goto L205;
L200:
    io___13.ciunit = outprt_1.jout;
    s_wsfe(&io___13);
    do_fio(&c__1, igmt, (ftnlen)5);
    do_fio(&c__1, ilmt, (ftnlen)5);
    do_fio(&c__1, imuf, (ftnlen)5);
    i__1 = ifreq;
    for (ifq = 1; ifq <= i__1; ++ifq) {
	do_fio(&c__1, (char *)&xfmt[ifq - 1], (ftnlen)sizeof(real));
    }
    do_fio(&c__1, imuf, (ftnlen)5);
    e_wsfe();
L205:
    ++outprt_1.lines;
/* .....RE-INITIALIZE LINE TO PRINT ALL DASHES (CHANGE WHERE NECESSARY) */
    for (j = 4; j <= 24; j += 2) {
/* L210: */
	s_copy(ifmt + (j - 1) * 6, nfmt + 18, (ftnlen)6, (ftnlen)6);
    }
    for (j = 5; j <= 25; j += 2) {
/* L215: */
	s_copy(ifmt + (j - 1) * 6, nfmt + 24, (ftnlen)6, (ftnlen)6);
    }
/* .....CHANGE FORMAT VECTORS TO XOUT INSTEAD OF FREQUENCY */
L220:
    s_copy(ifmt + 6, nfmt + 12, (ftnlen)6, (ftnlen)6);
    s_copy(ifmt + 150, nfmt + 54, (ftnlen)6, (ftnlen)6);
/* .....TABULATE THE VARIABLE (OR DASHES IF VARIABLE .LE.0) */
    ifreq = 0;
    knt = 4;
    for (ifq = 1; ifq <= 11; ++ifq) {
	if (outgh_1.xout[ifq - 1] > 0.f) {
	    ++ifreq;
	    xfmt[ifreq - 1] = outgh_1.xout[ifq - 1];
	    s_copy(ifmt + (knt - 1) * 6, nfmt + 30, (ftnlen)6, (ftnlen)6);
	    s_copy(ifmt + knt * 6, nfmt + 48, (ftnlen)6, (ftnlen)6);
	}
/* L250: */
	knt += 2;
    }
    if (ifreq <= 0) {
	io___14.ciunit = outprt_1.jout;
	s_wsfe(&io___14);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&time_1.xlmt[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&mufs_1.allmuf[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.xout[11], (ftnlen)sizeof(real));
	e_wsfe();
    } else {
	io___15.ciunit = outprt_1.jout;
	s_wsfe(&io___15);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&time_1.xlmt[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&mufs_1.allmuf[time_1.it - 1], (ftnlen)sizeof(
		real));
	i__1 = ifreq;
	for (ifq = 1; ifq <= i__1; ++ifq) {
	    do_fio(&c__1, (char *)&xfmt[ifq - 1], (ftnlen)sizeof(real));
	}
	do_fio(&c__1, (char *)&outgh_1.xout[11], (ftnlen)sizeof(real));
	e_wsfe();
    }
    ++outprt_1.lines;
L500:
    return 0;
} /* tabbod_ */

