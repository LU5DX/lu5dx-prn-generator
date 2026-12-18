/* ./voacapw/f2dis.f -- translated by f2c (version 20200916).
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
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

/* ###f2dis.for */
/* Subroutine */ int f2dis_(real *fmuf, real *ssn, real *clat, real *freq, 
	real *abb, real *sig)
{
    /* System generated locals */
    real r__1;

    /* Local variables */
    static integer i__, j;
    static real cl;
    static integer iz, icc, icl;

/* -------------------------------- */
/*          re-written 3/20/2009 by Greg Hand to modern Fortran */
/* -------------------------------- */

/*     THIS ROUTINE OBTAINS THE UPPER AND LOWER DECILE FOR THE F2 MUF */

/*     USES TABLES OF F2 MUF(3000)  (IE MUF FOR A DISTANCE OF 3000 KM) */

/* FMUF IS F2 MUF,MHZ. */
/* SSN  IS SUNSPOT NUMBER. */
/* CLAT IS GEOGRAPHIC LATITUDE, RADIANS. */
/* FREQ IS OPERATING FREQUENCY,MHZ. */
/* ABB  IS LOCAL MEAN TIME (HOURS)   SEE CLCK(K) */
/* SIG  IS STANDARD DEVIATION OF F2 MUF (NORMAL) */

    if (two_1.f2d[0] <= 0.f) {
/*  No ionospheric data - use classical values */
	*sig = *fmuf * .15f / 1.28155f;
	*sig = max(*sig,.001f);
	return 0;
    }
    cl = *clat * 57.29577f;
/*  convert to degrees */
    icc = *abb / 4.f + 1.55f;
/*  4 hour time blocks */
    if (icc > 6) {
	icc = 1;
    }
/*  make sure index is within limits */
    if (*freq <= *fmuf) {
	i__ = 8;
/*  lower decile */
    } else {
	i__ = 0;
/*  upper decile */
    }
    icl = 9.5f - abs(cl) / 10.f;
    if (icl < 1) {
	icl = 1;
    }
/*  limit index */
    if (icl > 8) {
	icl = 8;
    }
/*  limit index */
    iz = icl + i__;
    j = 2;
/*  50 < SSN <= 100 */
    if (*ssn <= 50.f) {
	j = 1;
    }
/*  SSN <=  50 */
    if (*ssn > 100.f) {
	j = 3;
    }
/*  SSN >  100 */
    if (cl <= 0.f) {
	j += 3;
    }
/*  Southern Hemisphere */
    *sig = (r__1 = *fmuf - two_1.f2d[iz + (j + icc * 6 << 4) - 113] * *fmuf, 
	    abs(r__1)) / 1.28f;
    if (*sig <= .001f) {
	*sig = .001f;
    }
    return 0;
} /* f2dis_ */

