/* ./voacapw/geom.f -- translated by f2c (version 20200916).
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
    real g_magnetic_lat__, g_magnetic_lon__;
} cnorth_pole__;

#define cnorth_pole__1 cnorth_pole__

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

/* Table of constant values */

static real c_b3 = 1.f;
static integer c__7 = 7;

/* ###geom.for */
/* Subroutine */ int geom_(void)
{
    /* Initialized data */

    static real epslon = 1e-7f;
    static real ddx = .03f;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double r_sign(real *, real *), sin(doublereal), cos(doublereal), acos(
	    doublereal);

    /* Local variables */
    static integer i__;
    static real dd, ak, bk, clg, glg, drf, gat, glt, brt, wld, clgd, rflg, 
	    qcos, rflt, ctlat, rfltd;
    extern /* Subroutine */ int noisy_(integer *, real *, real *, real *), 
	    magvar_(real *, real *, integer *, real *);

/* -------------------------------- */

/*     THIS ROUTINE CALCULATES THE PATH GEOMETRY */

/* MAPIN IS -1,IF DATA TAPE HAS NOT BEEN READ. */

/*  magnetic north pole */
/* .....RADIUS OF THE EARTH (RZ) */
/*  closest Tx & Rx can be */
    bk = con_1.r2d;
    ak = con_1.d2r;
/* .....GEOMAGNETIC NORTH POLE, LATITUDE, LONGITUDE, MINIMUM */
/* .....TAKE OFF ANGLE SERVICE PROBABILITY FACTOR */
/* .....LATITUDE SOUTH IS "-" AND LATITUDE NORTH IS "+" */
/* .....LONGITUDE EAST IS "+" AND LONGITUDE WEST IS "-" */
/* cc      GLT = 78.5 * D2R */
/* cc      GLG = -69.0 * D2R */
    glt = cnorth_pole__1.g_magnetic_lat__ * con_1.d2r;
/*  see routine set_magnetic_pole */
    glg = cnorth_pole__1.g_magnetic_lon__ * con_1.d2r;
    if ((r__1 = don_1.tlatd - don_1.rlatd, abs(r__1)) <= ddx && (r__2 = 
	    don_1.tlongd - don_1.rlongd, abs(r__2)) <= ddx) {
/*          move Rx away from Tx a little bit */
	dd = ddx;
	if (don_1.rlatd < 0.f) {
	    dd = -ddx;
	}
	don_1.rlatd = don_1.tlatd - dd;
    }
    don_1.tlat = don_1.tlatd * con_1.d2r;
    don_1.tlong = don_1.tlongd * con_1.d2r;
    don_1.rlat = don_1.rlatd * con_1.d2r;
    don_1.rlong = don_1.rlongd * con_1.d2r;
    if (abs(don_1.rlatd) > 89.9f) {
	don_1.rlong = 0.f;
    }
/*  at poles, force long=0 */
    if (abs(don_1.tlatd) > 89.9f) {
	don_1.tlong = 0.f;
    }
/*     GREAT CIRCLE DISTANCE AND BEARINGS. */
/*  at poles, force long=0 */
/* L100: */
    don_1.dlong = don_1.tlong - don_1.rlong;
    if (abs(don_1.dlong) > con_1.pi) {
	don_1.dlong -= (real)r_sign(&con_1.pi2, &don_1.dlong);
    }
/* .....FOR LONG GREAT CIRCLE PATH */
    if (ion_1.npsl == 1) {
	don_1.dlong -= (real)r_sign(&con_1.pi2, &don_1.dlong);
    }
    qcos = (real)sin(don_1.tlat) * (real)sin(don_1.rlat) + (real)cos(
	    don_1.tlat) * (real)cos(don_1.rlat) * (real)cos(don_1.dlong);
    if (abs(qcos) > 1.f) {
	qcos = (real)r_sign(&c_b3, &qcos);
    }
    don_1.gcd = (real)acos(qcos);
/* .....MINIMUM DISTANCE IS 31.85 METERS */
    if (don_1.gcd < 1e-6f) {
	don_1.gcd = 1e-6f;
    }
/* .....FOR GREAT CIRCLE PATH */
    if (ion_1.npsl == 1) {
	don_1.gcd = con_1.pi2 - don_1.gcd;
    }
    don_1.gcdkm = don_1.gcd * con_1.rz;
/* .....CHECK IF TRANSMITTER IS NEAR A POLE */
    if ((real)cos(don_1.tlat) - epslon <= 0.f) {
	goto L101;
    } else {
	goto L104;
    }
/* .....TRANSMITTER IS NEAR A POLE */
L101:
    if (don_1.tlat <= 0.f) {
	goto L102;
    } else {
	goto L103;
    }
L102:
    don_1.btr = 0.f;
    goto L106;
L103:
    don_1.btr = con_1.pi;
    goto L106;
/* .....TRANSMITTER IS NOT NEAR A POLE */
L104:
    qcos = ((real)sin(don_1.rlat) - (real)sin(don_1.tlat) * (real)cos(
	    don_1.gcd)) / ((real)cos(don_1.tlat) * (real)sin(don_1.gcd));
    if (abs(qcos) > 1.f) {
	qcos = (real)r_sign(&c_b3, &qcos);
    }
/* .....BTR IS BEARING, TRANSMITTER TO RECEIVER */
    don_1.btr = (real)acos(qcos);
L106:
    if (don_1.dlong > 0.f) {
	don_1.btr = con_1.pi2 - don_1.btr;
    }
/* .....CHECK IF RECEIVER IS NEAR A POLE */
    if ((real)cos(don_1.rlat) - epslon <= 0.f) {
	goto L111;
    } else {
	goto L114;
    }
/* .....RECEIVER IS NEAR A POLE */
L111:
    if (don_1.rlat <= 0.f) {
	goto L112;
    } else {
	goto L113;
    }
L112:
    brt = 0.f;
    goto L116;
L113:
    brt = con_1.pi;
    goto L116;
/* .....RECEIVER IS NOT NEAR A POLE */
L114:
    qcos = ((real)sin(don_1.tlat) - (real)sin(don_1.rlat) * (real)cos(
	    don_1.gcd)) / ((real)cos(don_1.rlat) * (real)sin(don_1.gcd));
    if (abs(qcos) > 1.f) {
	qcos = (real)r_sign(&c_b3, &qcos);
    }
/* .....BRT IS BEARING, RECEIVER TO TRANSMITTER */
    brt = (real)acos(qcos);
L116:
    if (don_1.dlong < 0.f) {
	brt = con_1.pi2 - brt;
    }
/* .....CONVERT BEARINGS TO DEGREES */
    don_1.btrd = don_1.btr * con_1.r2d;
    don_1.brtd = brt * con_1.r2d;
/*     DETERMINATION OF REFLECTION AREAS. */
/* SELECT SAMPLE AREAS IN ORDER */
    if (don_1.gcdkm <= 2000.01f) {
/* .....KM IS THE NUMBER OF SAMPLE AREAS */
	ron_1.km = 1;
	ron_1.rd[0] = don_1.gcd / 2.f;
    } else if (don_1.gcdkm <= 4e3f) {
	ron_1.km = 3;
	ron_1.rd[0] = 1e3f / con_1.rz;
	ron_1.rd[1] = don_1.gcd / 2.f;
	ron_1.rd[2] = don_1.gcd - ron_1.rd[0];
    } else {
	ron_1.km = 5;
	ron_1.rd[0] = 1e3f / con_1.rz;
	ron_1.rd[1] = ron_1.rd[0] + ron_1.rd[0];
	ron_1.rd[2] = don_1.gcd / 2.f;
	ron_1.rd[3] = don_1.gcd - ron_1.rd[1];
	ron_1.rd[4] = don_1.gcd - ron_1.rd[0];
    }
/* cc      write(12,'(''in geom, km='',i5,f10.2)') km,gcdkm */
/* .....RD(1) IS E LAYER, RD(2) IS F LAYER, RD(3) IS ALL LAYERS, */
/* .....RD(4) IS F LAYER AND RD(5) IS E LAYER */
/*     REFLECTION AREA COORDINATES AND GEOMAGNETIC LATITUDE. */
/* L66: */
    if (ron_1.km < 1) {
	goto L185;
    }
    i__1 = ron_1.km;
    for (i__ = 1; i__ <= i__1; ++i__) {
	drf = ron_1.rd[i__ - 1];
	ctlat = (real)cos(don_1.tlat);
/* .....CHECK IF TRANSMITTER IS NEAR A POLE */
	if (ctlat - epslon >= 0.f) {
	    goto L76;
	} else {
	    goto L71;
	}
/* .....TRANSMITTER IS NEAR A POLE */
L71:
	rflt = don_1.tlat - (real)r_sign(&drf, &don_1.tlat);
	if (abs(rflt) > con_1.pio2) {
	    rflt = con_1.pio2 * (real)r_sign(&c_b3, &rflt);
	}
	rflg = don_1.rlong;
	goto L80;
/* .....TRANSMITTER IS NOT NEAR A POLE */
L76:
	qcos = (real)cos(drf) * (real)sin(don_1.tlat) + (real)sin(drf) * (
		real)cos(don_1.tlat) * (real)cos(don_1.btr);
	if (abs(qcos) > 1.f) {
	    qcos = (real)r_sign(&c_b3, &qcos);
	}
	rflt = con_1.pio2 - (real)acos(qcos);
/* .....CHECK IF THE SAMPLE AREA IS NEAR A POLE */
	if ((real)cos(rflt) - epslon <= 0.f) {
	    goto L78;
	} else {
	    goto L79;
	}
/* .....SAMPLE AREA IS NEAR A POLE */
L78:
	rflg = don_1.tlong;
	goto L80;
/* .....SAMPLE AREA IS NOT NEAR A POLE */
L79:
	qcos = ((real)cos(drf) - (real)sin(rflt) * (real)sin(don_1.tlat)) / ((
		real)cos(rflt) * (real)cos(don_1.tlat));
	if (abs(qcos) > 1.f) {
	    qcos = (real)r_sign(&c_b3, &qcos);
	}
	rflg = (real)acos(qcos);
	if (drf >= con_1.pi) {
	    rflg = con_1.pi2 - rflg;
	}
	rflg = don_1.tlong - (real)r_sign(&rflg, &don_1.dlong);
	if (abs(rflg) > con_1.pi) {
	    rflg -= (real)r_sign(&con_1.pi2, &rflg);
	}
L80:
	qcos = (real)sin(glt) * (real)sin(rflt) + (real)cos(glt) * (real)cos(
		rflt) * (real)cos((real)(rflg - glg));
	if (abs(qcos) > 1.f) {
	    qcos = (real)r_sign(&c_b3, &qcos);
	}
/* .....GLAT(I) IS THE GEOMAGNETIC LATITUDE */
/* .....CLAT(I) IS THE GEOGRAPHIC LATITUDE */
/* .....CLONG(I) IS THE GEOGRAPHIC LONGITUDE */
	gat = (real)acos(qcos);
	ron_1.glat[i__ - 1] = con_1.pio2 - gat;
	ron_1.clat[i__ - 1] = rflt;
	ron_1.clong[i__ - 1] = rflg;
/* .....MAGNETIC FIELD VARIABLES. */
/* ....CLG IS THE GEOGRAPHIC EAST LONGITUDE(SAVED FOR CALL TO NOISY) */
	clg = rflg;
	magvar_(&rflt, &rflg, &i__, &clg);
/* .....CHECK TO SEE IF MAP AVAILABLE IS CONSISTANT WITH BEARING */
/* cc      IF(MAPIN.le.0) go to 115 */
/* .....OBTAIN LAND MASS MAP */
	rfltd = rflt * con_1.r2d;
	clgd = clg * con_1.r2d;
	if (clgd < 0.f) {
	    clgd += 360.f;
	}
	noisy_(&c__7, &rfltd, &clgd, &wld);
	if (wld >= 0.f) {
	    goto L115;
	}
/* .....GROUND CONSTANTS FOR SEA */
	geog_1.sigpat[i__ - 1] = 5.f;
	geog_1.epspat[i__ - 1] = 80.f;
	goto L120;
/* .....GROUND CONSTANTS FOR LAND */
L115:
	geog_1.sigpat[i__ - 1] = .001f;
	geog_1.epspat[i__ - 1] = 4.f;
L120:
/* L180: */
	;
    }
L185:
    don_1.alatd = abs(ron_1.clat[0]) * con_1.r2d;
    if (ron_1.km != 1) {
	don_1.alatd = (r__1 = (ron_1.clat[0] + ron_1.clat[1] + ron_1.clat[2]) 
		/ 3.f, abs(r__1)) * con_1.r2d;
    }
/* cc      write(12,'(''glat='',5e15.7)') (glat(i),i=1,km) */
    return 0;
} /* geom_ */

