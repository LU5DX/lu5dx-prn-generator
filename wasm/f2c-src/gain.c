/* ./voacapw/gain.f -- translated by f2c (version 20200916).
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
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[54600]	/* was [30][91][20] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    shortint iarray360[65520]	/* was [360][91][2] */;
} careaant_;

#define careaant_1 careaant_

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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

/* # gain.f */
/* Subroutine */ int gain_(integer *itr, real *delta, real *fmc, real *rain, 
	real *eff)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    double cos(doublereal), sin(doublereal), sqrt(doublereal), atan(
	    doublereal), asin(doublereal), log(doublereal);

    /* Local variables */
    static integer i__, j;
    static real q, r__, s, t, u, v, x, ch;
    static integer ig;
    static real er, cv, rx, ry, xx, yx, xy, yy;
    static integer ip1, jp1, iat;
    static real rho, ert, xfmc, rho12, ofaz, asxv, alpha, deltd, sigma, relta,
	     xazim, xdelta;

/* ************************************************************** */
/*          re-written 10/22/92 by Greg Hand to access all */
/*          antennas as external tables so they can come from any */
/*          source and simplify addition of new antennas. */
/* ************************************************************** */
/* -------------------------------- */
/* .....ITR .LT. 0 INDICATES TO CALCULATE GROUND REFLECTION LOSS */
/*     ITR = 1 INDICATES TRANSMITTER ANTENNA */
/*     ITR = 2 INDICATES RECEIVER ANTENNA */

/*     POWER GAIN OF ANTENNA AND GROUND REFLECTION LOSS */
/*     FOR LOSS, KOP IS ZERO OR MINUS */
/* DELTA IS ELEVATION ANGLE,RADIANS */
/* FMC  IS FREQUENCY,MHZ. */
/* SIGMA IS GROUND CONDUCTIVITY, MHOS/METER. */
/* ER IS GROUND RELATIVE DIELECTRIC CONSTANT. */
/* RAIN IS LOSS OR GAIN. */


/*     THE REFLECTION COEFFICIENTS ARE */
/*     KSUBV = -CV * EXP(I * PSIV),  KSUBV = CV * EXP(I * GAMMAV) */
/*     KSUBH = -CH * EXP(I * PSIH),  KSUBH = CH * EXP(I * GAMMAH) */
/*     IE  NORMALIZED WITH PSI = GAMMA + PI, PSI = GAMMA - PI */

/*     IONCAP REPORT VOLUME 1 PAGE 115 OR ITSA-1 PAGE 65 */
/*     N O T E THIS IS NOT THE SAME AS MA AND WALTERS, ITS-74, PAGE 8 */

/* cc      equivalence (array,iarray360)        !  for area coverage */
/* ******************************************************** */
    *rain = 0.f;
    *eff = 0.f;
    if (*itr < 0) {
	goto L75;
    }
    i__1 = cantenna_1.numants;
    for (iat = 1; iat <= i__1; ++iat) {
/*          check to see if transmitter or receiver */
	if (cantenna_1.iats[iat - 1] != *itr) {
	    goto L10;
	}
/*          is this in frequency range? */
	if (cantenna_1.xfqs[iat - 1] <= *fmc && *fmc <= cantenna_1.xfqe[iat - 
		1]) {
	    goto L20;
	}
L10:
	;
    }
/*          no match found, return GAIN=0 */
    return 0;
/* ******************************************************** */
L20:
    if (cantenna_1.offazim[iat - 1] == -999.f) {
	goto L50;
    }
/* ******************************************************** */
/*          Interpolate gain from array */
/*  area coverage antenna */
    i__ = *fmc;
    ip1 = i__ + 1;
    ip1 = min(30,ip1);
    xfmc = *fmc - (real) i__;
    deltd = *delta * con_1.r2d;
    j = deltd + 1.f;
    j = min(j,91);
    jp1 = j + 1;
    jp1 = min(91,jp1);
    xdelta = deltd - (real) (j - 1);
    xx = cantenna_1.array[i__ + (j + iat * 91) * 30 - 2761];
    yx = cantenna_1.array[ip1 + (j + iat * 91) * 30 - 2761];
    xy = cantenna_1.array[i__ + (jp1 + iat * 91) * 30 - 2761];
    yy = cantenna_1.array[ip1 + (jp1 + iat * 91) * 30 - 2761];
    rx = xx + xfmc * (yx - xx);
    ry = xy + xfmc * (yy - xy);
    *rain = rx + xdelta * (ry - rx);
    *eff = cantenna_1.aeff[i__ + iat * 30 - 31] + xfmc * (cantenna_1.aeff[ip1 
	    + iat * 30 - 31] - cantenna_1.aeff[i__ + iat * 30 - 31]);
    return 0;
