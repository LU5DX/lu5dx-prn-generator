/* ./voacapw/ionset.f -- translated by f2c (version 20200916).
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

/* ###ionset.for */
/* Subroutine */ int ionset_(void)
{
    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Local variables */
    static integer i__, k;
    static real hdif;

/* -------------------------------- */

/*     THIS ROUTINE CHECKS THE CONSISTANCY OF THE IONOSPHERIC PARAMETERS. */
/*     IT ALSO PLACES THE PARAMETERS INTO PROPER SLOTS USING THE */
/*     TRADITIONAL RULE (IE. TAKE THE E LAYER FROM THE CLOSEST SAMPLE */
/*     AREA AND THE F LAYER FROM THE FURTHER SAMPLE AREA.) */

    if (ron_1.km - 1 <= 0) {
	goto L105;
    } else {
	goto L110;
    }
L105:
    ron_1.kfx = 1;
    goto L125;
L110:
    if (ron_1.km - 3 <= 0) {
	goto L115;
    } else {
	goto L120;
    }
L115:
    ron_1.kfx = 2;
    ron_1.fi[2] = ron_1.fi[5];
    ron_1.yi[2] = ron_1.yi[5];
    ron_1.hi[2] = ron_1.hi[5];
    ron_1.fi[3] = ron_1.fi[6];
    ron_1.yi[3] = ron_1.yi[6];
    ron_1.hi[3] = ron_1.hi[6];
    ron_1.fi[4] = ron_1.fi[7];
    ron_1.yi[4] = ron_1.yi[7];
    ron_1.hi[4] = ron_1.hi[7];
    goto L125;
L120:
    ron_1.kfx = 3;
    ron_1.fi[2] = ron_1.fi[5];
    ron_1.yi[2] = ron_1.yi[5];
    ron_1.hi[2] = ron_1.hi[5];
    for (i__ = 1; i__ <= 3; ++i__) {
	ron_1.fi[i__ + 2] = ron_1.fi[i__ + 5];
	ron_1.yi[i__ + 2] = ron_1.yi[i__ + 5];
/* L122: */
	ron_1.hi[i__ + 2] = ron_1.hi[i__ + 5];
    }
    ron_1.fi[6] = ron_1.fi[12];
    ron_1.yi[6] = ron_1.yi[12];
    ron_1.hi[6] = ron_1.hi[12];
    ron_1.fi[7] = ron_1.fi[13];
    ron_1.yi[7] = ron_1.yi[13];
    ron_1.hi[7] = ron_1.hi[13];
    ron_1.fi[8] = ron_1.fi[11];
    ron_1.yi[8] = ron_1.yi[11];
    ron_1.hi[8] = ron_1.hi[11];
L125:
    if (ron_1.kfx < 1) {
	goto L165;
    }
    i__1 = ron_1.kfx;
    for (k = 1; k <= i__1; ++k) {
	if (ron_1.fi[k * 3 - 2] <= 0.f) {
	    goto L150;
	} else {
	    goto L130;
	}
/*  CHECK  E-F1 CRITICALS */
L130:
	if (ron_1.fi[k * 3 - 2] - ron_1.fi[k * 3 - 3] - .2f <= 0.f) {
	    goto L135;
	} else {
	    goto L140;
	}
L135:
	ron_1.fi[k * 3 - 2] = 0.f;
	ron_1.yi[k * 3 - 2] = 0.f;
	ron_1.hi[k * 3 - 2] = 0.f;
	goto L150;
/*     CHECK  F1-F2 CRITICALS */
L140:
	if (ron_1.fi[k * 3 - 1] - ron_1.fi[k * 3 - 2] - .2f <= 0.f) {
	    goto L135;
	} else {
	    goto L145;
	}
L145:
	hdif = ron_1.hi[k * 3 - 2] - ron_1.hi[k * 3 - 3] + 1.f;
/* Computing MIN */
	r__1 = ron_1.hi[k * 3 - 2], r__2 = ron_1.hi[k * 3 - 1];
	ron_1.hi[k * 3 - 2] = min(r__1,r__2);
L150:
	hdif = ron_1.hi[k * 3 - 1] - ron_1.hi[k * 3 - 3] - 2.f;
/* Computing MIN */
	r__1 = ron_1.yi[k * 3 - 1];
	ron_1.yi[k * 3 - 1] = min(r__1,hdif);
/* L155: */
    }
L165:
    return 0;
} /* ionset_ */

