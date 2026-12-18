/* ./voacapw/prbmuf.f -- translated by f2c (version 20200916).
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
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

/* ###prbmuf.for */
real prbmuf_(real *fmhz, real *fgo, real *fset, integer *il)
{
    /* Initialized data */

    static real c__[4] = { .196854f,.115194f,3.44e-4f,.019527f };

    /* System generated locals */
    real ret_val;

    /* Local variables */
    static real z__, px, qx, yp, sig, ypx;

/* -------------------------------- */

/*     THIS ROUTINE IS THE STANDARD PROBABILITY EVALUATION FOR THE */
/*     PROGRAM. THE DISTRIBUTIONS ARE SET IN SUBROUTINE CURMUF */


/*  EVALUATE THE PROBABILITY THAT THE OPERATING FREQUENCY IS GREATER */
/* THAN THE FOT, MUF OR HPF FOR A GIVEN LAYER USING THE MUF DISTRIBUTIONS */
/*     PRBMUF = 1. - FNORML(Z) */

/*  FMHZ IS THE OPERATING FREQUENCY */
/*  FGO IS THE MUF AT A SET ANGLE FOR A PARTICULAR LAYER, FOR ONE HOP */
/*      (IT MAY NOT BE THE CIRCUIT MUF) */
/*  FSET IS WHERE MEDIAN OF DISTRIBUTION IS PLACED (=FOT, MUF OR HPF) */
/*  IL IS LAYER (E, F1, F2 OR ES) */
/*  SIGL(IL) IS THE LOWER DECILE */
/*  SIGU(IL) IS THE UPPER DECILE */



    z__ = *fmhz - *fgo;
    if (*fset > 0.f) {
	goto L95;
    }
    if (z__ <= 0.f) {
	qx = 1.f;
    } else {
	qx = 0.f;
    }
    goto L145;
L95:
    if (z__ <= 0.f) {
	sig = *fgo * mufs_1.sigl[*il - 1] / *fset;
    } else {
	sig = *fgo * mufs_1.sigu[*il - 1] / *fset;
    }
    sig = max(sig,.001f);
    z__ /= sig;
/* .....KEEP WITHIN 32 BIT WORD MACHINES */
/* .....NOTE PRBMUF = 1. - FNORML(Z) */
    yp = z__;
    ypx = z__;
    if (ypx < 0.f) {
	yp = -ypx;
    }
    yp = min(5.f,yp);
    qx = yp * (c__[0] + yp * (c__[1] + yp * (c__[2] + yp * c__[3]))) + 1.f;
    qx = qx * qx * qx * qx;
    qx = 1.f / qx;
    qx *= .5f;
    if (ypx < 0.f) {
	px = qx;
	qx = 1.f - px;
    } else {
	px = 1.f - qx;
    }
L145:
    ret_val = qx;
    return ret_val;
} /* prbmuf_ */

