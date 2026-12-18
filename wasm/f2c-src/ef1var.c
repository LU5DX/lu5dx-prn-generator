/* ./voacapw/ef1var.f -- translated by f2c (version 20200916).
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
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real gamma[6];
} a11_;

#define a11_1 a11_

struct {
    real anew[3], bnew[3], achi[2], bchi[2];
} fone_;

#define fone_1 fone_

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
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

/* Table of constant values */

static integer c__6 = 6;

/* ###ef1var.for */
/* Subroutine */ int ef1var_(real *cycen, integer *ii)
{
    /* Initialized data */

    static real betae = 5.5f;
    static real betaf1 = 4.f;

    /* Builtin functions */
    double sqrt(doublereal), cos(doublereal);

    /* Local variables */
    static real z__, cosz, zmax, cosdi;
    extern /* Subroutine */ int versy_(integer *, integer *, integer *);

/* -------------------------------- */

/*     THIS ROUTINE EVALUATES E AND F1 LAYER IONOSPHERIC PARAMETERS */

/* CYCEN IS SUN ZENITH ANGLE, RADIANS. */
/* II IS SAMPLE AREA */

/* .....RATIOS OF HEIGHT OF MAXIMUM IONIZATION TO SEMITHICKNESS */
/* .....EVALUATE E LAYER CRITICAL FREQUENCY */
    versy_(&c__6, &c__6, ii);
    if (a11_1.gamma[5] - .36f >= 0.f) {
	goto L90;
    } else {
	goto L85;
    }
/* .....BAD VALUE FOR MAP, USE MIDNIGHT VALUE */
L85:
    a11_1.gamma[5] = (real)sqrt((real)(don_1.ssn * .0098f + 1.f)) * .36f;
L90:
/* .....FI(1,II) IS E LAYER CRITICAL FREQUENCY */
/* .....HI(1,II) IS E LAYER HEIGHT OF MAXIMUM IONIZATION */
/* .....YI(1,II) IS E LAYER SEMITHICKNESS */
    ron_1.fi[*ii * 3 - 3] = a11_1.gamma[5] * psca_1.psc[0];
    ron_1.hi[*ii * 3 - 3] = 110.f;
    ron_1.yi[*ii * 3 - 3] = ron_1.hi[*ii * 3 - 3] / betae;
    *cycen = abs(*cycen);
    z__ = *cycen * con_1.r2d;
    cosz = (real)cos(*cycen);
/* .....COSINE OF RAWER MAGNETIC DIP ANGLE */
    cosdi = (real)cos(geog_1.gmdip[*ii - 1]);
/* .....MAXIMUM ZENITH ANGLE FOR F1 LAYER */
    zmax = fone_1.achi[0] + fone_1.bchi[0] * don_1.ssn + (fone_1.achi[1] + 
	    fone_1.bchi[1] * don_1.ssn) * cosdi;
    mfac_1.zenmax[*ii - 1] = zmax;
    mfac_1.zenang[*ii - 1] = z__;
    if (z__ <= zmax) {
	ron_1.fi[*ii * 3 - 2] = fone_1.anew[0] + fone_1.bnew[0] * don_1.ssn + 
		(fone_1.anew[1] + fone_1.bnew[1] * don_1.ssn) * cosz + (
		fone_1.anew[2] + fone_1.bnew[2] * don_1.ssn) * cosz * cosz;
/* .....FI(2,II) IS F1 LAYER CRITICAL FREQUENCY */
/* .....HI(2,II) IS F1 LAYER HEIGHT OF MAXIMUM IONIZATION */
/* .....YI(2,II) IS F1 LAYER SEMITHICKNESS */
	ron_1.fi[*ii * 3 - 2] *= psca_1.psc[1];
	ron_1.hi[*ii * 3 - 2] = z__ * .6428f + 165.f;
	ron_1.yi[*ii * 3 - 2] = ron_1.hi[*ii * 3 - 2] / betaf1;
    } else {
	ron_1.fi[*ii * 3 - 2] = 0.f;
	ron_1.hi[*ii * 3 - 2] = 0.f;
	ron_1.yi[*ii * 3 - 2] = 0.f;
    }
    return 0;
} /* ef1var_ */

