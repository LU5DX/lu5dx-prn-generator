/* ./voacapw/outgph.f -- translated by f2c (version 20200916).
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
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

/* ###outgph.for */
/* Subroutine */ int outgph_(void)
{
    extern /* Subroutine */ int gphbod_(void), setgph_(void), outtop_(void);

/* -------------------------------- */

/*     THIS ROUTINE CALLS SUBROUTINES TO SETUP AND OUTPUT LINE GRAPHS */

    outprt_1.lines = 0;
/* .....CALL SUBROUTINE OUTTOP TO OUTPUT THE HEADER LINES */
    outtop_();
/* .....CALL SUBROUTINE SETGPH TO SET THE VARIABLES TO BE PLOTTED */
    setgph_();
/* .....CALL SUBROUTINE GPHBOD TO PRODUCE LINE PRINTER GRAPHS */
    gphbod_();
    return 0;
} /* outgph_ */

