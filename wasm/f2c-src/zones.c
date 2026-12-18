/* ./voacapw/zones.f -- translated by f2c (version 20200916).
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
    integer nciraf_tp__;
    real ciraf_lat__[911], ciraf_lon__[911];
    char ciraf[3644];
} cciraf_;

#define cciraf_1 cciraf_

/* Table of constant values */

static integer c__2 = 2;
static integer c__1 = 1;

/* ----------------------------------------------------------- */
/* Subroutine */ int zones_to_tp__(char *zones, integer *nzones, integer *
	idx_tp__, integer *ntp, ftnlen zones_len)
{
    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static integer i__, iz;
    static char zone[4];

/*        convert CIRAF zones to Test Points */
    /* Parameter adjustments */
    --idx_tp__;
    zones -= 4;

    /* Function Body */
    *ntp = 0;
    i__1 = *nzones;
    for (iz = 1; iz <= i__1; ++iz) {
	s_copy(zone, zones + (iz << 2), (ftnlen)4, (ftnlen)4);
	if (s_cmp(zone + 2, "  ", (ftnlen)2, (ftnlen)2) == 0) {
/*  full zone */
	    i__2 = cciraf_1.nciraf_tp__;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		if (s_cmp(zone, cciraf_1.ciraf + (i__ - 1 << 2), (ftnlen)2, (
			ftnlen)2) == 0) {
/*  add test point */
		    ++(*ntp);
		    idx_tp__[*ntp] = i__;
		}
	    }
	} else if (*(unsigned char *)&zone[3] != ' ') {
/*  XX quadrant */
	    i__2 = cciraf_1.nciraf_tp__;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		if (s_cmp(zone, cciraf_1.ciraf + (i__ - 1 << 2), (ftnlen)4, (
			ftnlen)4) == 0) {
/*  add test point */
		    ++(*ntp);
		    idx_tp__[*ntp] = i__;
		}
	    }
	} else if (*(unsigned char *)&zone[2] == 'N' || *(unsigned char *)&
		zone[2] == 'S') {
/*  N or S  quadrants */
	    i__2 = cciraf_1.nciraf_tp__;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		if (s_cmp(zone, cciraf_1.ciraf + (i__ - 1 << 2), (ftnlen)3, (
			ftnlen)3) == 0) {
/*  add test point */
		    ++(*ntp);
		    idx_tp__[*ntp] = i__;
		}
	    }
	} else if (*(unsigned char *)&zone[2] == 'E') {
/*  NE or SE  quadrants */
	    i__2 = cciraf_1.nciraf_tp__;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		if (s_cmp(zone, cciraf_1.ciraf + (i__ - 1 << 2), (ftnlen)2, (
			ftnlen)2) == 0 && *(unsigned char *)&cciraf_1.ciraf[(
			i__ - 1 << 2) + 3] == 'E') {
/*  add test point */
		    ++(*ntp);
		    idx_tp__[*ntp] = i__;
		}
	    }
	} else if (*(unsigned char *)&zone[2] == 'W') {
/*  NW or SW  quadrants */
	    i__2 = cciraf_1.nciraf_tp__;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		if (s_cmp(zone, cciraf_1.ciraf + (i__ - 1 << 2), (ftnlen)2, (
			ftnlen)2) == 0 && *(unsigned char *)&cciraf_1.ciraf[(
			i__ - 1 << 2) + 3] == 'W') {
/*  add test point */
		    ++(*ntp);
		    idx_tp__[*ntp] = i__;
		}
	    }
	} else {
	    s_stop("Should not get here in zone_to_TP.", (ftnlen)34);
	}
/* L100: */
    }
    return 0;
} /* zones_to_tp__ */

/* ------------------------------------------------------------ */
/* Subroutine */ int parse_zones__(char *cirafz, char *zones, integer *nzones,
	 ftnlen cirafz_len, ftnlen zones_len)
{
    /* System generated locals */
    integer i__1, i__2;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer i__, nchz, last;
    static char tempz[31];
    extern /* Subroutine */ int pzones_(char *, integer *, char *, integer *, 
	    ftnlen, ftnlen);
    extern integer lenchar_(char *, ftnlen);

/*          parse the CIRAF zone field into its parts */
    /* Parameter adjustments */
    zones -= 4;

    /* Function Body */
    *nzones = 0;
    s_copy(tempz, cirafz, (ftnlen)31, (ftnlen)30);
    nchz = lenchar_(tempz, (ftnlen)31);
    i__1 = nchz;
    s_copy(tempz + i__1, ",", nchz + 1 - i__1, (ftnlen)1);
/*  add terminator */
    ++nchz;
    last = 1;
    i__1 = nchz;
    for (i__ = 2; i__ <= i__1; ++i__) {
/*  find next ',' */
	if (*(unsigned char *)&tempz[i__ - 1] != ',') {
	    goto L100;
	}
	i__2 = i__ - last;
	pzones_(tempz + (last - 1), &i__2, zones + 4, nzones, i__ - 1 - (last 
		- 1), (ftnlen)4);
	last = i__ + 1;
L100:
	;
    }
    return 0;
} /* parse_zones__ */

