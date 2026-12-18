/* ./voacapw/squeez.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__2 = 2;

/* Subroutine */ int squeez_(char *alf, integer *maxch, ftnlen alf_len)
{
    /* System generated locals */
    address a__1[2];
    integer i__1, i__2[2];

    /* Builtin functions */
    integer i_indx(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen),
	     s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer nn, nch, idx;
    static char tmp[120];
    extern integer lcount_(char *, integer *, ftnlen);

/*  squeeze multiple blanks out */
    nch = lcount_(alf, maxch, alf_len);
L10:
    idx = i_indx(alf, "  ", nch, (ftnlen)2);
    if (idx == 0) {
	return 0;
    }
    nn = nch - idx - 1;
    i__1 = idx + 1;
/* Writing concatenation */
    i__2[0] = nch - i__1, a__1[0] = alf + i__1;
    i__2[1] = 1, a__1[1] = " ";
    s_cat(tmp, a__1, i__2, &c__2, nn);
    i__1 = idx;
    s_copy(alf + i__1, tmp, nch - i__1, nn);
    --nch;
    goto L10;
} /* squeez_ */

