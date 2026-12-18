/* ./voacapw/flolin.f -- translated by f2c (version 20200916).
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
    char kline[156];
} outfmt_;

#define outfmt_1 outfmt_

/* Table of constant values */

static integer c__1 = 1;

/* ###flolin.for */
/* Subroutine */ int flolin_(char *jfmt, integer *idecimal, real *var, 
	integer *lin, ftnlen jfmt_len)
{
    /* Initialized data */

    static char decimal[8*3] = "f5.0    " "f5.1    " "f5.2    ";
    static integer imuf = 12;
    static char ndash[4] = "  - ";

    /* System generated locals */
    integer i__1, i__2;
    cilist ci__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer ierrstat, i__, j;

/* -------------------------------- */
/* .....THIS SUBROUTINE WRITES A VECTOR FORMATTED LINE */
/*     FOR A FLOATING POINT VARIABLE */
    /* Parameter adjustments */
    --var;

    /* Function Body */
    if (*lin <= 0 || *lin > 30) {
	return 0;
    }
    s_copy(jfmt + 7, decimal + (*idecimal << 3), (ftnlen)8, (ftnlen)8);
    ci__1.cierr = 1;
    ci__1.ciunit = files_1.luo;
    ci__1.cifmt = jfmt;
    ierrstat = s_wsfe(&ci__1);
    if (ierrstat != 0) {
	goto L100001;
    }
    ierrstat = do_fio(&c__1, (char *)&var[imuf], (ftnlen)sizeof(real));
    if (ierrstat != 0) {
	goto L100001;
    }
    i__1 = contrl_1.jfreq;
    for (i__ = 1; i__ <= i__1; ++i__) {
	ierrstat = do_fio(&c__1, (char *)&var[i__], (ftnlen)sizeof(real));
	if (ierrstat != 0) {
	    goto L100001;
	}
    }
    i__2 = contrl_1.jdash;
    for (j = 1; j <= i__2; ++j) {
	ierrstat = do_fio(&c__1, ndash, (ftnlen)4);
	if (ierrstat != 0) {
	    goto L100001;
	}
    }
    ierrstat = do_fio(&c__1, outfmt_1.kline + (*lin - 1) * 6, (ftnlen)6);
    if (ierrstat != 0) {
	goto L100001;
    }
    ierrstat = e_wsfe();
L100001:
    return 0;
} /* flolin_ */

