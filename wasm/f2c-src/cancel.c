/* ./voacapw/cancel.f -- translated by f2c (version 20200916).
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
    integer icancel_batch__;
} ccancel_batch__;

#define ccancel_batch__1 ccancel_batch__

/* Table of constant values */

static integer c__1 = 1;

/* -------------------------------------------------------------- */
/* Subroutine */ int count_batch__(integer *lu, integer *num)
{
    /* System generated locals */
    integer i__1;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     f_rew(alist *);

    /* Local variables */
    static char alf[1];

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 1, "(a)", 0 };


/*  count # files to process */
    *num = 0;
L10:
    io___1.ciunit = *lu;
    i__1 = s_rsfe(&io___1);
    if (i__1 != 0) {
	goto L100;
    }
    i__1 = do_fio(&c__1, alf, (ftnlen)1);
    if (i__1 != 0) {
	goto L100;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L100;
    }
    ++(*num);
    goto L10;
L100:
    al__1.aerr = 0;
    al__1.aunit = *lu;
    f_rew(&al__1);
    return 0;
} /* count_batch__ */

/* -------------------------------------------------------------- */
integer cancel_batch__(void)
{
    /* System generated locals */
    integer ret_val;

    ccancel_batch__1.icancel_batch__ = 1;
    ret_val = 1;
    return ret_val;
} /* cancel_batch__ */

