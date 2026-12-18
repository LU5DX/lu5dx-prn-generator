/* ./voacapw/cngtim.f -- translated by f2c (version 20200916).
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

/* ###cngtim.for */
real cngtim_(real *time, real *xtheta, integer *isw)
{
    /* System generated locals */
    real ret_val;

    /* Local variables */
    static integer int1, int2;
    static real fisw, fint1, fint2, theta;

/* -------------------------------- */
/*     ///////////////////////////////////////////// */

/*     IF ISW=1 */
/*     THIS FUNCTION CONVERTS UNIVERSAL TIME (TIME GREATER THAN */
/*     OR EQUAL TO ZERO BUT LESS THAN 24) IN HOURS TO LOCAL TIME */
/*     AT LOCAL REFRENCE LONGITUDE (THETA GREATER THAN OR EQUAL */
/*     TO ZERO AND LESS THAN OR EQUAL TO 360 DEGREES) IN DEGREES EAST */


/*     IF ISW=-1 */
/*     THIS FUNCTION CONVERTS LOCAL TIME (TIME GREATER THAN */
/*     OR EQUAL TO ZERO BUT LESS THAN 24) */
/*     AT LOCAL REFRENCE LONGITUDE (THETA GREATER THAN OR EQUAL */
/*     TO ZERO AND LESS THAN OR EQUAL TO 360 DEGREES) IN DEGREES EAST */
/*     TO UNIVERSAL TIME */


/*     FUNCTION VALUE IS ZERO IF THERE IS NO DAY CHANGE */

/*     FUNCTION VALUE IS 1 IF THE DAY SHOULD BE ADVANCED */

/*     FUNCTION VALUE IS -1 IF THE DAY SHOULD BE RETARDED */

/*     ///////////////////////////////////////////// */
    if (*xtheta < 0.f) {
	goto L80;
    } else if (*xtheta == 0) {
	goto L75;
    } else {
	goto L85;
    }
L75:
    ret_val = 0.f;
    return ret_val;
L80:
    theta = *xtheta + 360.f;
    goto L90;
L85:
    theta = *xtheta;
L90:

/*     THE FUNCTION STARTS HERE */

    int1 = theta / 180.f;
    int2 = theta / 360.f;
    fint1 = (real) int1;
    fint2 = (real) int2;
    fisw = (real) (*isw);
    *time += fisw * (theta / 15.f - fint1 * 24.f + fint2 * 24.f);
    int1 = (*time - 23.99999999f) / 24.f;
    int2 = *time / 24.f;
    ret_val = (real) (int1 + int2);
    if (*time >= 0.f) {
	goto L105;
    } else {
	goto L100;
    }
L100:
    *time += 24.f;
L105:
    *time -= fint2 * 24.f;
L110:
    if (*time >= 0.f) {
	goto L120;
    } else {
	goto L115;
    }
L115:
    *time += 24.f;
    goto L110;
L120:
    if (*time - 24.f <= 0.f) {
	goto L130;
    } else {
	goto L125;
    }
L125:
    *time += -24.f;
    goto L110;
L130:
    return ret_val;
} /* cngtim_ */

