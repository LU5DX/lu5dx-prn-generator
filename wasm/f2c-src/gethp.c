/* ./voacapw/gethp.f -- translated by f2c (version 20200916).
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
    real wt[20], xt[20];
    integer nt, npl;
    real xnpl, twdiv;
} datr_;

#define datr_1 datr_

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

/* ###gethp.for */
/* Subroutine */ int gethp_(real *fxx, real *hpx, real *htx)
{
    /* System generated locals */
    integer i__1, i__2;
    real r__1;

    /* Builtin functions */
    double pow_ri(real *, integer *), sqrt(doublereal);

    /* Local variables */
    static integer ib, ig, ih;
    static real fr, hp, ht, zg, zi, ysq, hrmz, ymup, zmup;

/* -------------------------------- */

/*     THIS ROUTINE PERFORMS GAUSSIAN INTEGRATION FOR THE VIRTUAL HEIGHTS */
/*     (SEE SUBROUTINE IONMUF FOR SETTING OF DATA) */

    fr = *fxx * *fxx;
/* .....FIRST FIND THE TRUE HEIGHT BY INTERPOLATION */
    if (fr - ron_1.fnsq[0] <= 0.f) {
	goto L435;
    } else {
	goto L445;
    }
L435:
    *htx = ron_1.htr[0];
    *hpx = *htx;
    return 0;
L445:
    for (ih = 1; ih <= 49; ++ih) {
	if ((r__1 = ron_1.fnsq[ih - 1] - ron_1.fnsq[ih]) < 0.f) {
	    goto L465;
	} else if (r__1 == 0) {
	    goto L455;
	} else {
	    goto L480;
	}
L455:
	if (fr - ron_1.fnsq[ih - 1] != 0.f) {
	    goto L490;
	} else {
	    goto L460;
	}
L460:
	ht = ron_1.htr[ih - 1];
	goto L495;
L465:
	if (ron_1.fnsq[ih - 1] - fr <= 0.f) {
	    goto L470;
	} else {
	    goto L475;
	}
L470:
	if (fr - ron_1.fnsq[ih] >= 0.f) {
	    goto L490;
	} else {
	    goto L475;
	}
L475:
	ht = ron_1.htr[ih - 1] + (fr - ron_1.fnsq[ih - 1]) * (ron_1.htr[ih] - 
		ron_1.htr[ih - 1]) / (ron_1.fnsq[ih] - ron_1.fnsq[ih - 1]);
	goto L495;
L480:
	if (ron_1.fnsq[ih - 1] - fr >= 0.f) {
	    goto L485;
	} else {
	    goto L490;
	}
L485:
	if (fr - ron_1.fnsq[ih] <= 0.f) {
	    goto L490;
	} else {
	    goto L475;
	}
L490:
	;
    }
    ht = ron_1.htr[49];
L495:
/* .....END OF TRUE HEIGHT CALCULATION */
    hp = 0.f;
    ht -= ron_1.htr[0];
    hrmz = ht * datr_1.twdiv * datr_1.xnpl;
    if (datr_1.nt < 1) {
	goto L665;
    }
/* .....BEGINNING OF GAUSSIAN INTEGRATION */
    i__1 = datr_1.nt;
    for (ig = 1; ig <= i__1; ++ig) {
	zg = 1.f - datr_1.xt[ig - 1];
/* .....TRANSLATION TO (-1,1) FROM (0,HT) NEED NOT BE LINEAR */
	zi = ht * (1.f - datr_1.twdiv * (real)pow_ri(&zg, &datr_1.npl)) + 
		ron_1.htr[0];
	ib = -1;
	goto L535;
L500:
	ysq /= fr;
	ysq = min(ysq,.9999f);
	ymup = 1.f / (real)sqrt((real)(1.f - ysq));
	i__2 = datr_1.npl - 1;
	ymup *= (real)pow_ri(&zg, &i__2);
	zg = datr_1.xt[ig - 1] + 1.f;
	zi = ht * (1.f - datr_1.twdiv * (real)pow_ri(&zg, &datr_1.npl)) + 
		ron_1.htr[0];
	ib = 1;
	goto L535;
L505:
	ysq /= fr;
	ysq = min(ysq,.9999f);
	zmup = 1.f / (real)sqrt((real)(1.f - ysq));
	i__2 = datr_1.npl - 1;
	zmup *= (real)pow_ri(&zg, &i__2);
	goto L635;
/* .....BEGIN INTERPOLATION FOR PLASMA FREQUENCY SQUARED */
L535:
	if (zi - ron_1.htr[0] <= 0.f) {
	    goto L545;
	} else {
	    goto L555;
	}
L545:
	ysq = ron_1.fnsq[0];
	goto L625;
L555:
	for (ih = 1; ih <= 49; ++ih) {
	    if ((r__1 = ron_1.htr[ih - 1] - ron_1.htr[ih]) < 0.f) {
		goto L585;
	    } else if (r__1 == 0) {
		goto L565;
	    } else {
		goto L605;
	    }
L565:
	    if (zi - ron_1.htr[ih - 1] != 0.f) {
		goto L615;
	    } else {
		goto L575;
	    }
L575:
	    ysq = ron_1.fnsq[ih - 1];
	    goto L625;
L585:
	    if (ron_1.htr[ih - 1] - zi <= 0.f) {
		goto L595;
	    } else {
		goto L600;
	    }
L595:
	    if (zi - ron_1.htr[ih] >= 0.f) {
		goto L615;
	    } else {
		goto L600;
	    }
L600:
	    ysq = ron_1.fnsq[ih - 1] + (zi - ron_1.htr[ih - 1]) * (ron_1.fnsq[
		    ih] - ron_1.fnsq[ih - 1]) / (ron_1.htr[ih] - ron_1.htr[ih 
		    - 1]);
	    goto L625;
L605:
	    if (ron_1.htr[ih - 1] - zi >= 0.f) {
		goto L610;
	    } else {
		goto L615;
	    }
L610:
	    if (zi - ron_1.htr[ih] <= 0.f) {
		goto L615;
	    } else {
		goto L600;
	    }
L615:
	    ;
	}
	ysq = ron_1.fnsq[49];
/* .....END OF INTERPOLATION FOR PLASMA FREQUENCY SQUARED */
L625:
	if (ib <= 0) {
	    goto L500;
	} else {
	    goto L505;
	}
L635:
	hp += datr_1.wt[ig - 1] * (ymup + zmup);
    }
/* .....END OF GAUSSIAN INTEGRATION FOR VIRTUAL HEIGHTS */
L665:
/* .....HPX IS THE VIRTUAL HEIGHT */
/* .....HTX IS THE TRUE HEIGHT */
    *hpx = ron_1.htr[0] + hrmz * hp;
    *htx = ron_1.htr[0] + ht;
    return 0;
} /* gethp_ */

