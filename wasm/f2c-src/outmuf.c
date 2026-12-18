/* ./voacapw/outmuf.f -- translated by f2c (version 20200916).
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
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* Table of constant values */

static integer c__1 = 1;

/* ###outmuf.for */
/* Subroutine */ int outmuf_(void)
{
    /* Initialized data */

    static char nfmt[6*4] = ",5X,  " "2H-   " ",F7.2 " "      ";
    static struct {
	char e_1[18];
	char fill_2[60];
	char e_3[6];
	} equiv_13 = { "(1H , 2X,   2F6.1 ", {0}, "     )" };

#define ifmt ((char *)&equiv_13)

    static char igmt[6] = "   GMT";
    static char ilmt[6] = "   LMT";

    /* Format strings */
    static char fmt_901[] = "(//,\002 \002,2x,2a6,5(2x,a5),/)";
    static char fmt_902[] = "(//,\002 \002,2x,2a6,4(2x,a5),/)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer j, k, jt;
    static real xfmt[5];
    static integer kount;
    extern /* Subroutine */ int outtop_(void);

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 0, 0, fmt_901, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_902, 0 };
    static cilist io___11 = { 0, 0, 0, ifmt, 0 };


/* -------------------------------- */
/* .....THIS ROUTINE TABULATES THE "MUFS" USING A VECTORED FORMAT SCHEME */
/* .....WHICH PRINTS A "DASH" IF "MUFS" .LE. ONE AND THE VALUE OTHERWISE */
    outprt_1.lines = 0;
/* .....CALL SUBROUTINE OUTTOP TO OUTPUT THE HEADER LINES */
    outtop_();
/* .....PRINT THE TABULATION HEADING */
    if (ion_1.method - 26 != 0) {
	goto L130;
    } else {
	goto L120;
    }
L120:
    io___5.ciunit = files_1.luo;
    s_wsfe(&io___5);
    do_fio(&c__1, igmt, (ftnlen)6);
    do_fio(&c__1, ilmt, (ftnlen)6);
    do_fio(&c__1, outlab_1.label + 15, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 30, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 10, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 45, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 35, (ftnlen)5);
    e_wsfe();
    goto L135;
L130:
    io___6.ciunit = files_1.luo;
    s_wsfe(&io___6);
    do_fio(&c__1, igmt, (ftnlen)6);
    do_fio(&c__1, ilmt, (ftnlen)6);
    do_fio(&c__1, outlab_1.label + 15, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 30, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 10, (ftnlen)5);
    do_fio(&c__1, outlab_1.label + 45, (ftnlen)5);
    e_wsfe();
L135:
/* .....BEGIN HOUR LOOP */
    for (jt = 1; jt <= 24; ++jt) {
/* .....INCREMENT HOUR IF GMT . LT. 0 */
	if (time_1.utime[jt - 1] >= 0.f) {
	    goto L140;
	} else {
	    goto L400;
	}
/* .....INITIALIZE LINE TO PRINT DASHES (CHANGE LATER WHERE NEEDED) */
L140:
	kount = 0;
	for (j = 4; j <= 12; j += 2) {
/* L150: */
	    s_copy(ifmt + (j - 1) * 6, nfmt, (ftnlen)6, (ftnlen)6);
	}
	for (j = 5; j <= 13; j += 2) {
/* L160: */
	    s_copy(ifmt + (j - 1) * 6, nfmt + 6, (ftnlen)6, (ftnlen)6);
	}
/* .....SET TO TABULATE FOT */
	++kount;
	s_copy(ifmt + 18, nfmt + 12, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 24, nfmt + 18, (ftnlen)6, (ftnlen)6);
	xfmt[kount - 1] = mufs_1.fot[jt - 1];
/* .....SET TO TABULATE HPF */
	++kount;
	s_copy(ifmt + 30, nfmt + 12, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 36, nfmt + 18, (ftnlen)6, (ftnlen)6);
	xfmt[kount - 1] = mufs_1.hpf[jt - 1];
/* .....SET TO TABULATE ESMUF */
	++kount;
	s_copy(ifmt + 42, nfmt + 12, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 48, nfmt + 18, (ftnlen)6, (ftnlen)6);
	xfmt[kount - 1] = mufs_1.esmuf[jt - 1];
/* .....SET TO TABULATE ALLMUF */
	++kount;
	s_copy(ifmt + 54, nfmt + 12, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 60, nfmt + 18, (ftnlen)6, (ftnlen)6);
	xfmt[kount - 1] = mufs_1.allmuf[jt - 1];
/* .....SET TO TABULATE LUFS (IF METHOD = 26) */
	if (ion_1.method - 26 != 0) {
	    goto L250;
	} else {
	    goto L260;
	}
L250:
	s_copy(ifmt + 66, nfmt + 18, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 72, nfmt + 18, (ftnlen)6, (ftnlen)6);
	goto L280;
L260:
	++kount;
	s_copy(ifmt + 66, nfmt + 12, (ftnlen)6, (ftnlen)6);
	s_copy(ifmt + 72, nfmt + 18, (ftnlen)6, (ftnlen)6);
	xfmt[kount - 1] = mufs_1.xluf[jt - 1];
L280:
	io___11.ciunit = files_1.luo;
	s_wsfe(&io___11);
	do_fio(&c__1, (char *)&time_1.utime[jt - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&time_1.xlmt[jt - 1], (ftnlen)sizeof(real));
	i__1 = kount;
	for (k = 1; k <= i__1; ++k) {
	    do_fio(&c__1, (char *)&xfmt[k - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
L400:
	;
    }
/* .....END OF HOUR LOOP */
    return 0;
} /* outmuf_ */

#undef ifmt


