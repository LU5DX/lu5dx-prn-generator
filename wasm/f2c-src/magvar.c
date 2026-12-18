/* ./voacapw/magvar.f -- translated by f2c (version 20200916).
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
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

/* ###magvar.for */
/* Subroutine */ int magvar_(real *cenlat, real *cenlg, integer *ii, real *
	clg)
{
    /* Builtin functions */
    double sqrt(doublereal), cos(doublereal), atan(doublereal);

    /* Local variables */
    static real x, c360, gob, hhm, une[3], tmp, pos[3];
    extern /* Subroutine */ int magfin_(real *, real *);

/* -------------------------------- */

/*     ROUTINE TO EVALUATE RAWER MAGNETIC DIP ANGLE AND GYROFREQUENCY */

/* CYCEN IS SUN ZENITH ANGLE, RADIANS. */
/* II IS SAMPLE AREA */


/* CENLAT IS GEOGRAPHIC LATITUDE, RADIANS, OF SAMPLE AREA. */
/* CENLG IS GEOGRAPHIC LONGITUDE. - IS WEST, + IS EAST */
/* II IS SAMPLE AREA.,1 TO 5. */
/* CLG IS GEOGRAPHIC  EAST LONGITUDE. */

    c360 = con_1.d2r * 360.f;
    if (*cenlg >= 0.f) {
	goto L105;
    } else {
	goto L100;
    }
/* .....CHANGE TO EAST LONGITUDE */
L100:
    *clg = c360 + *cenlg;
    goto L110;
L105:
    *clg = *cenlg;
/* .....POS(1) IS LATITUDE, POS(2) IS LONGITUDE AND POS(3) IS HEIGHT 300KM */
L110:
    pos[0] = *cenlat;
    pos[1] = *clg;
    pos[2] = 3e5f;
/* .....EVALUATE THE MAGNETIC FIELD VECTORS */
    magfin_(pos, une);
    hhm = (real)sqrt((real)(une[0] * une[0] + une[1] * une[1] + une[2] * une[
	    2]));
/* .....GYZ(II) IS THE GYROFREQUENCY */
    geog_1.gyz[*ii - 1] = hhm * 2.8f;
    tmp = une[1] * une[1] + une[2] * une[2];
    gob = (real)cos(*cenlat);
    if (gob <= 1e-6f) {
	gob = 1e-6f;
    }
    x = (real)atan((real)((real)atan((real)(-une[0] / (real)sqrt(tmp))) / (
	    real)sqrt(gob)));
    geog_1.gmdip[*ii - 1] = x;
/* .....GMDIP(II) IS THE RAWER MAGNETIC DIP ANGLE */
    return 0;
} /* magvar_ */