/* ------------------------------------------------------------ */
/* Subroutine */ int pzones_(char *alf, integer *nch, char *zones, integer *
	nzones, ftnlen alf_len, ftnlen zones_len)
{
    /* System generated locals */
    address a__1[2];
    integer i__1, i__2[2];
    icilist ici__1;

    /* Builtin functions */
    integer i_indx(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen), s_stop(char *
	    , ftnlen), s_cat(char *, char **, integer *, integer *, ftnlen);
    integer s_rsfi(icilist *), do_fio(integer *, char *, ftnlen), e_rsfi(void)
	    , s_wsfi(icilist *), e_wsfi(void);

    /* Local variables */
    static integer i__, n[2], nn, iz, iz1, iz2;
    static char ich[1], quad[2], numb[2];
    static integer inum;
    static char nums[2*2];
    static integer nquad, nnumb;

    /* Fortran I/O blocks */
    static icilist io___14 = { 0, nums, 0, "(i2)", 2, 1 };
    static icilist io___16 = { 0, nums+2, 0, "(i2)", 2, 1 };


    /* Parameter adjustments */
    zones -= 4;

    /* Function Body */
    if (i_indx(alf, "-", (*nch), (ftnlen)1) > 0) {
/*  process '-' */
	s_copy(nums, "  ", (ftnlen)2, (ftnlen)2);
	s_copy(nums + 2, "  ", (ftnlen)2, (ftnlen)2);
	n[0] = 0;
	n[1] = 0;
	inum = 1;
	i__1 = *nch;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    *(unsigned char *)ich = *(unsigned char *)&alf[i__ - 1];
	    if (*(unsigned char *)ich >= '0' && *(unsigned char *)ich <= '9') 
		    {
		++n[inum - 1];
		nn = n[inum - 1];
		if (nn > 2) {
		    s_stop("CIRAF zone (in -) > 2 digits", (ftnlen)28);
		}
		*(unsigned char *)&nums[(inum - 1 << 1) + (nn - 1)] = *(
			unsigned char *)ich;
	    } else if (*(unsigned char *)ich == '-') {
		++inum;
		if (inum > 2) {
		    s_stop("CIRAF zone had more than 1 -.", (ftnlen)29);
		}
	    } else {
		s_stop("CIRAF zone (with -) had bad character.", (ftnlen)38);
	    }
/* L10: */
	}
	for (i__ = 1; i__ <= 2; ++i__) {
	    nn = n[inum - 1];
	    if (nn == 1) {
		*(unsigned char *)ich = *(unsigned char *)&nums[(i__ - 1) * 2]
			;
/* Writing concatenation */
		i__2[0] = 1, a__1[0] = " ";
		i__2[1] = 1, a__1[1] = ich;
		s_cat(nums + (i__ - 1 << 1), a__1, i__2, &c__2, (ftnlen)2);
	    } else if (nn == 0) {
		s_stop("CIRAF zone (with -) had no number", (ftnlen)33);
	    }
/* L15: */
	}
	s_rsfi(&io___14);
	do_fio(&c__1, (char *)&iz1, (ftnlen)sizeof(integer));
	e_rsfi();
	s_rsfi(&io___16);
	do_fio(&c__1, (char *)&iz2, (ftnlen)sizeof(integer));
	e_rsfi();
	if (iz2 <= iz1) {
	    s_stop("CIRAF zone (with N-M) has N>M.", (ftnlen)30);
	}
	i__1 = iz2;
	for (iz = iz1; iz <= i__1; ++iz) {
	    ++(*nzones);
	    ici__1.icierr = 0;
	    ici__1.icirnum = 1;
	    ici__1.icirlen = 4;
	    ici__1.iciunit = zones + (*nzones << 2);
	    ici__1.icifmt = "(i2,2x)";
	    s_wsfi(&ici__1);
	    do_fio(&c__1, (char *)&iz, (ftnlen)sizeof(integer));
	    e_wsfi();
/* L20: */
	}
    } else {
	s_copy(numb, "  ", (ftnlen)2, (ftnlen)2);
	nnumb = 0;
	s_copy(quad, "  ", (ftnlen)2, (ftnlen)2);
	nquad = 0;
	i__1 = *nch;
	for (i__ = 1; i__ <= i__1; ++i__) {
	    *(unsigned char *)ich = *(unsigned char *)&alf[i__ - 1];
	    if (*(unsigned char *)ich >= '0' && *(unsigned char *)ich <= '9') 
		    {
		++nnumb;
		if (nnumb > 2) {
		    s_stop("CIRAF zone > 2 digits", (ftnlen)21);
		}
		*(unsigned char *)&numb[nnumb - 1] = *(unsigned char *)ich;
	    } else {
		++nquad;
		if (nquad > 2) {
		    s_stop("CIRAF quadrant > 2 characters", (ftnlen)29);
		}
		*(unsigned char *)&quad[nquad - 1] = *(unsigned char *)ich;
	    }
/* L50: */
	}
	if (nnumb == 1) {
	    *(unsigned char *)ich = *(unsigned char *)numb;
/* Writing concatenation */
	    i__2[0] = 1, a__1[0] = " ";
	    i__2[1] = 1, a__1[1] = ich;
	    s_cat(numb, a__1, i__2, &c__2, (ftnlen)2);
	} else if (nnumb == 0) {
	    s_stop("CIRAF zone had no number", (ftnlen)24);
	}
	++(*nzones);
/* Writing concatenation */
	i__2[0] = 2, a__1[0] = numb;
	i__2[1] = 2, a__1[1] = quad;
	s_cat(zones + (*nzones << 2), a__1, i__2, &c__2, (ftnlen)4);
    }
    return 0;
} /* pzones_ */

