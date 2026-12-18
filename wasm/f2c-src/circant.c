/* ./voacapw/circant.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__1 = 1;

/* Subroutine */ int circant_(integer *lu, integer *nant, char *antenna, 
	ftnlen antenna_len)
{
    /* Format strings */
    static char fmt_901[] = "(\002 Error READing CIRCUITS.??? data file.\002"
	    ",/\002 Maxfreq does not = 30.\002,/\002 Correct problem and try "
	    "again.\002)";
    static char fmt_902[] = "(\002 nant=\002,i2,\002  antenna=\002,a)";
    static char fmt_911[] = "(\002 Error READing CIRCUITS.??? data file.\002"
	    ",/\002 More than 5 antennas defined for 1 circuit.\002,/\002 Cor"
	    "rect problem and try again.\002)";

    /* System generated locals */
    integer i__1;
    icilist ici__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_rsfi(icilist *), e_rsfi(void), s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer maxfreq;

    /* Fortran I/O blocks */
    static cilist io___1 = { 0, 0, 0, "(a)", 0 };
    static cilist io___3 = { 0, 6, 0, fmt_901, 0 };
    static cilist io___4 = { 0, 6, 0, fmt_902, 0 };
    static cilist io___5 = { 0, 6, 0, fmt_911, 0 };


/* *********************************************************** */
    /* Parameter adjustments */
    antenna -= 63;

    /* Function Body */
    *nant = 0;
L10:
    ++(*nant);
    if (*nant > 5) {
	goto L910;
    }
    io___1.ciunit = *lu;
    s_rsfe(&io___1);
    do_fio(&c__1, antenna + *nant * 63, (ftnlen)63);
    e_rsfe();
    ici__1.icierr = 1;
    ici__1.iciend = 0;
    ici__1.icirnum = 1;
    ici__1.icirlen = 63;
    ici__1.iciunit = antenna + *nant * 63;
    ici__1.icifmt = "(5x,i5)";
    i__1 = s_rsfi(&ici__1);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&maxfreq, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfi();
    if (i__1 != 0) {
	goto L900;
    }
    if (maxfreq != 30) {
	goto L10;
    }
    return 0;
/* *********************************************************** */
L900:
    s_wsfe(&io___3);
    e_wsfe();
    s_wsfe(&io___4);
    do_fio(&c__1, (char *)&(*nant), (ftnlen)sizeof(integer));
    do_fio(&c__1, antenna + *nant * 63, (ftnlen)63);
    e_wsfe();
    s_stop("", (ftnlen)0);
L910:
    s_wsfe(&io___5);
    e_wsfe();
    s_stop("", (ftnlen)0);
    return 0;
} /* circant_ */

