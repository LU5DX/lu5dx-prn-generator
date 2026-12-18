/* ./voacapw/anois1.f -- translated by f2c (version 20200916).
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
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sygu, sygl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

/* ###anois1.for */
/* Subroutine */ int anois1_(void)
{
    /* System generated locals */
    real r__1;

    /* Local variables */
    static real ceg, xla;
    extern /* Subroutine */ int noisy_(integer *, real *, real *, real *);

/* -------------------------------- */

/*     THIS ROUTINE DETERMINES THE 1 MHZ ATMOSPHERIC NOISE */

/*     FOURIER SERIES IN LATITUDE AND LONGITUDE FOR TWO DISCRETE */
/*     LOCAL TIME BLOCKS */

/*  LMT AT RCVR SITE */
    if (two_1.f2d[0] <= 0.f) {
	goto L90;
    } else {
	goto L100;
    }
/* .....NO IONOSPHERIC LONG TERM DATA BASE FILE */
/* .....SET NOISE TO ZERO HERE (-204 IN SUBROUTINE GENOIS) */
/* .....THE USER CAN INPUT ANY VALUE AS MAN-MADE NOISE (RESET IN GENOIS) */
L90:
    anois_1.atnu = 0.f;
    anois_1.atny = 0.f;
    return 0;
L100:
    anois_1.cc = time_1.gmtr;
    anois_1.kj = 6;
    if (anois_1.cc - 22.f >= 0.f) {
	goto L110;
    } else {
	goto L105;
    }
L105:
    anois_1.kj = anois_1.cc / 4.f + 1.f;
L110:
    anois_1.tm = (real) ((anois_1.kj << 2) - 2);
    if ((r__1 = anois_1.cc - anois_1.tm) < 0.f) {
	goto L115;
    } else if (r__1 == 0) {
	goto L120;
    } else {
	goto L125;
    }
L115:
    anois_1.jk = anois_1.kj - 1;
    goto L130;
L120:
    anois_1.jk = anois_1.kj;
    goto L130;
L125:
    anois_1.jk = anois_1.kj + 1;
L130:
    if (anois_1.jk <= 0) {
	goto L135;
    } else {
	goto L140;
    }
L135:
    anois_1.jk = 6;
    goto L150;
L140:
    if (anois_1.jk - 6 <= 0) {
	goto L150;
    } else {
	goto L145;
    }
L145:
    anois_1.jk = 1;
L150:
    if (don_1.rlong >= 0.f) {
	goto L160;
    } else {
	goto L155;
    }
L155:
    ceg = don_1.rlong * con_1.r2d + 360.f;
    goto L165;
/* .....EAST LONGITUDE (IN DEGREES) */
L160:
    ceg = don_1.rlongd;
L165:
    xla = don_1.rlat * con_1.r2d;
/* .....LATITUDE (IN DEGREES) "+" IS NORTH */
    noisy_(&anois_1.kj, &xla, &ceg, &anois_1.atnu);
    noisy_(&anois_1.jk, &xla, &ceg, &anois_1.atny);
/* cc      write(luo,'(''anois1='',2i5,4f10.4)') kj,jk,xla,ceg,atnu,atny */
    return 0;
} /* anois1_ */

