/* ./voacapw/setgph.f -- translated by f2c (version 20200916).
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
    real ploti[24], plotj[24], plotk[24], xout[13];
    integer nplots;
} outgh_;

#define outgh_1 outgh_

struct {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

/* ###setgph.for */
/* Subroutine */ int setgph_(void)
{
    /* Initialized data */

    static integer nhr = 24;

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer icr;

/* -------------------------------- */

/*     THIS ROUTINE SETS THE VARIABLES TO BE PLOTTED DEPENDENT ON METHOD */
/*     SUBROUTINE GPHBOD CREATES LINE PRINTER GRAPHS OF THE VARIABLES SET */

/* .....SET FOR MUF-FOT GRAPH */
/* .....CHANGE VARIABLES AND/OR ADD THIRD VARIABLE DEPENDENT OF METHOD. */
    outgh_1.nplots = 2;
    s_copy(outlab_1.labli, outlab_1.label + 45, (ftnlen)5, (ftnlen)5);
    s_copy(outlab_1.lablj, outlab_1.label + 15, (ftnlen)5, (ftnlen)5);
    s_copy(outlab_1.lablk, outlab_1.label + 50, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
	outgh_1.ploti[icr - 1] = mufs_1.allmuf[icr - 1];
/* L80: */
	outgh_1.plotj[icr - 1] = mufs_1.fot[icr - 1];
    }
    if (ion_1.method - 4 != 0) {
	goto L90;
    } else {
	goto L400;
    }
L90:
    if (ion_1.method - 8 != 0) {
	goto L100;
    } else {
	goto L400;
    }
/* .....SET FOR MUF-FOT-HPF GRAPH */
L100:
    if (ion_1.method - 5 != 0) {
	goto L110;
    } else {
	goto L120;
    }
L110:
    if (ion_1.method - 9 != 0) {
	goto L140;
    } else {
	goto L120;
    }
L120:
    outgh_1.nplots = 3;
    s_copy(outlab_1.lablk, outlab_1.label + 30, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L130: */
	outgh_1.plotk[icr - 1] = mufs_1.hpf[icr - 1];
    }
    goto L400;
/* .....SET FOR MUF-FOT-ES GRAPH */
L140:
    if (ion_1.method - 6 != 0) {
	goto L150;
    } else {
	goto L160;
    }
L150:
    if (ion_1.method - 11 != 0) {
	goto L180;
    } else {
	goto L160;
    }
L160:
    outgh_1.nplots = 3;
    s_copy(outlab_1.lablk, outlab_1.label + 10, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L170: */
	outgh_1.plotk[icr - 1] = mufs_1.esmuf[icr - 1];
    }
    goto L400;
/* .....SET FOR MUF-FOT-ANG GRAPH */
L180:
    if (ion_1.method - 10 != 0) {
	goto L210;
    } else {
	goto L190;
    }
L190:
    outgh_1.nplots = 3;
    s_copy(outlab_1.lablk, outlab_1.label, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L200: */
	outgh_1.plotk[icr - 1] = mufs_1.angmuf[icr - 1];
    }
    goto L400;
/* .....SET FOR LUF-FOT GRAPH */
L210:
    if (ion_1.method - 27 != 0) {
	goto L240;
    } else {
	goto L220;
    }
L220:
    s_copy(outlab_1.labli, outlab_1.label + 35, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L230: */
	outgh_1.ploti[icr - 1] = mufs_1.xluf[icr - 1];
    }
    goto L400;
/* .....SET FOR MUF-FOT-LUF GRAPH */
L240:
    if (ion_1.method - 28 != 0) {
	goto L270;
    } else {
	goto L250;
    }
L250:
    outgh_1.nplots = 3;
    s_copy(outlab_1.lablk, outlab_1.label + 35, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L260: */
	outgh_1.plotk[icr - 1] = mufs_1.xluf[icr - 1];
    }
    goto L400;
/* .....SET FOR MUF-LUF GRAPH */
L270:
    if (ion_1.method - 29 != 0) {
	goto L300;
    } else {
	goto L280;
    }
L280:
    s_copy(outlab_1.lablj, outlab_1.label + 35, (ftnlen)5, (ftnlen)5);
    i__1 = nhr;
    for (icr = 1; icr <= i__1; ++icr) {
/* L290: */
	outgh_1.plotj[icr - 1] = mufs_1.xluf[icr - 1];
    }
    goto L400;
/* .....THE METHOD SPECIFIED DOESN"T PRODUCE GRAPHS FROM THIS ROUTINE */
L300:
    outgh_1.nplots = 0;
L400:
    return 0;
} /* setgph_ */

