/* ./voacapw/alosfv.f -- translated by f2c (version 20200916).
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

struct {
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

/* ###alosfv.for */
/* Subroutine */ int alosfv_(integer *k)
{
    /* Initialized data */

    static real a[3] = { .2f,.1f,.1f };

    /* System generated locals */
    real r__1, r__2;

    /* Builtin functions */
    double exp(doublereal);

    /* Local variables */
    static real cf;
    static integer ih;
    static real hm[2], hz, htm, htp, zexp;

/* -------------------------------- */

/*     THIS ROUTINE COMPUTES THE DEVIATIVE LOSS FACTOR */

/*     THIS IS ZERO EXCEPT FOR THOSE MODES COMING FROM HEIGHTS ABOVE THAT */
/*     CORRESPONDING TO THE MUF (HIGH ANGLE MODES) */
/*     THE ADJUSTMENT IS BASED ON A THEORETICAL EQUATION */
/*     THE LOSS IS PROPORTIONAL TO THE PRODUCT OF THE AVERAGE COLLISION */
/*     FREQUENCY AND THE DIFFERENCE BETWEEN THE GROUP PATH AND THE */
/*     PHASE PATH BUT IS NORMALIZED TO THE LOSS EQUATION */

/*  E LAYER */
    hm[0] = mufs_1.hpmuf[0] - mufs_1.htmuf[0];
    hz = ron_1.hi[*k * 3 - 3] - ron_1.yi[*k * 3 - 3];
    for (ih = 1; ih <= 10; ++ih) {
	if (ron_1.htrue[ih + *k * 30 - 31] - mufs_1.htmuf[0] <= 0.f) {
	    goto L100;
	} else {
	    goto L102;
	}
L100:
	ron_1.afac[ih + *k * 30 - 31] = 0.f;
	goto L105;
/* .....COLLISION FREQUENCY TERM ADJUSTMENT FACTOR */
L102:
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 3];
	zexp = max(zexp,-10.f);
	cf = a[0] * (real)exp(zexp);
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[0]);
L105:
	;
    }
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L115;
    } else {
	goto L140;
    }
L115:
/*   F2 LAYER WITH NO F1 LEDGE */


/* .....CONTINUITY AT E TO F2 CUSP */
    a[1] = cf;
    hz = ron_1.htrue[*k * 30 - 20];
    hm[1] = ron_1.hprim[*k * 30 - 18] - ron_1.htrue[*k * 30 - 18];
    for (ih = 11; ih <= 12; ++ih) {
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 1];
	zexp = max(zexp,-10.f);
	cf = a[1] * (real)exp(zexp);
	cf = max(cf,.05f);
/* L120: */
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
    }
    ron_1.afac[*k * 30 - 18] = 0.f;
    a[2] = .1f;
    hm[1] = mufs_1.hpmuf[2] - mufs_1.htmuf[2];
    for (ih = 14; ih <= 30; ++ih) {
	if (ron_1.htrue[ih + *k * 30 - 31] - mufs_1.htmuf[2] <= 0.f) {
	    goto L125;
	} else {
	    goto L130;
	}
L125:
	ron_1.afac[ih + *k * 30 - 31] = 0.f;
	goto L135;
L130:
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 1];
	zexp = max(zexp,-10.f);
	cf = a[2] * (real)exp(zexp);
/* .....FORCE THE MINIMUM VALUE OF CF TO BE NO LESS THAN 0.5 */
	cf = max(cf,.5f);
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
L135:
	;
    }
    goto L200;
L140:
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L115;
    } else {
	goto L145;
    }
L145:
/*  F1  LAYER */
/* .....CONTINUITY AT E TO F1 CUSP */
    a[1] = cf;
    hz = ron_1.htrue[*k * 30 - 20];
    hm[1] = ron_1.hprim[*k * 30 - 18] - ron_1.htrue[*k * 30 - 18];
    for (ih = 11; ih <= 12; ++ih) {
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 2];
	zexp = max(zexp,-10.f);
	cf = a[1] * (real)exp(zexp);
	cf = max(cf,.05f);
/* L150: */
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
    }
    ron_1.afac[*k * 30 - 18] = 0.f;
    a[1] = .1f;
    htm = mufs_1.htmuf[1];
    htp = mufs_1.hpmuf[1];
    hm[1] = htp - htm;
    for (ih = 14; ih <= 20; ++ih) {
	if (ron_1.htrue[ih + *k * 30 - 31] - htm <= 0.f) {
	    goto L155;
	} else {
	    goto L160;
	}
L155:
	ron_1.afac[ih + *k * 30 - 31] = 0.f;
	goto L165;
L160:
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 2];
	zexp = max(zexp,-10.f);
	cf = a[2] * (real)exp(zexp);
	cf = max(cf,.05f);
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
L165:
	;
    }
/*  F2 LAYER WITH F1 LEDGE */
/* .....FORCES CONTINUITY AT F1 TO F2 LAYER */
    a[2] = cf;
    hz = ron_1.htrue[*k * 30 - 10];
    hm[1] = ron_1.hprim[*k * 30 - 8] - ron_1.htrue[*k * 30 - 8];
    for (ih = 21; ih <= 22; ++ih) {
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 1];
	zexp = max(zexp,-10.f);
	cf = a[2] * (real)exp(zexp);
	cf = max(.05f,cf);
/* L170: */
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
    }
    ron_1.afac[*k * 30 - 8] = 0.f;
    a[2] = .1f;
    htm = mufs_1.htmuf[2];
    htp = mufs_1.hpmuf[2];
    hm[1] = htp - htm;
    for (ih = 24; ih <= 30; ++ih) {
	if (ron_1.htrue[ih + *k * 30 - 31] - htm <= 0.f) {
	    goto L175;
	} else {
	    goto L180;
	}
L175:
	ron_1.afac[ih + *k * 30 - 31] = 0.f;
	goto L185;
L180:
	zexp = (ron_1.htrue[ih + *k * 30 - 31] - hz) * -2.f / ron_1.yi[*k * 3 
		- 1];
	zexp = max(zexp,-10.f);
	cf = a[2] * (real)exp(zexp);
	cf = max(cf,.05f);
	ron_1.afac[ih + *k * 30 - 31] = cf * (ron_1.hprim[ih + *k * 30 - 31] 
		- ron_1.htrue[ih + *k * 30 - 31] - hm[1]);
L185:
	;
    }
L200:
/*     HPMUF HAS ADDED CORRECTION ALREADY */
    for (ih = 1; ih <= 30; ++ih) {
/* Computing MAX */
	r__1 = 0.f, r__2 = ron_1.afac[ih + *k * 30 - 31];
	ron_1.afac[ih + *k * 30 - 31] = max(r__1,r__2);
/* L205: */
    }
    return 0;
} /* alosfv_ */

