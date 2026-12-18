/* ./voacapw/esind.f -- translated by f2c (version 20200916).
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
    real psc[4], pscb[4];
    integer ipsc;
} psca_;

#define psca_1 psca_

struct {
    real gamma[6];
} a11_;

#define a11_1 a11_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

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

/* Table of constant values */

static integer c__1 = 1;
static integer c__3 = 3;

/* ###esind.for */
/* Subroutine */ int esind_(void)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer ii;
    extern /* Subroutine */ int versy_(integer *, integer *, integer *);

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES THE SPORADIC E (ES) PARAMETERS */
/*     NOTE THE CRITICAL FREQUENCIES ARE THE MAXIMUM OF REGULAR E AND THE */
/*     SPORADIC E.  PSC IS USUALLY 0.70 TO OBTAIN MEDIAN LOSSES. */

/*  GMT IS UNIVERSAL TIME */

    if (ron_1.km < 1) {
	goto L105;
    }
    i__1 = ron_1.km;
    for (ii = 1; ii <= i__1; ++ii) {
/* .....HS(II) IS THE HEIGHT OF REFLECTION */
	es_1.hs[ii - 1] = 110.f;
/* .....CALL SUBROUTINE VERSY FOR THE EVALUATION OF THE FOURIER EXPANSION */
	versy_(&c__1, &c__3, &ii);
/* .....FS(1,II) IS THE CRITICAL FREQUENCY LOWER DECILE */
/* .....FS(2,II) IS THE CRITICAL FREQUENCY MEDIAN */
/* .....FS(3,II) IS THE CRITICAL FREQUENCY UPPER DECILE */
	es_1.fs[ii * 3 - 3] = a11_1.gamma[2] * psca_1.psc[3];
	es_1.fs[ii * 3 - 2] = a11_1.gamma[1] * psca_1.psc[3];
	es_1.fs[ii * 3 - 1] = a11_1.gamma[0] * psca_1.psc[3];
/* L100: */
    }
L105:
    return 0;
} /* esind_ */

