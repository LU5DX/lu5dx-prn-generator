/* ./voacapw/monitr.f -- translated by f2c (version 20200916).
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
    char names[1000], input[85];
} namex_;

#define namex_1 namex_

/* Table of constant values */

static integer c__1 = 1;

/* # monitr.f */
integer monitr_(integer *lu, integer *nx)
{
    /* System generated locals */
    integer ret_val, i__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__;
    static char name__[10];

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 1, "(a)", 0 };


/* -------------------------------- */

/* / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / */

/*     THIS FUNCTION READS A CARD IMAGE FROM LOGICAL UNIT LU. */
/*     THE FIRST TEN COLUMNS CONTAIN A STRING OF 10 HOLLERITH */
/*     CHARACTERS CALLED THE "NAME IDENTIFIER". THE "NAME IDENTIFIER" */
/*     IS COMPARED WITH THE LIST OF 10-CHARACTER STRINGS STORED IN THE */
/*     ARRAY CALLED "NAMES". IF A MATCH IS FOUND, THE VALUE OF MONITR */
/*     IS SET EQUAL TO THE SUBSCRIPT OF THE MATCHING NAME IN THE LIST. */
/*     A MAXIMUM OF NX NAMES WILL BE SEARCHED. IF NO MATCHING NAME */
/*     IS FOUND, THE VALUE OF MONITR WILL BE SET TO NX + 1. */

/* / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / */



/* ----------------------------------------------------------------------- */

/* .....READ ONE CARD WITH THE "NAME IDENTIFIER" IN COLUMNS 1 - 10. */
    io___1.ciunit = *lu;
    i__1 = s_rsfe(&io___1);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, namex_1.input, (ftnlen)85);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    s_copy(name__, namex_1.input, (ftnlen)10, (ftnlen)10);
    if (*nx < 1) {
	goto L145;
    }
    i__1 = *nx;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (s_cmp(name__, namex_1.names + (i__ - 1) * 10, (ftnlen)10, (ftnlen)
		10) == 0) {
	    goto L105;
	}
/* L100: */
    }
L145:
/* - - - - - - THERE WAS NO MATCHING NAME IN THE LIST OF NAMES. */
    ret_val = *nx + 1;
    return ret_val;
/* - - - - - - A MATCHING NAME WAS FOUND. */
L105:
    ret_val = i__;
/* cc      write(*,'('' nx='',i5)') nx */
/* cc      write(*,2) i,lu,input */
/* cc2     format(' monitr=',i3,'  lu=',i3,' input=',8a10) */
    return ret_val;
L900:
    s_stop("EOF read in monitr", (ftnlen)18);
    return ret_val;
} /* monitr_ */

