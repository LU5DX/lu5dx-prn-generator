/* ./voacapw/fnorml.f -- translated by f2c (version 20200916).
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

/* ###fnorml.for */
real fnorml_(real *ypx)
{
    /* Initialized data */

    static real c__[4] = { .196854f,.115194f,3.44e-4f,.019527f };

    /* System generated locals */
    real ret_val;

    /* Local variables */
    static real px, yp, qx;

/* -------------------------------- */

/*     THIS FUNCTION COMPUTES THE CUMULATIVE NORMAL DISTRIBUTION FUNCTION */
/*     FOR POSITIVE OR NEGATIVE VALUES OF X. SEE "THE HANDBOOK OF */
/*     MATHEMATICAL FUNCTIONS", AMS 55.  NOTE THAT THIS METHOD WILL WORK */
/*     ON 16 BIT MACHINES (32 BIT FLOATING POINT WORD) */


    yp = *ypx;
    if (*ypx >= 0.f) {
	goto L110;
    } else {
	goto L105;
    }
L105:
    yp = -(*ypx);
L110:
    yp = min(5.f,yp);
    qx = yp * (c__[0] + yp * (c__[1] + yp * (c__[2] + yp * c__[3]))) + 1.f;
    qx = qx * qx * qx * qx;
    qx = 1.f / qx;
    qx *= .5f;
    if (*ypx >= 0.f) {
	goto L120;
    } else {
	goto L115;
    }
L115:
    px = qx;
    qx = 1.f - px;
    goto L125;
L120:
    px = 1.f - qx;
L125:
    ret_val = px;
    return ret_val;
} /* fnorml_ */

