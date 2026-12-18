/* ./voacapw/sang.f -- translated by f2c (version 20200916).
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
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

/* ###sang.for */
/* Subroutine */ int sang_(void)
{
    /* Initialized data */

    static integer nangx[8] = { 40,34,29,24,19,14,12,9 };

    static integer ia, id, iang;

/* -------------------------------- */

/*     THIS ROUTINE RESTRICTS THE PRELIMINARY CALCULATIONS */
/*     RESTRICT ANGLE SCAN BY DISTANCE, BUT IF USER INSISTS ON HIGHER */
/*     ANGLES THAN REASONABLE CHECK AMIND. */


/*     THESE MUST BE COORDINATED WITH ANG(40) IN COMMON/RAYS/ */

/*        DISTANCE            MAXIMUM ANGLE */

/*     .LT. 2000KM                 89.99 */
/*     2000 TO 4000KM              60. */
/*     4000 TO 6000KM              48. */
/*     6000 TO 8000KM              38. */
/*     8000 TO 10000KM             28. */
/*     10000 TO 12000KM            18. */
/*     12000 TO 14000KM            14. */
/*     .GE. 14000KM                8. */

/*     REFLECTRIX TABLE WILL BE CALCULATED ONLY UP TO THESE ANGLES */

    id = don_1.gcdkm / 2e3f + 1.f;
    id = min(id,8);
    iang = nangx[id - 1];
    if (don_1.amind <= 0.f) {
	goto L120;
    } else {
	goto L100;
    }
L100:
    if (rays_1.ang[iang - 1] - 10.f - don_1.amind >= 0.f) {
	goto L120;
    } else {
	goto L105;
    }
L105:
    for (ia = 1; ia <= 40; ++ia) {
	iang = ia;
	if (rays_1.ang[iang - 1] - 8.5f - don_1.amind >= 0.f) {
	    goto L120;
	} else {
	    goto L110;
	}
L110:
/* L115: */
	;
    }
L120:
    rays_1.nang = iang;
    return 0;
} /* sang_ */

