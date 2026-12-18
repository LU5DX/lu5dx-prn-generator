/* ./voacapw/babs.f -- translated by f2c (version 20200916).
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
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

/* Table of constant values */

static doublereal c_b5 = 1.98;

/* ###babs.for */
/* Subroutine */ int babs_(real *del, real *hp, real *df, real *af)
{
    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    double pow_dd(doublereal *, doublereal *), cos(doublereal), sqrt(
	    doublereal), atan(doublereal);

    /* Local variables */
    static real ab, phe, psi, sphe, port, scphe, rcosd, xmhop;

/* -------------------------------- */

/*     THIS SUBROUTINE CALCULATES THE LOSS PER KILOMETER FOR A PATH */
/*     PASSING THROUGH THE ABSORBING REGION */

    if (*df <= 0.f) {
	goto L105;
    } else {
	goto L110;
    }
L105:
    *af = 1e3f;
    return 0;
L110:
    if (*hp - 70.f >= 0.f) {
	goto L115;
    } else {
	goto L105;
    }
/* .....ABSORPTION INDEX */
L115:
    *af = sigd_1.acav;
/* .....THIS IS THE F2 MODE LOSS FOR A FRACTIONAL NUMBER OF HOPS */
    d__1 = (doublereal) (frq_1.freq + geog_1.gyz[2]);
    ab = (real)pow_dd(&d__1, &c_b5) + 10.2f;
    *af = *af * 677.2f / ab;
    rcosd = con_1.rz * (real)cos(*del);
    sphe = rcosd / (con_1.rz + *hp);
    phe = (real)atan((real)(sphe / (real)sqrt((real)(1.f - sphe * sphe))));
    psi = con_1.pio2 - phe - *del;
    xmhop = *df * .5f / psi;
    sphe = rcosd / (con_1.rz + 100.f);
    scphe = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    port = xmhop * scphe / (*df * con_1.rz);
    *af *= port;
    return 0;
} /* babs_ */

