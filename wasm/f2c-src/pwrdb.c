/* ./voacapw/pwrdb.f -- translated by f2c (version 20200916).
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
    real pwrkw[20], pwrdba[20];
} pantenna_;

#define pantenna_1 pantenna_

/* # pwrdb.for */
real pwrdb_(real *freq)
{
    /* System generated locals */
    integer i__1;
    real ret_val;

    /* Local variables */
    static real f;
    static integer i__;

/*          return the power in dBw for the transmitter at frequency */
    ret_val = 30.f;
    f = *freq;
    if (f < 2.f) {
	f = 2.f;
    }
    if (f > 30.f) {
	f = 30.f;
    }
    i__1 = cantenna_1.numants;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (cantenna_1.iats[i__ - 1] != 1) {
	    goto L50;
	}
/*  not transmitter */
	if (cantenna_1.xfqs[i__ - 1] <= f && f <= cantenna_1.xfqe[i__ - 1]) {
	    ret_val = pantenna_1.pwrdba[i__ - 1];
	    return ret_val;
	}
L50:
	;
    }
    return ret_val;
} /* pwrdb_ */

