/* ./voacapw/penang.f -- translated by f2c (version 20200916).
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
    real delfx[135]	/* was [45][3] */, hpflx[135]	/* was [45][3] */, 
	    htflx[135]	/* was [45][3] */, gdflx[135]	/* was [45][3] */, 
	    fvflx[135]	/* was [45][3] */, dskpkm[3], delskp[3], hpskp[3], 
	    htskp[3], dmaxkm[3], fvskp[3];
    integer iskp[3], imode[135]	/* was [45][3] */;
    real afflx[135]	/* was [45][3] */, delpen[15]	/* was [3][5] */, gml[
	    135]	/* was [45][3] */, fhp[135]	/* was [45][3] */;
} reflx_;

#define reflx_1 reflx_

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
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

/* ###penang.for */
/* Subroutine */ int penang_(integer *k)
{
    /* System generated locals */
    real r__1;

    /* Builtin functions */
    double sqrt(doublereal), acos(doublereal);

    /* Local variables */
    static real ht, fv, xm30, xm28, xm29, cdel, frat, fmhz;

/* -------------------------------- */

/*     THIS ROUTINE CALCULATES THE PENETRATION ANGLE FOR EACH LAYER */

/*     LAW OF SINES, SNELL"S LAW AND TABLE INCREMENTS ARE BEING COMBINED */

    fmhz = frq_1.freq;
/* .....USE CUSP FOR E LAYER */
    ht = ron_1.htrue[*k * 30 - 21];
    fv = ron_1.fvert[*k * 30 - 21];
    frat = fv / frq_1.freq;
    frat *= frat;
    if (frat - .9999f >= 0.f) {
	goto L105;
    } else {
	goto L110;
    }
L105:
    reflx_1.delpen[*k * 3 - 3] = 89.9f;
    reflx_1.delpen[*k * 3 - 2] = 90.f;
    reflx_1.delpen[*k * 3 - 1] = 90.f;
    goto L205;
L110:
    cdel = (con_1.rz + ht) * (real)sqrt((real)(1.f - frat)) / con_1.rz;
    if (cdel - .999999f <= 0.f) {
	goto L115;
    } else {
	goto L125;
    }
L115:
    reflx_1.delpen[*k * 3 - 3] = (real)acos(cdel) * con_1.r2d;
    goto L135;
L125:
    reflx_1.delpen[*k * 3 - 3] = 0.f;
L135:
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L145;
    } else {
	goto L180;
    }
L145:
    reflx_1.delpen[*k * 3 - 2] = reflx_1.delpen[*k * 3 - 3];
L155:
/*   REFLECTION UNTIL MAX(RZ+HT)*MU , NOT UNTIL MIDDLE OF LAYER */
/* .....BUT F LAYER IS SENSITIVE TO SPERICAL SYMMETRY DUE TO THICKNESS */
    if (ron_1.fvert[*k * 30 - 1] - frq_1.freq + 1e-4f >= 0.f) {
	goto L160;
    } else {
	goto L156;
    }
L156:
/* Computing 2nd power */
    r__1 = ron_1.fvert[*k * 30 - 3] / fmhz;
    xm28 = (con_1.rz + ron_1.htrue[*k * 30 - 3]) * (real)sqrt((real)(1.f - 
	    r__1 * r__1));
/* Computing 2nd power */
    r__1 = ron_1.fvert[*k * 30 - 2] / fmhz;
    xm29 = (con_1.rz + ron_1.htrue[*k * 30 - 2]) * (real)sqrt((real)(1.f - 
	    r__1 * r__1));
/* Computing 2nd power */
    r__1 = ron_1.fvert[*k * 30 - 1] / fmhz;
    xm30 = (con_1.rz + ron_1.htrue[*k * 30 - 1]) * (real)sqrt((real)(1.f - 
	    r__1 * r__1));
    if (xm30 - xm29 >= 0.f) {
	goto L157;
    } else {
	goto L161;
    }
L157:
    if (xm30 - xm28 >= 0.f) {
	goto L159;
    } else {
	goto L158;
    }
L158:
    cdel = xm28 / con_1.rz;
    goto L163;
L159:
    cdel = xm30 / con_1.rz;
    goto L163;
L160:
    reflx_1.delpen[*k * 3 - 1] = 89.9f;
    goto L205;
L161:
    if (xm29 - xm28 >= 0.f) {
	goto L162;
    } else {
	goto L158;
    }
L162:
    cdel = xm29 / con_1.rz;
L163:
    if (cdel - .999999f <= 0.f) {
	goto L170;
    } else {
	goto L175;
    }
L170:
    reflx_1.delpen[*k * 3 - 1] = (real)acos(cdel) * con_1.r2d;
    goto L205;
L175:
    reflx_1.delpen[*k * 3 - 1] = 0.f;
    reflx_1.dskpkm[*k - 1] = -1.f;
    reflx_1.dmaxkm[*k - 1] = -1.f;
    return 0;
/* .....JUST USE CUSP FOR F1 LAYER */
L180:
    ht = ron_1.htrue[*k * 30 - 11];
    fv = ron_1.fvert[*k * 30 - 11];
    frat = fv / frq_1.freq;
    frat *= frat;
    if (frat - .9999f >= 0.f) {
	goto L185;
    } else {
	goto L190;
    }
L185:
    reflx_1.delpen[*k * 3 - 2] = 89.9f;
    reflx_1.delpen[*k * 3 - 1] = 90.f;
    goto L205;
L190:
    cdel = (con_1.rz + ht) * (real)sqrt((real)(1.f - frat)) / con_1.rz;
    if (cdel - .999999f <= 0.f) {
	goto L195;
    } else {
	goto L200;
    }
L195:
    reflx_1.delpen[*k * 3 - 2] = (real)acos(cdel) * con_1.r2d;
    goto L155;
L200:
    reflx_1.delpen[*k * 3 - 2] = 0.f;
    goto L155;
L205:
    return 0;
} /* penang_ */

