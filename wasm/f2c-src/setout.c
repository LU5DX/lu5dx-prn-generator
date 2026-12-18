/* ./voacapw/setout.f -- translated by f2c (version 20200916).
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
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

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
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* # setout.f */
/* Subroutine */ int setout_(void)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer icr, lin, nbod, ntop, itemp;

/* -------------------------------- */

/*     THIS ROUTINE SETS THE LINES TO BE OUTPUT IN SUBROUTINE OUTTOP AND */
/*     SUBROUTINE OUTBOD DEPENDENT ON METHOD. THE USER MAY SPECIFY THE */
/*     LINES TO BE OUTPUT BY RUNNING METHOD 23 AND SPECIFYING THE LINES */
/*     ON "TOPLINES" AND "BOTLINES" CONTROL CARDS */
/*     THE ROUTINE ALSO SETS OR ZEROS ARRAYS BEFORE EXECUTING */

/* .....SET MUFS TO -1 */
    for (icr = 1; icr <= 24; ++icr) {
	time_1.utime[icr - 1] = -1.f;
	mufs_1.emuf[icr - 1] = -1.f;
	mufs_1.f1muf[icr - 1] = -1.f;
	mufs_1.f2muf[icr - 1] = -1.f;
	mufs_1.esmuf[icr - 1] = -1.f;
	mufs_1.allmuf[icr - 1] = -1.f;
	mufs_1.fot[icr - 1] = -1.f;
	mufs_1.xluf[icr - 1] = -1.f;
	mufs_1.hpf[icr - 1] = -1.f;
/* L100: */
	mufs_1.angmuf[icr - 1] = -1.f;
    }
/* .....SET CONTROL PARAMETERS */
    outprt_1.grptyp = 1.f;
    outprt_1.lines = outprt_1.linmax;
    outprt_1.nline = outprt_1.linmax;
    for (lin = 1; lin <= 15; ++lin) {
/* L105: */
	outprt_1.lintop[lin - 1] = -1;
    }
    for (lin = 1; lin <= 26; ++lin) {
/* L110: */
	outprt_1.linbot[lin - 1] = -1;
    }
/* .....BRANCH TO SET USER SELECTED LINES IF METHOD = 23 */
    if (ion_1.method == 23) {
	goto L515;
    }
/* .....SET LINES POSITIVE TO PRINT IN OUTTOP AND OUTBOD */
    ntop = 3;
    nbod = 1;
    if (metset_1.itrun == 3 || metset_1.itrun == 4) {
	ntop = 3;
    } else if (metset_1.itrun == 8) {
	ntop = 6;
    } else if (ion_1.method == 16) {
	ntop = 7;
	nbod = 13;
    } else if (ion_1.method == 17) {
	ntop = 7;
    } else if (ion_1.method == 18) {
	ntop = 6;
    } else if (ion_1.method == 19) {
	ntop = 3;
	nbod = 5;
    } else if (ion_1.method == 20) {
	ntop = 7;
	nbod = 21;
    } else if (ion_1.method == 21) {
	ntop = 7;
	nbod = 21;
    } else if (ion_1.method == 22) {
	ntop = 7;
	nbod = 21;
    } else if (ion_1.method == 23) {
    } else if (ion_1.method == 24) {
	ntop = 6;
    } else if (ion_1.method == 25) {
	ntop = 6;
	nbod = 22;
    }
    i__1 = ntop;
    for (lin = 1; lin <= i__1; ++lin) {
/* L405: */
	outprt_1.lintop[lin - 1] = 1;
    }
/* .....FIX METHODS THAT DON'T PRINT CONSECUTIVE LINES IN OUTBOD */
    if (ion_1.method == 17) {
	nbod = 6;
	outprt_1.linbot[0] = 1;
	outprt_1.linbot[1] = 1;
	outprt_1.linbot[4] = 1;
	outprt_1.linbot[6] = 1;
	outprt_1.linbot[9] = 1;
	outprt_1.linbot[11] = 1;
	goto L510;
    }
    if (ion_1.method == 18) {
	nbod = 6;
	outprt_1.linbot[0] = 1;
	outprt_1.linbot[1] = 1;
	outprt_1.linbot[4] = 1;
	outprt_1.linbot[6] = 1;
	outprt_1.linbot[9] = 1;
	outprt_1.linbot[13] = 1;
	goto L510;
    }
    if (ion_1.method == 24) {
	nbod = 1;
	outprt_1.linbot[11] = 1;
	goto L510;
    }
    i__1 = nbod;
    for (lin = 1; lin <= i__1; ++lin) {
/* L505: */
	outprt_1.linbot[lin - 1] = 1;
    }
/* .....SET LAST ELEMENT OF LINTOP AND LINBOT TO NUMBER OF LINES */
L510:
    outprt_1.lintop[14] = ntop;
    outprt_1.linbot[25] = nbod;
/* cc      GO TO 580 */
/* .....SET USER DEFINED LINES TO OVERRIDE METHOD IF SET BY "TOPLINES" */
/* .....IF METHOD = 23 */
L515:
    if (outprt_1.lintyp <= 0) {
	goto L550;
    } else {
	goto L520;
    }
L520:
    for (lin = 1; lin <= 15; ++lin) {
/* L525: */
	outprt_1.lintop[lin - 1] = -1;
    }
    ntop = 0;
    for (lin = 1; lin <= 14; ++lin) {
	itemp = outprt_1.lintp[lin - 1];
	if (itemp <= 0) {
	    goto L540;
	} else {
	    goto L530;
	}
L530:
	if (itemp - 14 <= 0) {
	    goto L535;
	} else {
	    goto L540;
	}
L535:
	outprt_1.lintop[itemp - 1] = 1;
	++ntop;
L540:
	;
    }
    outprt_1.lintop[14] = ntop;
/* .....SET USER DEFINED LINES TO OVERRIDE METHOD IF SET BY "BOTLINES" */
/* .....IF METHOD = 23 */
L550:
    if (outprt_1.linbyp <= 0) {
	goto L580;
    } else {
	goto L555;
    }
L555:
    for (lin = 1; lin <= 26; ++lin) {
/* L560: */
	outprt_1.linbot[lin - 1] = -1;
    }
    nbod = 0;
    for (lin = 1; lin <= 14; ++lin) {
	itemp = outprt_1.linbd[lin - 1];
	if (itemp <= 0) {
	    goto L575;
	} else {
	    goto L565;
	}
L565:
	if (itemp - 25 <= 0) {
	    goto L570;
	} else {
	    goto L575;
	}
L570:
	outprt_1.linbot[itemp - 1] = 1;
	++nbod;
L575:
	;
    }
    outprt_1.linbot[25] = nbod;
L580:
    return 0;
} /* setout_ */

