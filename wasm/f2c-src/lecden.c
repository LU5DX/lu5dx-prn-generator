/* ./voacapw/lecden.f -- translated by f2c (version 20200916).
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
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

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

/* ###lecden.for */
/* Subroutine */ int lecden_(integer *k)
{
    /* System generated locals */
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal), exp(doublereal);

    /* Local variables */
    static real h__;
    static integer i__;
    static real z__, s1, hd;
    static integer ih;
    static real yb, hz, ys, fc1, fc2, hb2, hb1, fn1, fn2, ht1, fce, fnd, fne, 
	    alp, hte;
    static integer lin;
    static real asp, hex, fsq, fup, fnx, hup, htw, xup, hdif, flow, hlow, 
	    xlow, hiold, denom, fnval, xtail;

/* -------------------------------- */

/*     THIS ROUTINE GENERATES ELECTRON DENSITY PROFILE */

/*     ADD TOP BY EXTENDING HTR(50,3) AND FNSQ(50,3) */

/* .....RETURN IF EXTERNAL ELECTRON DENSITY PROFILE IS USED */
    for (i__ = 1; i__ <= 3; ++i__) {
	if (contrl_1.ielect[i__ - 1] <= 0) {
	    goto L90;
	} else {
	    goto L85;
	}
L85:
	return 0;
L90:
	;
    }
/* .....MUST CHECK ON F1 LAYER PARAMETERS FIRST */
    xlow = .8516f;
    hz = ron_1.hi[*k * 3 - 3] - ron_1.yi[*k * 3 - 3];
    xup = ron_1.fi[*k * 3 - 3] * .98f / ron_1.fi[*k * 3 - 1];
    hlow = hz + ron_1.yi[*k * 3 - 3] * ((real)sqrt((real)(1.f - xlow * xlow)) 
	    + 1.f);
    hte = ron_1.hi[*k * 3 - 3] + ron_1.yi[*k * 3 - 3];
    hb2 = ron_1.hi[*k * 3 - 1] - ron_1.yi[*k * 3 - 1];
    fce = ron_1.fi[*k * 3 - 3] * ron_1.fi[*k * 3 - 3];
    fc2 = ron_1.fi[*k * 3 - 1] * ron_1.fi[*k * 3 - 1];
/* .....VALLEY FILLED FROM (FLOW,HLOW) TO (FUP,HUP) */
    hup = hb2 + ron_1.yi[*k * 3 - 1] * (1.f - (real)sqrt((real)(1.f - xup * 
	    xup)));
    fup = xup * xup * fc2;
    flow = xlow * xlow * fce;
    asp = 0.f;
    if (hup - hlow <= 0.f) {
	goto L175;
    } else {
	goto L165;
    }
L165:
    asp = (fup - flow) / (hup - hlow);
L175:
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L215;
    } else {
	goto L185;
    }
L185:
    fc1 = ron_1.fi[*k * 3 - 2] * ron_1.fi[*k * 3 - 2];
    hb1 = ron_1.hi[*k * 3 - 2] - ron_1.yi[*k * 3 - 2];
    ht1 = ron_1.hi[*k * 3 - 2] + ron_1.yi[*k * 3 - 2];
/* .....HEIGHT OF F2 AT F1 CRITICAL FREQUENCY */
    htw = hb2 + ron_1.yi[*k * 3 - 1] * (1.f - (real)sqrt((real)(1.f - fc1 / 
	    fc2)));
/* ----- */
/* cc      WRITE(6,'(1h+)') */
/* ----- */
/* cc      IF (HTW - HI (2, K))190, 190, 205 */
    if (htw > ron_1.hi[*k * 3 - 2] + .001f) {
	goto L205;
    }
/* .....FORCE F1 AT CRITICAL FREQUENCY */
/* L190: */
    ys = htw - hb1;
    ys = max(1.f,ys);
/* .....SLOPE OF LINEAR F1 */
    s1 = fc1 / ys;
    hiold = ron_1.hi[*k * 3 - 2];
    ron_1.hi[*k * 3 - 2] = htw;
    ron_1.yi[*k * 3 - 2] = ys;
/* .....AVOID A SPURIOUS LAYER */
    if (hb2 - hb1 >= 0.f) {
	goto L195;
    } else {
	goto L194;
    }
L194:
    ron_1.yi[*k * 3 - 2] = ron_1.hi[*k * 3 - 2] - hb2;
    goto L205;
