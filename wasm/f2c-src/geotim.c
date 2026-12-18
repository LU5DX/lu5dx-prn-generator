/* ./voacapw/geotim.f -- translated by f2c (version 20200916).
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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* Table of constant values */

static integer c_n1 = -1;
static integer c__1 = 1;

/* ###geotim.for */
/* Subroutine */ int geotim_(integer *jt)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer ii;
    static real ckc, temp, dummy, cngday;
    extern real cngtim_(real *, real *, integer *);

/* -------------------------------- */

/*     THIS ROUTINE CALLS FUNCTION CNGTIM TO CONVERT FROM UT TO LMT, ETC. */

    ckc = (real) (*jt);
/* .....I!ITIM IS SPECIFIED ON THE "TIME" CONTROL CARD. */
/* .....IF ITIM .LT.0 USE LMT SO CALCULATE UT HERE */
    if (time_1.itim >= 0) {
	goto L130;
    } else {
	goto L120;
    }
/* .....LMT AT TRANSMITTER */
L120:
    temp = ckc;
    dummy = don_1.tlong * con_1.r2d;
    cngday = (real)cngtim_(&ckc, &dummy, &c_n1);
    time_1.gmt = ckc;
    goto L140;
/* .....GMT AT TRANSMITTER */
L130:
    time_1.gmt = ckc;
    dummy = don_1.tlong * con_1.r2d;
    cngday = (real)cngtim_(&ckc, &dummy, &c__1);
    temp = ckc;
L140:
    time_1.it = time_1.gmt;
    if (time_1.it <= 0) {
	goto L150;
    } else {
	goto L160;
    }
L150:
    time_1.it = 24;
L160:
    time_1.utime[time_1.it - 1] = time_1.gmt;
    time_1.xlmt[time_1.it - 1] = temp;
/* .....LMT AT RECEIVER */
    ckc = time_1.gmt;
    dummy = don_1.rlong * con_1.r2d;
    cngday = (real)cngtim_(&ckc, &dummy, &c__1);
    time_1.gmtr = ckc;
/* .....LMT AT SAMPLE POINTS */
    if (ron_1.km <= 0) {
	goto L190;
    } else {
	goto L170;
    }
L170:
    i__1 = ron_1.km;
    for (ii = 1; ii <= i__1; ++ii) {
	ckc = time_1.gmt;
	dummy = ron_1.clong[ii - 1] * con_1.r2d;
	cngday = (real)cngtim_(&ckc, &dummy, &c__1);
/* L180: */
	geog_1.clck[ii - 1] = ckc;
    }
L190:
    return 0;
} /* geotim_ */

