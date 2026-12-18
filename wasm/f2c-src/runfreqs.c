/* ./voacapw/runfreqs.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int runfreqs_(integer *ifr, real *frel)
{
    /* Initialized data */

    static integer if1[3] = { 2,11,21 };
    static integer if2[3] = { 10,20,30 };
    static integer mode = 1;

    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer i__, if__, jf1, jf2;

    /* Parameter adjustments */
    --frel;

    /* Function Body */
    for (i__ = 1; i__ <= 11; ++i__) {
/* L5: */
	frel[i__] = 0.f;
    }
    i__ = 0;
    if (mode == 2) {
	goto L100;
    }
    i__1 = if2[*ifr - 1];
    for (if__ = if1[*ifr - 1]; if__ <= i__1; ++if__) {
	++i__;
/* L10: */
	frel[i__] = (real) if__;
    }
    return 0;
L100:
    if (*ifr == 1) {
	jf1 = 2;
	jf2 = 20;
    } else {
	jf1 = 22;
	jf2 = 30;
    }
    i__1 = jf2;
    for (if__ = jf1; if__ <= i__1; if__ += 2) {
	++i__;
/* L110: */
	frel[i__] = (real) if__;
    }
    return 0;
} /* runfreqs_ */

