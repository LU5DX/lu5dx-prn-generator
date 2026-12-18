/* ./voacapw/gridxy.f -- translated by f2c (version 20200916).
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
    integer iproj;
    real plat, plon, xmin, xmax, ymin, ymax;
    integer nx, ny;
} rgrid_;

#define rgrid_1 rgrid_

/* # gridxy.f */
/* Subroutine */ int gridxy_(integer *ix, integer *iy, real *rlong, real *
	rlat)
{
    /* Builtin functions */
    double atan2(doublereal, doublereal), sqrt(doublereal);

    /* Local variables */
    static real x, y;
    extern /* Subroutine */ int dazel1_(void);

    x = rgrid_1.xmin + (real) (*ix - 1) * (rgrid_1.xmax - rgrid_1.xmin) / (
	    real) (rgrid_1.nx - 1);
    y = rgrid_1.ymin + (real) (*iy - 1) * (rgrid_1.ymax - rgrid_1.ymin) / (
	    real) (rgrid_1.ny - 1);
    if (rgrid_1.iproj == 7) {
	goto L70;
    }
/*  GREAT CIRCLE PROJECTION */
    *rlong = x;
/*  LAT LONG PROJECTION */
    *rlat = y;
    goto L100;
L70:
    azel_1.ztlat = rgrid_1.plat;
/*  CENTER OF GREAT CIRCLE PROJECTION */
    azel_1.ztlon = rgrid_1.plon;
    if (x != 0.f || y != 0.f) {
	azel_1.ztaz = 90.f - (real)atan2(y, x) / .0174533f;
/*  AZIMUTH */
	if (azel_1.ztaz < 0.f) {
	    azel_1.ztaz += 360.f;
	}
	azel_1.zdgc = (real)sqrt((real)(x * x + y * y));
/* cc      write(*,1) ztlat,ztlon,ztaz,zdgc,x,y,ix,iy */
/* cc1     format(' ztlat,ztlon,ztaz,zdgc=',6f10.2,2i5) */
/*  GREAT CIRCLE DISTANCE */
	azel_1.ztht = 0.f;
	azel_1.zrht = 0.f;
	dazel1_();
	*rlong = azel_1.zrlon;
	*rlat = azel_1.zrlat;
    } else {
/* cc      write(*,'("Center of projection  ix,iy=",2i5)') ix,iy */
	*rlat = rgrid_1.plat;
/*  point is center of projection */
	*rlong = rgrid_1.plon;
    }
/*          fix up RLONG so it is between 0 & 360. */
L100:
    if (*rlong < 0.f) {
	*rlong += 360.f;
    }
/* cc      if(ix.eq.1) WRITE(6,2) Iy,nY,RLONG,RLAT,X,Y,ZTAZ,ZDGC */
/* cc 2    FORMAT(' GRIDXY=',I5,1h/,I5,2F10.4,2F10.1,F8.1,F8.0) */
/* cc      if(ix.eq.1) call lineup */
    return 0;
} /* gridxy_ */

