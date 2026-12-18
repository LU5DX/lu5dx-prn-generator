/* ./voacapw/frqcom.f -- translated by f2c (version 20200916).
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
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* ###frqcom.for */
/* Subroutine */ int frqcom_(real *frea, integer *ifreq)
{
    /* Initialized data */

    static real flow = 2.f;
    static real fhigh = 40.f;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Local variables */
    static integer if__, ne;
    static real xfh, xfl, xne, delf;

/* -------------------------------- */

/*     THIS ROUTINE SETS THE FREQUENCY COMPLEMENT FROM 2 TO 40 MHZ */

/* FREA(13) IS A FREQUENCY COMPLEMENT TO BE SET */
    /* Parameter adjustments */
    --frea;

    /* Function Body */
/* .....INSERT MUF INTO FREQUENCY SLOT 12 */
    frea[12] = mufs_1.allmuf[(384 + (0 + (time_1.it - 1 << 2)) - 384) / 4];
    if (*ifreq + 10 != 0) {
	goto L95;
    } else {
	goto L90;
    }
/* .....INSERT FOT INTO FREQUENCY SLOT 1 */
L90:
    frea[1] = mufs_1.fot[time_1.it - 1];
    return 0;
/* GET MUF"S */
L95:
/* Computing MIN */
    r__1 = mufs_1.emuf[time_1.it - 1], r__2 = mufs_1.f2muf[time_1.it - 1];
    xfl = min(r__1,r__2);
    xfh = mufs_1.hpf[time_1.it - 1];
    xfl = max(flow,xfl);
    xfh = min(xfh,fhigh);
    if (xfh - flow <= 0.f) {
	goto L105;
    } else {
	goto L115;
    }
/* .....CASE 1. NOT LIKELY TO OCCUR */
L105:
    frea[1] = flow;
    for (if__ = 2; if__ <= 11; ++if__) {
	delf = 2.f;
/* L110: */
	frea[if__] = frea[if__ - 1] + delf;
    }
/* .....END OF CASE 1 */
    return 0;
L115:
    if (xfl - flow <= 0.f) {
	goto L120;
    } else {
	goto L130;
    }
/* .....CASE 2. NIGHTTIME */
L120:
    delf = (xfh - flow) / 11.f;
    frea[1] = flow;
    for (if__ = 2; if__ <= 11; ++if__) {
/* L125: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[13] = 0.f;
    return 0;
/* .....END OF CASE 2. */
L130:
    if (xfh - (flow + 20.f) <= 0.f) {
	goto L135;
    } else {
	goto L150;
    }
/* .....CASE 3. INSERT SMALLER MUF, WITHIN EQUAL INCREMENTS */
/* .....RANGE .LE. 20 MHZ */
L135:
    delf = (xfh - flow) / 9.f;
    ne = (xfl - flow) / delf;
    ne += 2;
    frea[1] = flow;
    i__1 = ne;
    for (if__ = 2; if__ <= i__1; ++if__) {
/* L140: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[ne] = xfl;
    frea[ne + 1] = frea[ne - 1] + delf;
    ne += 2;
    ne = min(ne,11);
    for (if__ = ne; if__ <= 11; ++if__) {
/* L145: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[13] = 0.f;
    return 0;
/* .....END OF CASE 3. */
L150:
    if (xfl - (flow + 2.f) <= 0.f) {
	goto L155;
    } else {
	goto L165;
    }
/* .....CASE 4.  INSERT LOWER MUF BETWEEN 2 AND 4 MHZ */
/* .....THEN EQUAL INCREMENTS FROM 4 MHZ TO 40 MHZ */
L155:
    delf = (xfh - (flow + 2.f)) / 9.f;
    frea[1] = flow;
    frea[2] = xfl;
    frea[3] = flow + 2.f;
    for (if__ = 4; if__ <= 11; ++if__) {
/* L160: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[13] = 0.f;
    return 0;
/* .....END OF CASE 4. */
L165:
    if (fhigh - 2.f - flow <= 0.f) {
	goto L185;
    } else {
	goto L166;
    }
/* .....CASE 5.  EQUAL INCREMENTS TO LOWER MUF, THEN EQUAL INCREMENTS TO */
/* .....UPPER LIMIT */
L166:
    ne = (xfl - flow) / 2.f;
    ne = min(ne,7);
    xne = (real) ne;
    delf = (xfl - flow) / xne;
    frea[1] = flow;
    i__1 = ne;
    for (if__ = 2; if__ <= i__1; ++if__) {
/* L170: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    xne = (real) ne;
    delf = (xfh - frea[ne]) / (12.f - xne - 1.f);
    ++ne;
    for (if__ = ne; if__ <= 11; ++if__) {
/* L175: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[13] = 0.f;
    return 0;
/* .....END OF CASE 5. */

/* .....CASE 6.  EQUAL INCREMENT TO LOWER MUF, NOT LIKELY TO OCCUR */
L185:
    delf = (fhigh - 2.f - flow) / 9.f;
    frea[1] = flow;
    for (if__ = 2; if__ <= 10; ++if__) {
/* L190: */
	frea[if__] = frea[if__ - 1] + delf;
    }
    frea[11] = xfl;
    frea[13] = 0.f;
    return 0;
/* .....END OF CASE 6. */
} /* frqcom_ */

