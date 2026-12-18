/* ./voacapw/setlng.f -- translated by f2c (version 20200916).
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
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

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

/* ###setlng.for */
/* Subroutine */ int setlng_(void)
{
    static integer ia, il, is;

/* -------------------------------- */

/*     IF SHORT PATH, THIS SUBROUTINE FILLS IN ALL OF THE ARRAYS */

    if (ron_1.kfx - 3 >= 0) {
	goto L100;
    } else {
	goto L105;
    }
L100:
    return 0;
L105:
    if (ron_1.kfx - 1 <= 0) {
	goto L110;
    } else {
	goto L135;
    }
/* .....ONE SAMPLE AREA */
L110:
    for (is = 2; is <= 5; ++is) {
	ron_1.clat[is - 1] = ron_1.clat[0];
	ron_1.clong[is - 1] = ron_1.clong[0];
	ron_1.glat[is - 1] = ron_1.glat[0];

/*  IF DISTANCE INTERPOLATION IS USED THIS MAY CAUSE FAILURE. */
/*     (AS THE RD"S ARE EQUAL) */

	ron_1.rd[is - 1] = ron_1.rd[0];
	geog_1.gyz[is - 1] = geog_1.gyz[0];
	geog_1.rat[is - 1] = geog_1.rat[0];
	geog_1.gmdip[is - 1] = geog_1.gmdip[0];
	geog_1.clck[is - 1] = geog_1.clck[0];
	geog_1.abiy[is - 1] = geog_1.abiy[0];
	geog_1.artic[is - 1] = geog_1.artic[0];
	geog_1.sigpat[is - 1] = geog_1.sigpat[0];
	geog_1.epspat[is - 1] = geog_1.epspat[0];
	es_1.hs[is - 1] = es_1.hs[0];
	for (il = 1; il <= 3; ++il) {
	    es_1.fs[il + is * 3 - 4] = es_1.fs[il - 1];
	    ron_1.fi[il + is * 3 - 4] = ron_1.fi[il - 1];
	    ron_1.yi[il + is * 3 - 4] = ron_1.yi[il - 1];
	    ron_1.hi[il + is * 3 - 4] = ron_1.hi[il - 1];
/* L115: */
	}
/* L120: */
    }
    for (is = 2; is <= 3; ++is) {
	for (il = 1; il <= 30; ++il) {
	    ron_1.hprim[il + is * 30 - 31] = ron_1.hprim[il - 1];
	    ron_1.htrue[il + is * 30 - 31] = ron_1.htrue[il - 1];
	    ron_1.fvert[il + is * 30 - 31] = ron_1.fvert[il - 1];
	    ron_1.afac[il + is * 30 - 31] = ron_1.afac[il - 1];
	    for (ia = 1; ia <= 40; ++ia) {
/* L124: */
		rays_1.ifob[ia + (il + is * 30) * 40 - 1241] = rays_1.ifob[ia 
			+ (il + 30) * 40 - 1241];
	    }
/* L125: */
	}
/* L130: */
    }
    return 0;
/* .....THE CASE OF 3 SAMPLE AREAS */
L135:
    for (is = 4; is <= 5; ++is) {
	ron_1.clat[is - 1] = ron_1.clat[2];
	ron_1.clong[is - 1] = ron_1.clong[2];
	ron_1.glat[is - 1] = ron_1.glat[2];
/*  IF DISTANCE INTERPOLATION IS USED THIS MAY CAUSE FAILURE. */
	ron_1.rd[is - 1] = ron_1.rd[2];
	geog_1.gyz[is - 1] = geog_1.gyz[2];
	geog_1.rat[is - 1] = geog_1.rat[2];
	geog_1.gmdip[is - 1] = geog_1.gmdip[2];
	geog_1.clck[is - 1] = geog_1.clck[2];
	geog_1.abiy[is - 1] = geog_1.abiy[2];
	geog_1.artic[is - 1] = geog_1.artic[2];
	geog_1.sigpat[is - 1] = geog_1.sigpat[2];
	geog_1.epspat[is - 1] = geog_1.epspat[2];
	es_1.hs[is - 1] = es_1.hs[2];
	for (il = 1; il <= 3; ++il) {
	    es_1.fs[il + is * 3 - 4] = es_1.fs[il + 5];
	    ron_1.fi[il + is * 3 - 4] = ron_1.fi[il + 5];
	    ron_1.yi[il + is * 3 - 4] = ron_1.yi[il + 5];
	    ron_1.hi[il + is * 3 - 4] = ron_1.hi[il + 5];
/* L140: */
	}
/* L145: */
    }
    for (il = 1; il <= 30; ++il) {
	ron_1.hprim[il + 59] = ron_1.hprim[il + 29];
	ron_1.htrue[il + 59] = ron_1.htrue[il + 29];
	ron_1.fvert[il + 59] = ron_1.fvert[il + 29];
	ron_1.afac[il + 59] = ron_1.afac[il + 29];
	for (ia = 1; ia <= 40; ++ia) {
/* L149: */
	    rays_1.ifob[ia + (il + 90) * 40 - 1241] = rays_1.ifob[ia + (il + 
		    60) * 40 - 1241];
	}
/* L150: */
    }
    return 0;
} /* setlng_ */