/* .....SET FLAG TO INDICATE LINEAR LAYER FOR F1 */
L195:
    lin = 1;
    mfac_1.fsecv[*k - 1] = (real)sqrt(flow);
/* Computing 2nd power */
    r__1 = ron_1.fi[*k * 3 - 3] / ron_1.fi[*k * 3 - 2];
    denom = 1.f - r__1 * r__1;
/* .....F1 LINE NOT TO OBSCURE E LAYER */
    denom = max(.17f,denom);
    yb = (ron_1.hi[*k * 3 - 2] - ron_1.hi[*k * 3 - 3]) / denom;
    if (ys - yb >= 0.f) {
	goto L401;
    } else {
	goto L402;
    }
/*  THIS  IS CCIR(1976) IF FI(2,K) = 1.7*FI(1,K) */
/* .....F1 PASSES THROUGH E NOSE */
L401:
    ys = yb;
    ron_1.yi[*k * 3 - 2] = ys;
    s1 = fc1 / ys;
    hb1 = ron_1.hi[*k * 3 - 3];
    goto L415;
L402:
/* .....TO FORCE CCIR (BRADLEY) SET */
/*     FI(2,K) = 1.7 * FI(1,K) */
/*     HI(2,K) = HTW */
/*     YI(2,K) = YB */
/*     HB1 = HI(1,K) */
/*     HT1 = HTW */
/*     S1  = FC1/YS */
L415:
    ht1 = htw;
    goto L215;
L205:
    lin = 0;
/* .....FORCE F1 ABOVE E LAYER */
/* Computing MIN */
    r__1 = ron_1.yi[*k * 3 - 2], r__2 = ron_1.hi[*k * 3 - 2] - ron_1.hi[*k * 
	    3 - 3] + 1.f;
    ron_1.yi[*k * 3 - 2] = min(r__1,r__2);
    mfac_1.fsecv[*k - 1] = -1.f;
L215:
/* .....D-REGION PROFILE - XTAIL MAY HAVE DIURNAL VARIATION. */
    hd = 70.f;
    xtail = .85f;
    hex = ron_1.hi[*k * 3 - 3] - xtail * ron_1.yi[*k * 3 - 3];
    fnx = 1.f - xtail * xtail;
/* .....SLOPE OF E IS SAME AS SLOPE OF V AT HEX */
    alp = (ron_1.hi[*k * 3 - 3] - hex) * 2.f / (fnx * ron_1.yi[*k * 3 - 3] * 
	    ron_1.yi[*k * 3 - 3]);
    fsq = fnx * (real)exp((real)(-alp * (hex - hd)));
    ron_1.htr[0] = hd;
    ron_1.htr[4] = hex;
    hdif = (ron_1.htr[4] - ron_1.htr[0]) * .25f;
    hdif = max(0.f,hdif);
    ron_1.htr[3] = ron_1.htr[4] - min(1.f,hdif);
    ron_1.htr[1] = ron_1.htr[0] + hdif;
    ron_1.htr[2] = (ron_1.htr[1] + ron_1.htr[3]) * .5f;
/*  E  BELOW NOSE */
    ron_1.htr[10] = ron_1.hi[*k * 3 - 3];
    hdif = (ron_1.htr[10] - ron_1.htr[4]) / 6.f;
    for (ih = 6; ih <= 10; ++ih) {
/* L100: */
	ron_1.htr[ih - 1] = ron_1.htr[ih - 2] + hdif;
    }
/*  E ABOVE  NOSE */
    ron_1.htr[16] = ron_1.hi[*k * 3 - 3] + ron_1.yi[*k * 3 - 3];
    hdif = (ron_1.htr[16] - ron_1.htr[10]) / 6.f;
    for (ih = 12; ih <= 16; ++ih) {
/* L105: */
	ron_1.htr[ih - 1] = ron_1.htr[ih - 2] + hdif;
    }
    ron_1.htr[10] = (ron_1.htr[9] + ron_1.htr[11]) * .5f;
    ron_1.htr[49] = ron_1.hi[*k * 3 - 1];
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L110;
    } else {
	goto L125;
    }
/*  F2  LAYER, NO F1 LAYER. */
L110:
    ron_1.htr[17] = ron_1.hi[*k * 3 - 1] - ron_1.yi[*k * 3 - 1];
    hdif = (ron_1.htr[49] - ron_1.htr[17]) / 32.f;
    for (ih = 19; ih <= 49; ++ih) {
/* L115: */
	ron_1.htr[ih - 1] = ron_1.htr[ih - 2] + hdif;
    }
    goto L155;
