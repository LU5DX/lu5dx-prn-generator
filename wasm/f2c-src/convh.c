/* ./voacapw/convh.f -- translated by f2c (version 20200916).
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

/* ###convh.for */
/* Subroutine */ int convh_(real *gd, real *phe, real *del, real *hp, real *
	ray, real *ch, real *ptot)
{
    /* System generated locals */
    real r__1, r__2;

    /* Builtin functions */
    double sin(doublereal), cos(doublereal), r_lg10(real *);

    /* Local variables */
    static real gm, psi, denom, smallc;

/* -------------------------------- */

/*     THIS SUBROUTINE CALCULATES THE GEOMETRICAL CONVERGENCE FACTOR */

/* Computing MAX */
    r__2 = (r__1 = (real)sin(*gd), abs(r__1));
    denom = max(r__2,1e-6f);
    psi = con_1.pio2 - *del - *phe;
    gm = *gd - psi * 2.f;
    gm = max(gm,.001f);
/* .....GROUP PATH */
    *ptot = *ray * 2.f + (con_1.rz + *hp) * gm;
    smallc = *ptot / con_1.rz * (real)cos(*del) / denom;
    *ch = (real)r_lg10(&smallc) * 10.f;
/* .....AT ANTIPODAL */
    *ch = min(*ch,15.f);
    return 0;
} /* convh_ */

