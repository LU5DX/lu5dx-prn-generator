/* ./voacapw/genfam.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static doublereal c_b2 = 2.;
static real c_b5 = 20.f;

/* # genfam.f */
/* -------------------------------- */
/* Subroutine */ int genfam_(real *y2, integer *iblk, real *freq, real *z__, 
	real *fa, real *dua, real *dla, real *dms, real *dus, real *dls)
{
    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    double r_lg10(real *), pow_dd(doublereal *, doublereal *);

    /* Local variables */
    static integer i__, j;
    static real u, v[5], x, y, u1, cz, px, pz;
    static integer ibk, kop;

/* ********************************************************************** */
/*          Re-written 3.June.93 by Greg Hand because previous version was */
/*          really incorrect. It made an attempt to limit Sigma Fam (DMS) */
/*          to a 10 MHz frequency, but the indicies I and J became */
/*          confused, and the result was not correct. Ironically, */
/*          Sigma Fam was the only result that was computed correctly. */
/*          DUA, DLA, DUS, DLS were all incorrect.  This current */
/*          version should limit DMS to 10 MHz and the others to 20 MHz */
/*          because their curves end at 20 MHz. Unfortunately, this error */
/*          has probably existed since time began, and it may take a */
/*          while for this corrected version to propagate into all version */
/*          that exist. The magnitude of the errors in DUA, DLA, DUS, DLS */
/*          could approach +/- 4dB at 20MHz.  However, for use in */
/*          propagation prediction programs such as IONCAP, these errors */
/*          are almost unnoticable because Atmospheric Noise is not */
/*          the driving force at HF frequencies. */
/* ********************************************************************** */
/*          INPUTs: */
/*              Y2 = latitude of point of interest */
/*                   only cares if + or - to flip Northern/Southern Hemisphere */
/*              IBLK = time block of interest (local time 1=0000-0400) */
/*              FREQ = Frequency in MHz */
/*              Z = 1 MHz Fam value */
/* ********************************************************************** */
/*          OUTPUTs: */
/*              FA = Frequency variation of Fam */
/*              DUA = Du = ratio of upper decile to median value (Fam) */
/*              DLA = Dl = ratio of median value (Fam) to lower decile */
/*              DMS = Sigma Fam = standard deviation of values of Fam */
/*              DUS = Sigma Du  = standard deviation of values of Du */
/*              DLS = Sigma Dl  = standard deviation of values of Dl */
/* ********************************************************************** */
/* -------------------------------- */

/*     GENFAM CALCULATES THE FREQUENCY DEPENDENCE OF THE ATMOSPHERIC */
/*     NOISE AND GETS DECILES AND PREDICTION ERRORS FROM TABLES */

/* ..... */
    ibk = *iblk;
/* .....CHECK IF LATITUDE IS NORTH OR SOUTH */
    if (*y2 < 0.f) {
	ibk += 6;
    }
    u1 = -.75f;
    x = (real)r_lg10(freq);
    d__1 = (doublereal) x;
    u = ((real)pow_dd(&c_b2, &d__1) * 8.f - 11.f) / 4.f;
    kop = 1;
L110:
    pz = u1 * two_1.fam[ibk * 14 - 14] + two_1.fam[ibk * 14 - 13];
    px = u1 * two_1.fam[ibk * 14 - 7] + two_1.fam[ibk * 14 - 6];
    for (i__ = 3; i__ <= 7; ++i__) {
	pz = u1 * pz + two_1.fam[i__ + ibk * 14 - 15];
/* L115: */
	px = u1 * px + two_1.fam[i__ + 7 + ibk * 14 - 15];
    }
    if (kop == 1) {
	cz = *z__ * pz + px;
	cz = *z__ + *z__ - cz;
	u1 = u;
	kop = 2;
	goto L110;
    }
    *fa = cz * pz + px;
/* *********************************************************** */
/*          Limit frequency to 20 MHz for DUA, DLA, DUS, DLS */
/*            because curves in REP 322 only go to 20 MHz */
    if (*freq > 20.f) {
	x = (real)r_lg10(&c_b5);
    }
    for (i__ = 1; i__ <= 5; ++i__) {
/*          Limit frequency to 10 MHz for DMS (Sigma Fam) */
/*            because curves in REP 322 only go to 10 MHz */
	if (i__ == 5 && *freq > 10.f) {
	    x = 1.f;
	}
	y = two_1.dud[(ibk + i__ * 12) * 5 - 65];
	for (j = 2; j <= 5; ++j) {
/* L140: */
	    y = y * x + two_1.dud[j + (ibk + i__ * 12) * 5 - 66];
	}
/* L145: */
	v[i__ - 1] = y;
    }
    *dua = v[0];
    *dla = v[1];
    *dus = v[2];
    *dls = v[3];
    *dms = v[4];
    return 0;
} /* genfam_ */