/* ************************************************************ */
/*          area coverage antenna */
L50:
    *eff = cantenna_1.aeff[iat * 30 - 30];
/*          negative beammain is for NON-terminated rhombics */
/*  constant frequency */
    if (iat == 1) {
	ofaz = don_1.btrd - (r__1 = cantenna_1.beammain[iat - 1], abs(r__1));
    }
/*  transmitter */
    if (iat == 2) {
	ofaz = don_1.brtd - cantenna_1.beammain[iat - 1];
    }
/*  receiver */
    if (ofaz < 0.f) {
	ofaz += 360.f;
    }
    i__ = ofaz + 1.f;
    if (i__ > 360) {
	i__ = 1;
    }
    ip1 = i__ + 1;
    if (ip1 > 360) {
	ip1 = 1;
    }
    xazim = ofaz - (real) (i__ - 1);
    deltd = *delta * con_1.r2d;
    j = deltd + 1.f;
    j = min(j,91);
    jp1 = j + 1;
    jp1 = min(91,jp1);
    xdelta = deltd - (real) (j - 1);
    xx = (real) careaant_1.iarray360[i__ + (j + iat * 91) * 360 - 33121];
    yx = (real) careaant_1.iarray360[ip1 + (j + iat * 91) * 360 - 33121];
    xy = (real) careaant_1.iarray360[i__ + (jp1 + iat * 91) * 360 - 33121];
    yy = (real) careaant_1.iarray360[ip1 + (jp1 + iat * 91) * 360 - 33121];
    rx = xx + xazim * (yx - xx);
    ry = xy + xazim * (yy - xy);
    *rain = rx + xdelta * (ry - rx);
    *rain /= 100.f;
/* cc      if(iat.eq.1) then */
/* cc         write(72,51) beammain(iat),ofaz,btrd,deltd,rain,i,j, */
/* cc     +              iarray360(i,j,iat) */
/* cc51       format('main,ofaz,btrd,elev,gain=',5f10.3,2i4,i8) */
/* cc         if(i.eq.1 .and. j.eq.18) then */
/* cc            write(72,52) (iarray360(1,jj,1),jj=1,10) */
/* cc52          format('iarray=',10i7) */
/* cc         end if */
/* cc      end if */
    return 0;
/* ************************************************************ */
/*          Ground Reflection LOSS */
L75:
    ig = abs(*itr);
    sigma = geog_1.sigpat[ig - 1];
    er = geog_1.epspat[ig - 1];
    if (sigma <= 0.f) {
	return 0;
    }
/* .....THE EQUATIONS FOR THE FRESNEL REFLECTION COEFFICIENTS ARE IN */
/* .....VOLUME I OF THE OT REPORT ON THIS ANALYSIS PROGRAM */
    relta = *delta;
    x = sigma * 1.8e4f / *fmc;
    t = (real)cos(relta);
    q = (real)sin(relta);
    r__ = q * q;
    s = r__ * r__;
    ert = er - t * t;
    rho = (real)sqrt((real)(ert * ert + x * x));
    rho12 = (real)sqrt(rho);
    alpha = -(real)atan((real)(x / ert));
    u = er * er + x * x;
    v = (real)sqrt(u);
    asxv = (real)asin((real)(x / v));
    cv = (real)sqrt((real)(rho * rho + u * u * s - rho * 2.f * u * r__ * (
	    real)cos((real)(alpha + asxv * 2.f)))) / (rho + u * r__ + rho12 * 
	    2.f * v * q * (real)cos((real)(alpha * .5f + asxv)));

/*     GROUND LOSS */

    ch = (real)sqrt((real)(rho * rho + s - rho * 2.f * r__ * (real)cos(alpha))
	    ) / (rho + r__ + rho12 * 2.f * q * (real)cos((real)(alpha * .5f)))
	    ;
    *rain = (real)log((real)((ch * ch + cv * cv) * .5f)) * 4.3429f;
    *rain = abs(*rain);
    if (*delta <= 1e-8f) {
	*rain = 6.f;
    }
    return 0;
} /* gain_ */

