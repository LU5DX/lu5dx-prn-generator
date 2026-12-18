/* ./voacapw/setluf.f -- translated by f2c (version 20200916).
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
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* ###setluf.for */
/* Subroutine */ int setluf_(void)
{
    static integer if__;
    static real rf, rel, pluf;

/* -------------------------------- */
/* .....THIS SUBROUTINE SETS THE LUF USING THE FREQUENCY COMPLEMENT AND */
/* .....COMPUTED RELIABILITIES. THESE VALUES ARE CHANGED IN SUBROUTINE */
/* .....GETLUF IF THE LUF IS ACTUALLY COMPUTED */


    rf = frq_1.frel[0];
    rel = son_1.reliab[0];
    pluf = (real) ion_1.lufp;
    pluf *= .01f;
    for (if__ = 1; if__ <= 11; ++if__) {
	if (frq_1.frel[if__ - 1] <= 0.f) {
	    goto L200;
	} else {
	    goto L105;
	}
L105:
	if (son_1.reliab[if__ - 1] - pluf >= 0.f) {
	    goto L110;
	} else {
	    goto L115;
	}
L110:
	mufs_1.xluf[time_1.it - 1] = frq_1.frel[if__ - 1];
	frq_1.frel[12] = frq_1.frel[if__ - 1];
	goto L205;
L115:
	if (son_1.reliab[if__ - 1] - rel <= 0.f) {
	    goto L200;
	} else {
	    goto L120;
	}
L120:
	rel = son_1.reliab[if__ - 1];
	rf = frq_1.frel[if__ - 1];
L200:
	;
    }
    mufs_1.xluf[time_1.it - 1] = -rf;
    frq_1.frel[12] = rf;
L205:
    return 0;
} /* setluf_ */

