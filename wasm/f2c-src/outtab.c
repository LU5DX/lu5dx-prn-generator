/* ./voacapw/outtab.f -- translated by f2c (version 20200916).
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
    real ploti[24], plotj[24], plotk[24], xout[13];
    integer nplots;
} outgh_;

#define outgh_1 outgh_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

struct {
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

/* ###outtab.for */
/* Subroutine */ int outtab_(void)
{
    static integer i__;
    extern /* Subroutine */ int tabbod_(void), outtop_(void);

/* -------------------------------- */
/* .....THIS ROUTINE TABULATES THE VARIABLE TO BE TABULATED WITH ALLMUF */
/* .....VS. FREQUENCY IN SUBROUTINE TABBOD */
/* .....SET THE VARIABLE TO BE TABULATED DEPENDENT OF METHOD */
    for (i__ = 1; i__ <= 13; ++i__) {
/* L120: */
	outgh_1.xout[i__ - 1] = son_1.reliab[i__ - 1];
    }
/* .....PRINT TOP OF PAGE INFORMATION IF FIRST TIME IN HOUR LOOP */
    if (outprt_1.lines >= outprt_1.linmax) {
	outtop_();
	outprt_1.lines = 9;
/*  fake for TABBOD */
    }
    tabbod_();
    return 0;
} /* outtab_ */

