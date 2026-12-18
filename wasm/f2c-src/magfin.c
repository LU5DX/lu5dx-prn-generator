/* ./voacapw/magfin.f -- translated by f2c (version 20200916).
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

/* ###magfin.for */
/* Subroutine */ int magfin_(real *pos, real *une)
{
    /* Initialized data */

    static real p[49]	/* was [7][7] */ = { 1.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f };
    static real dp[49]	/* was [7][7] */ = { 0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f };
    static real sp[7] = { 0.f };
    static real cp[7] = { 1.f };
    static real ct[49]	/* was [7][7] */ = { 0.f,0.f,.33333333f,.26666667f,
	    .25714286f,.25396825f,.25252525f,0.f,0.f,0.f,.2f,.22857142f,
	    .23809523f,.24242424f,0.f,0.f,0.f,0.f,.14285714f,.19047619f,
	    .21212121f,0.f,0.f,0.f,0.f,0.f,.11111111f,.16161616f,0.f,0.f,0.f,
	    0.f,0.f,0.f,.09090909f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    0.f,0.f,0.f,0.f };
    static real g[49]	/* was [7][7] */ = { 0.f,.304112f,.024035f,-.031518f,
	    -.041794f,.016256f,-.019523f,0.f,.021474f,-.051253f,.06213f,
	    -.045298f,-.034407f,-.004853f,0.f,0.f,-.013381f,-.024898f,
	    -.021795f,-.019447f,.003212f,0.f,0.f,0.f,-.006496f,.007008f,
	    -6.08e-4f,.021413f,0.f,0.f,0.f,0.f,-.002044f,.002775f,.001051f,
	    0.f,0.f,0.f,0.f,0.f,6.97e-4f,2.27e-4f,0.f,0.f,0.f,0.f,0.f,0.f,
	    .001115f };
    static real h__[49]	/* was [7][7] */ = { 0.f,0.f,0.f,0.f,0.f,0.f,0.f,0.f,
	    -.057989f,.033124f,.01487f,-.011825f,-7.96e-4f,-.005758f,0.f,0.f,
	    -.001579f,-.004075f,.010006f,-.002f,-.008735f,0.f,0.f,0.f,2.1e-4f,
	    4.3e-4f,.004597f,-.003406f,0.f,0.f,0.f,0.f,.001385f,.002421f,
	    -1.18e-4f,0.f,0.f,0.f,0.f,0.f,-.001218f,-.001116f,0.f,0.f,0.f,0.f,
	    0.f,0.f,-3.25e-4f };
    static real rd = 1.56905124f;
    static real hc = 6371200.f;

    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    double sin(doublereal), sqrt(doublereal), cos(doublereal);

    /* Local variables */
    static real c__;
    static integer m, n;
    static real s, p1, p2, bn, ar, bv, fn, fm, ts, phi, aor[7], bphi, sump, 
	    sumr, sumt;

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES THE MAGNETIC FIELD VECTORS */

/*     POS IS THE GEOGRAPHIC POSITION VECTOR OF WHERE THE MAGNETIC */
/*     FIELD IS TO BE EVALUATED WHERE */
/*     POS(1) IS THE GEOGRAPHIC LATITUDE (RADIANS) "+" IS NORTH */
/*     POS(2) IS THE GEOGRAPHIC LONGITUDE (RADIANS) 0 TO 2PI EAST */
/*     POS(3) IS HEIGHT (IN METERS) */

/*     UNE IS THE MAGNETIC FIELD VECTOR WHERE */
/*     UNE(1) IS THE VERTICAL (UP) COMPONENT */
/*     UNE(2) IS THE NORTH COMPONENT */
/*     UNE(3) IS THE EAST COMPONENT */
/*     NOTE THAT THIS IS A LEFT-HANDED COORDINATE SYSTEM */

/*     FOR FURTHER INFORMATION SEE */
/*     NASA REPORT NO. TMX-55105 (OCT. 1964) BY J. C. CAIN, S. HENDRICKS, */
/*        W. E. DANIELS, D. C. JENSEN FOR THEORETICAL DETAILS. */
/*     JOURNAL OF GEOPHYSICAL RESEARCH, VOL. 67, NO. 9, PP. 3568-3569, */
/*        AUGUST, 1962, FOR THE JENSEN AND CAIN GAUSSIAN NORMALIZED */
/*        MAGNETIC FIELD COEFFICIENTS FOR EPOCH 1960. */

    /* Parameter adjustments */
    --une;
    --pos;

    /* Function Body */
    p2 = pos[2];
    p1 = pos[1];
    if ((r__1 = p1 - rd) < 0.f) {
	goto L105;
    } else if (r__1 == 0) {
	goto L115;
    } else {
	goto L100;
    }
L100:
    p1 = rd;
    p2 = 0.f;
    goto L115;
L105:
    if (p1 + rd >= 0.f) {
	goto L115;
    } else {
	goto L110;
    }
L110:
    p1 = -rd;
    p2 = 0.f;
L115:
    phi = p2;
    ar = hc / (hc + pos[3]);
    c__ = (real)sin(p1);
    s = (real)sqrt((real)(cp[0] - c__ * c__));
    sp[1] = (real)sin(phi);
    cp[1] = (real)cos(phi);
    aor[0] = ar * ar;
    aor[1] = aor[0] * ar;
    for (m = 3; m <= 7; ++m) {
	sp[m - 1] = sp[1] * cp[m - 2] + cp[1] * sp[m - 2];
	cp[m - 1] = cp[1] * cp[m - 2] - sp[1] * sp[m - 2];
/* L120: */
	aor[m - 1] = ar * aor[m - 2];
    }
    bv = 0.f;
    bn = bv;
    bphi = bv;
    for (n = 2; n <= 7; ++n) {
	fn = (real) n;
	sumr = 0.f;
	sumt = sumr;
	sump = sumt;
	if (n < 1) {
	    goto L150;
	}
	i__1 = n;
	for (m = 1; m <= i__1; ++m) {
	    if (n - m != 0) {
		goto L130;
	    } else {
		goto L125;
	    }
L125:
	    p[n + n * 7 - 8] = s * p[n - 1 + (n - 1) * 7 - 8];
	    dp[n + n * 7 - 8] = s * dp[n - 1 + (n - 1) * 7 - 8] + c__ * p[n - 
		    1 + (n - 1) * 7 - 8];
	    goto L135;
L130:
	    if (n - 2 != 0) {
		goto L134;
	    } else {
		goto L132;
	    }
L132:
	    p[1] = c__;
	    dp[1] = -s;
	    goto L135;
L134:
	    p[n + m * 7 - 8] = c__ * p[n - 1 + m * 7 - 8] - ct[n + m * 7 - 8] 
		    * p[n - 2 + m * 7 - 8];
	    dp[n + m * 7 - 8] = c__ * dp[n - 1 + m * 7 - 8] - s * p[n - 1 + m 
		    * 7 - 8] - ct[n + m * 7 - 8] * dp[n - 2 + m * 7 - 8];
L135:
	    fm = (real) (m - 1);
	    ts = g[n + m * 7 - 8] * cp[m - 1] + h__[n + m * 7 - 8] * sp[m - 1]
		    ;
	    sumr += p[n + m * 7 - 8] * ts;
	    sumt += dp[n + m * 7 - 8] * ts;
/* L140: */
	    sump += fm * p[n + m * 7 - 8] * (-g[n + m * 7 - 8] * sp[m - 1] + 
		    h__[n + m * 7 - 8] * cp[m - 1]);
	}
L150:
	bv += aor[n - 1] * fn * sumr;
	bn -= aor[n - 1] * sumt;
/* L145: */
	bphi -= aor[n - 1] * sump;
    }
    une[1] = -bv;
    une[2] = bn;
    une[3] = -bphi / s;
    return 0;
} /* magfin_ */

