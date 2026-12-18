/* ./voacapw/redaily.f -- translated by f2c (version 20200916).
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
    char rundir[128], rootdir[128], areadir[128], areainv[128];
} crun_directory__;

#define crun_directory__1 crun_directory__

struct {
    integer ia[6], ib[6], ikim[60]	/* was [10][6] */;
    real eslcof[275]	/* was [5][55] */, esmcof[427]	/* was [7][61] */, 
	    esucof[275]	/* was [5][55] */, f2cof[988]	/* was [13][76] */, 
	    fm3cof[441]	/* was [9][49] */, ercof[198]	/* was [9][22] */;
} one_;

#define one_1 one_

/* Table of constant values */

static integer c__5 = 5;
static integer c__1976 = 1976;

/* # redaily.f */
/* Subroutine */ int redaily_(real *ssn, integer *month, integer *iday)
{
    /* Initialized data */

    static integer monn[13] = { 1,32,60,91,121,152,182,213,244,274,305,335,
	    366 };

    /* System generated locals */
    address a__1[5];
    integer i__1[5], i__2;
    real r__1;
    char ch__1[148];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    double cos(doublereal), sin(doublereal);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsue(cilist *), do_uio(integer 
	    *, char *, ftnlen), e_rsue(void);
    /* Subroutine */ int s_paus(char *, ftnlen);
    integer f_clos(cllist *);

    /* Local variables */
    static real c__[9];
    static integer i__, j;
    static real c2, s2, pi2, djr;
    static integer itrun;
    static real tflux, xf2cof[1976]	/* was [13][76][2] */;
    static integer kfof2r;
    extern integer lenchar_(char *, ftnlen);

    /* Fortran I/O blocks */
    static cilist io___11 = { 1, 27, 1, 0, 0 };


/* ******************************************************************* */
/*          Modified 12/28/94 by Greg Hand to handle daily F2 */
/*          for Falcon AFB */
/* ******************************************************************* */
/*     This routine reads and calculates the daily F2 array (F2COF) */
/*     FOR MONTH,day AND SUNSPOT NUMBER */

/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* .....VARIABLES FROM THE DATA BASE FILE BEFORE SUNSPOT INTERPOLATION */
/* jw      nch_run=lcount(rundir,50) */
/* ****************************************************************** */
    pi2 = 6.283185307f;
    djr = (monn[*month - 1] + *iday - 16) * pi2 / 365.f;
    for (i__ = 1; i__ <= 13; ++i__) {
	for (j = 1; j <= 76; ++j) {
	    one_1.f2cof[i__ + j * 13 - 14] = 0.f;
/* L10: */
	}
    }
    c__[0] = 1.f;
    c__[1] = (real)cos(djr);
    c__[2] = (real)sin(djr);
/* Computing 2nd power */
    r__1 = c__[1];
    c2 = r__1 * r__1;
/* Computing 2nd power */
    r__1 = c__[2];
    s2 = r__1 * r__1;
    c__[3] = c2 - s2;
    c__[4] = c__[2] * 2.f * c__[1];
    c__[5] = c__[1] * (c2 * 4.f - 3.f);
    c__[6] = c__[2] * (3.f - s2 * 4.f);
    c__[7] = c2 * 8.f * (c2 - 1.f) + 1.f;
    c__[8] = c__[4] * (c2 * 4.f - 2.f);
    tflux = *ssn * .7274f + 63.7493f + *ssn * 8.95e-4f * *ssn;
    o__1.oerr = 0;
    o__1.ounit = 27;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 20;
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rootdir;
    i__1[1] = 1, a__1[1] = "/";
    i__1[2] = 6, a__1[2] = "coeffs";
    i__1[3] = 1, a__1[3] = "/";
    i__1[4] = 12, a__1[4] = "fof2dalw.bin";
    s_cat(ch__1, a__1, i__1, &c__5, (ftnlen)148);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = "unformatted";
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = 27;
    f_rew(&al__1);
    for (kfof2r = 1; kfof2r <= 9; ++kfof2r) {
	i__2 = s_rsue(&io___11);
	if (i__2 != 0) {
	    goto L100001;
	}
	i__2 = do_uio(&c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
	if (i__2 != 0) {
	    goto L100001;
	}
	i__2 = e_rsue();
L100001:
	if (i__2 < 0) {
	    goto L300;
	}
	if (i__2 > 0) {
	    goto L400;
	}
	for (i__ = 1; i__ <= 13; ++i__) {
	    for (j = 1; j <= 76; ++j) {
		one_1.f2cof[i__ + j * 13 - 14] += (xf2cof[i__ + (j + 76) * 13 
			- 1002] + xf2cof[i__ + (j + 152) * 13 - 1002] * tflux)
			 * c__[kfof2r - 1];
/* L15: */
	    }
	}
/* L20: */
    }
/* ********************************************************** */
    goto L500;
L300:
    s_paus("End of file on DAILY data base in REDAILY", (ftnlen)41);
    goto L500;
L400:
    s_paus("Error on DAILY data base read in REDAILY", (ftnlen)40);
L500:
    itrun = -2;
    cl__1.cerr = 0;
    cl__1.cunit = 27;
    cl__1.csta = 0;
    f_clos(&cl__1);
    return 0;
} /* redaily_ */

