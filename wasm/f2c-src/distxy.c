/* ./voacapw/distxy.f -- translated by f2c (version 20200916).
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
    real ztlat, ztlon, ztht, zrlat, zrlon, zrht, ztaz, zraz, ztelv, zrelv, zd,
	     zdgc, ztakof, zrakof;
} azel_;

#define azel_1 azel_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

/* Table of constant values */

static integer c__0 = 0;
static integer c__1 = 1;

/* Subroutine */ int distxy_(integer *idistance, integer *ndistance, real *
	tlat, real *tlon, real *rlat_dist__, real *rlon_dist__, integer *npsl,
	 real *rlatd, real *rlongd)
{
    extern /* Subroutine */ int dazel_(integer *);

/* ********************************************************************** */
    azel_1.ztlat = *tlat * con_1.r2d;
    azel_1.ztlon = *tlon * con_1.r2d;
    azel_1.zrlat = *rlat_dist__ * con_1.r2d;
    azel_1.zrlon = *rlon_dist__ * con_1.r2d;
    if (*idistance == 1) {
/*  Set Rx to Tx */
	*rlatd = azel_1.zrlat;
	*rlongd = azel_1.zrlon;
    } else if (*idistance == *ndistance) {
/*  Set Rx to original Rx */
	*rlatd = azel_1.ztlat;
	*rlongd = azel_1.ztlon;
    } else {
/*  interpolate in between */
	dazel_(&c__0);
/*  distance Tx to Rx */
	azel_1.zdgc = azel_1.zdgc * (real) (*ndistance - *idistance) / (real) 
		(*ndistance - 1);
	dazel_(&c__1);
/*  calc new Rx */
	*rlatd = azel_1.zrlat;
	*rlongd = azel_1.zrlon;
    }
/*          fix up RLONG so it is between 0 & 360. */
    if (*rlongd < 0.f) {
	*rlongd += 360.f;
    }
    if (*rlongd > 360.f) {
	*rlongd += -360.f;
    }
    return 0;
} /* distxy_ */

