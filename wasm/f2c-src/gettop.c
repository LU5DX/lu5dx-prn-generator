/* ./voacapw/gettop.f -- translated by f2c (version 20200916).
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

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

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

/* ###gettop.for */
/* Subroutine */ int gettop_(real *dikm, real *gmkm)
{
    /* Builtin functions */
    double cos(doublereal), sqrt(doublereal);

    /* Local variables */
    static integer jf;
    static real ht, fv, fp1, fp2, fp3, del, fpe[3], sphe, rcosd;

/* -------------------------------- */

/*     THIS SUBROUTINE FINDS THE DISTANCE SUPPORTING M MODES, */
/*     E.G., NIGHT-DAY-NIGHT PATH */

/*  FIND DISTANCE THAT SUPPORT  E (M)  MODE. */
    del = lpath_1.delopt * con_1.d2r;
    rcosd = con_1.rz * (real)cos(del);
    for (jf = 1; jf <= 3; ++jf) {
	ht = ron_1.hi[jf * 3 - 3];
	fv = ron_1.fi[jf * 3 - 3];
	sphe = rcosd / (con_1.rz + ht);
	sphe *= sphe;
	sphe = min(sphe,.9999f);
/* .....E PENETRATION FREQUENCIES */
/* L105: */
	fpe[jf - 1] = fv / (real)sqrt((real)(1.f - sphe));
    }
/* .....END */
    fp1 = max(fpe[0],fpe[2]);
/* .....MIDDLE */
    fp2 = fpe[1];
/* .....END */
    fp3 = min(fpe[0],fpe[2]);
/* .....THE MIDDLE IS -- */
    if (fp1 - fp2 >= 0.f) {
	goto L235;
    } else {
	goto L170;
    }
L170:
    if (frq_1.freq - fp2 - .001f >= 0.f) {
	goto L235;
    } else {
	goto L175;
    }
L175:
    if (frq_1.freq - fp1 + .001f <= 0.f) {
	goto L235;
    } else {
	goto L185;
    }
L185:
    *gmkm = *dikm * .5f * (fp2 - frq_1.freq) * (1.f / (fp2 - fp1) + 1.f / (
	    fp2 - fp3));
    if (*gmkm - 1e3f <= 0.f) {
	goto L235;
    } else {
	goto L225;
    }
/* .....MUST BE ABLE TO GET UP THERE FOR M MODE */
L225:
    if (*dikm - *gmkm - 1e3f <= 0.f) {
	goto L235;
    } else {
	goto L240;
    }
L235:
    *gmkm = 0.f;
L240:
    return 0;
} /* gettop_ */