/*  F1 LAYER AND F2 LAYER */
L125:
    hb2 = ron_1.hi[*k * 3 - 1] - ron_1.yi[*k * 3 - 1];
    hb1 = ron_1.hi[*k * 3 - 2] - ron_1.yi[*k * 3 - 2] + 1e-5f;
    if (hb2 - hb1 <= 0.f) {
	goto L110;
    } else {
	goto L126;
    }
L126:
    ron_1.htr[17] = ron_1.hi[*k * 3 - 2] - ron_1.yi[*k * 3 - 2];
/* Computing MAX */
    r__1 = ron_1.htr[17], r__2 = ron_1.htr[16] + 1.f;
    ron_1.htr[17] = max(r__1,r__2);
    ron_1.htr[27] = ron_1.hi[*k * 3 - 2];
    hdif = (ron_1.htr[27] - ron_1.htr[17]) / 10.f;
    for (ih = 19; ih <= 27; ++ih) {
/* L135: */
	ron_1.htr[ih - 1] = ron_1.htr[ih - 2] + hdif;
    }
    hdif = (ron_1.htr[49] - ron_1.htr[27]) / 22.f;
    for (ih = 29; ih <= 49; ++ih) {
/* L145: */
	ron_1.htr[ih - 1] = ron_1.htr[ih - 2] + hdif;
    }
L155:
/* .....FORCE F1 ABOVE E LAYER */
/* Computing MAX */
    r__1 = ron_1.hi[*k * 3 - 3], r__2 = ron_1.hi[*k * 3 - 2] - ron_1.yi[*k * 
	    3 - 2];
    hb1 = max(r__1,r__2);
    for (ih = 1; ih <= 50; ++ih) {
	fnd = 0.f;
	fne = 0.f;
	fn1 = 0.f;
	fn2 = 0.f;
	fnval = 0.f;
	h__ = ron_1.htr[ih - 1];
	if (h__ - hlow <= 0.f) {
	    goto L245;
	} else {
	    goto L225;
	}
L225:
	if (h__ - hup >= 0.f) {
	    goto L245;
	} else {
	    goto L235;
	}
/* .....LINEAR VALLEY */
L235:
	fnval = fup + asp * (h__ - hup);
L245:
	if (h__ - hex >= 0.f) {
	    goto L255;
	} else {
	    goto L275;
	}
L255:
	if (h__ - hte <= 0.f) {
	    goto L260;
	} else {
	    goto L285;
	}
/* .....PARABOLIC E */
L260:
	z__ = (h__ - ron_1.hi[*k * 3 - 3]) / ron_1.yi[*k * 3 - 3];
	fne = fce * (1.f - z__ * z__);
	if (h__ - hex >= 0.f) {
	    goto L285;
	} else {
	    goto L275;
	}
/* .....EXPONENTIAL D-E */
L275:
	fnd = fce * fsq * (real)exp((real)(alp * (h__ - hd)));
L285:
	if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	    goto L345;
	} else {
	    goto L290;
	}
L290:
	if (hb1 - h__ <= 0.f) {
	    goto L295;
	} else {
	    goto L345;
	}
L295:
	if (h__ - ht1 <= 0.f) {
	    goto L300;
	} else {
	    goto L345;
	}
L300:
	if (lin <= 0) {
	    goto L305;
	} else {
	    goto L335;
	}
L305:
	z__ = (h__ - ron_1.hi[*k * 3 - 2]) / ron_1.yi[*k * 3 - 2];
/* .....PARABOLIC F1 */
	fn1 = fc1 * (1.f - z__ * z__);
	goto L345;
/* .....LINEAR F1 */
L335:
	fn1 = s1 * (h__ - (ron_1.hi[*k * 3 - 2] - ron_1.yi[*k * 3 - 2]));
L345:
	if (hb2 - h__ <= 0.f) {
	    goto L355;
	} else {
	    goto L365;
	}
L355:
	z__ = (h__ - ron_1.hi[*k * 3 - 1]) / ron_1.yi[*k * 3 - 1];
/* .....PARABOLIC F2 */
	fn2 = fc2 * (1.f - z__ * z__);
L365:
/* Computing MAX */
	r__1 = max(fnd,fne), r__1 = max(r__1,fnval), r__1 = max(r__1,fn1);
	ron_1.fnsq[ih - 1] = max(r__1,fn2);
/* .....USE THE MAXIMUM */
/* L375: */
    }
    return 0;
} /* lecden_ */

