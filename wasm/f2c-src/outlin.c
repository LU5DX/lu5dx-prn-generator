/* ./voacapw/outlin.f -- translated by f2c (version 20200916).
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
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

/* ###outlin.for */
/* Subroutine */ int outlin_(void)
{
    static integer ilu, isav, ionce, linadd;
    extern /* Subroutine */ int outbod_(void), outtop_(void);

/* -------------------------------- */

/*     THIS ROUTINE CALLS SUBROUTINES OUTTOP AND OUTBOD TO OUTPUT LINES */

    linadd = outprt_1.linbot[25];
    isav = files_1.luo;
    ionce = 0;
    if (linadd + outprt_1.lines < outprt_1.linmax) {
	goto L105;
    }
    if (ion_1.method == 23 && outprt_1.linbyp < 0) {
	for (ilu = 1; ilu <= 18; ++ilu) {
	    if (outprt_1.linbot[ilu - 1] == 1) {
		files_1.luo = ilu + 70;
		outtop_();
		if (ionce == 0) {
		    ionce = outprt_1.lines;
		}
	    }
/* L103: */
	}
	files_1.luo = isav;
	outprt_1.lines = ionce;
    } else {
	outtop_();
    }
L105:
    outbod_();
    return 0;
} /* outlin_ */

