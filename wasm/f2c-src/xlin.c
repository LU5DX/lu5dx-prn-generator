/* ./voacapw/xlin.f -- translated by f2c (version 20200916).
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

/* ###xlin.for */
real xlin_(real *x, real *xn, real *yn, integer *ntab, integer *k)
{
    /* System generated locals */
    integer i__1;
    real ret_val, r__1;

    /* Local variables */
    static real a, b, c__, d__;
    static integer j, is, nmin1, ismin, ismax;

/* -------------------------------- */

/*     THIS ROUTINE DOES LINEAR INTERPOLATION */

/*     XN AND YN MAY BE MULTIPLE SUBSCRIPTED */

    /* Parameter adjustments */
    --yn;
    --xn;

    /* Function Body */
    ismin = *ntab * (*k - 1);
    ismax = *ntab * *k;
    is = ismin + 1;
    if (xn[is] - *x <= 0.f) {
	goto L3;
    } else {
	goto L2;
    }
L2:
    ret_val = yn[is];
    return ret_val;
L3:
    nmin1 = *ntab - 1;
    i__1 = nmin1;
    for (j = 1; j <= i__1; ++j) {
	is = ismin + j;
	if ((r__1 = xn[is] - xn[is + 1]) < 0.f) {
	    goto L8;
	} else if (r__1 == 0) {
	    goto L5;
	} else {
	    goto L11;
	}
L5:
	if (*x - xn[is] != 0.f) {
	    goto L19;
	} else {
	    goto L7;
	}
L7:
	ret_val = yn[is];
	return ret_val;
L8:
	if (xn[is] - *x <= 0.f) {
	    goto L9;
	} else {
	    goto L10;
	}
L9:
	if (*x - xn[is + 1] >= 0.f) {
	    goto L19;
	} else {
	    goto L10;
	}
L10:
	a = yn[is];
	b = *x - xn[is];
	c__ = yn[is + 1] - yn[is];
	d__ = xn[is + 1] - xn[is];
	ret_val = a + b * c__ / d__;
	return ret_val;
L11:
	if (xn[is] - *x >= 0.f) {
	    goto L12;
	} else {
	    goto L19;
	}
L12:
	if (*x - xn[is + 1] <= 0.f) {
	    goto L19;
	} else {
	    goto L10;
	}
L19:
	;
    }
    ret_val = yn[ismax];
    return ret_val;
} /* xlin_ */

