/* ./voacapw/bendy.f -- translated by f2c (version 20200916).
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
    real clat[5], clong[5], glat[5], rd[5], fi[15]	/* was [3][5] */, yi[
	    15]	/* was [3][5] */, hi[15]	/* was [3][5] */, hprim[150]	
	    /* was [30][5] */, htrue[150]	/* was [30][5] */, fvert[150]	
	    /* was [30][5] */;
    integer km, kfx;
    real afac[150]	/* was [30][5] */, htr[150]	/* was [50][3] */, 
	    fnsq[150]	/* was [50][3] */;
} ron_;

#define ron_1 ron_

/* ###bendy.for */
real bendy_(integer *i__, integer *k, real *f)
{
    /* System generated locals */
    real ret_val;

    /* Builtin functions */
    double log(doublereal);

    /* Local variables */
    static real x;

/* -------------------------------- */

/*     THIS ROUTINE CALCULATES THE BENDING FOR A PARABOLIC LAYER */

    x = *f / ron_1.fi[*i__ + *k * 3 - 4];
    x = min(x,.999f);
    ret_val = x * .5f * ron_1.yi[*i__ + *k * 3 - 4] * (real)log((real)((x + 
	    1.f) / (1.f - x)));
    return ret_val;
} /* bendy_ */

