/* ./voacapw/fobby.f -- translated by f2c (version 20200916).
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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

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
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* ###fobby.for */
/* Subroutine */ int fobby_(integer *k)
{
    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    double cos(doublereal), sqrt(doublereal);

    /* Local variables */
    static integer ia, ih;
    static real fv, del, cphe, freq, sphe, rcosd, sqcos;

/* -------------------------------- */

/*     THIS ROUTINE CALCULATES OBLIQUE FREQUENCIES FOR REFLECTRIX (KHZ) */

/*     THE SIZE OF THE TABLE IS REDUCED BY CALCULATION OF NANG IN */
/*     SUBROUTINE SANG */

/* -------------------------------- */
/* cc      COMMON / ALPHA / IMON(12), IRCVR(2), ITRAN(2), MODE(13), */
/* cc     A MODER(13), IRLAT, IRLONG, ITLAT, ITLONG, NYEAR */
/* cc      CHARACTER IMON*3,  IRCVR*10, ITRAN*10,MODE*2, MODER*2, */
/* cc     1 IRLAT*1, IRLONG*1, ITLAT*1, ITLONG*1,NYEAR*5 */
/* cc      write(72,1) k,d2r,rz */
/* cc1     format(' in fobby, k,d2r,rz=',i5,2e15.7) */
    i__1 = rays_1.nang;
    for (ia = 1; ia <= i__1; ++ia) {
/* cc      write(72,'('' ia='',i5)') ia */
	del = rays_1.ang[ia - 1] * con_1.d2r;
	rcosd = con_1.rz * (real)cos(del);
	for (ih = 1; ih <= 30; ++ih) {
/* cc      write(72,'('' ih='',i5)') ih */
	    fv = ron_1.fvert[ih + *k * 30 - 31];
/* .....TRUE HEIGHT SO NO K FACTOR */
	    sphe = rcosd / (con_1.rz + ron_1.htrue[ih + *k * 30 - 31]);
	    sqcos = 1.f - sphe * sphe;
	    sqcos = max(1e-6f,sqcos);
	    cphe = (real)sqrt(sqcos);
	    freq = fv / cphe;
	    rays_1.ifob[ia + (ih + *k * 30) * 40 - 1241] = freq * 1e3f;
/* L645: */
	}
/* L650: */
    }
    return 0;
} /* fobby_ */

