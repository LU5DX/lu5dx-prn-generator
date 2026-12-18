/* ./voacapw/txpwr.f -- translated by f2c (version 20200916).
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

/* Subroutine */ int txpwr_(real *p, char *alf, integer *nch, ftnlen alf_len)
{
    /* System generated locals */
    integer i__1, i__2;
    real r__1;
    icilist ici__1;

    /* Builtin functions */
    integer s_wsfi(icilist *), do_fio(integer *, char *, ftnlen), e_wsfi(void)
	    ;
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer i__, j;
    static char alft[10];

    if (*p >= 10.f) {
	ici__1.icierr = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 10;
	ici__1.iciunit = alf;
	ici__1.icifmt = "(f8.2,2hkW)";
	s_wsfi(&ici__1);
	do_fio(&c__1, (char *)&(*p), (ftnlen)sizeof(real));
	e_wsfi();
    }
    if (*p >= 1.f && *p < 10.f) {
	ici__1.icierr = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 10;
	ici__1.iciunit = alf;
	ici__1.icifmt = "(f8.4,2hkW)";
	s_wsfi(&ici__1);
	do_fio(&c__1, (char *)&(*p), (ftnlen)sizeof(real));
	e_wsfi();
    }
    if (*p < 1.f) {
	ici__1.icierr = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 10;
	ici__1.iciunit = alf;
	ici__1.icifmt = "(f8.4,1hW)";
	s_wsfi(&ici__1);
	r__1 = *p * 1e3f;
	do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	e_wsfi();
    }
/*          remode leading blanks */
    *nch = 10;
    j = 0;
    i__1 = *nch;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (*(unsigned char *)&alf[i__ - 1] == ' ') {
	    goto L10;
	}
	++j;
	*(unsigned char *)&alf[j - 1] = *(unsigned char *)&alf[i__ - 1];
L10:
	;
    }
    *nch = j;
    if (*nch < 10) {
	i__1 = *nch;
	s_copy(alf + i__1, " ", 10 - i__1, (ftnlen)1);
    }
/*          remode trailing 0s */
L15:
    s_copy(alft, alf, (ftnlen)10, (ftnlen)10);
    i__1 = *nch - 2;
    if (s_cmp(alf + i__1, "0W", *nch - i__1, (ftnlen)2) == 0) {
	i__2 = *nch - 2;
	s_copy(alf + i__2, "W ", *nch - i__2, (ftnlen)2);
    }
    i__1 = *nch - 3;
    if (s_cmp(alf + i__1, "0kW", *nch - i__1, (ftnlen)3) == 0) {
	i__2 = *nch - 3;
	s_copy(alf + i__2, "kW ", *nch - i__2, (ftnlen)3);
    }
    if (s_cmp(alft, alf, (ftnlen)10, (ftnlen)10) == 0) {
	goto L20;
    }
    --(*nch);
    goto L15;
L20:
    i__1 = *nch - 2;
    if (s_cmp(alf + i__1, ".W", *nch - i__1, (ftnlen)2) == 0) {
	i__1 = *nch - 2;
	s_copy(alf + i__1, "W ", *nch - i__1, (ftnlen)2);
	--(*nch);
    } else /* if(complicated condition) */ {
	i__1 = *nch - 3;
	if (s_cmp(alf + i__1, ".kW", *nch - i__1, (ftnlen)3) == 0) {
	    i__1 = *nch - 3;
	    s_copy(alf + i__1, "kW ", *nch - i__1, (ftnlen)3);
	    --(*nch);
	}
    }
    if (*(unsigned char *)alf == 'W') {
/*  Power=0 should really not occur */
	s_copy(alf, "0W", (ftnlen)10, (ftnlen)2);
	*nch = 2;
    }
    return 0;
} /* txpwr_ */

