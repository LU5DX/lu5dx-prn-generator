/* ./voacapw/rdciraf.f -- translated by f2c (version 20200916).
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
    integer nciraf_tp__;
    real ciraf_lat__[911], ciraf_lon__[911];
    char ciraf[3644];
} cciraf_;

#define cciraf_1 cciraf_

struct {
    real ciraf_lat_max__[340]	/* was [4][85] */, ciraf_lon_max__[340]	/* 
	    was [4][85] */;
} cciraf_max__;

#define cciraf_max__1 cciraf_max__

/* Table of constant values */

static integer c__4 = 4;
static integer c__1 = 1;

/* ------------------------------------------------------------ */
/* Subroutine */ int rdciraf_(void)
{
    /* Format strings */
    static char fmt_1[] = "(a4,i2,a1,i3,a1)";
    static char fmt_11[] = "(4x,i2,a1,i3,a1)";
    static char fmt_901[] = "(\002 In rdciraf, could not OPEN file=\002,a)";

    /* System generated locals */
    address a__1[4];
    integer i__1, i__2[4];
    char ch__1[147];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsfe(cilist *), do_fio(integer 
	    *, char *, ftnlen), e_rsfe(void), f_clos(cllist *), s_wsfe(cilist 
	    *), e_wsfe(void);
    /* Subroutine */ int s_paus(char *, ftnlen);

    /* Local variables */
    static integer j;
    static char ew[1], ns[1];
    static integer itp, izn, latd, lond;
    extern integer lenchar_(char *, ftnlen);
    static integer nch_run__;

    /* Fortran I/O blocks */
    static cilist io___3 = { 0, 31, 0, fmt_1, 0 };
    static cilist io___10 = { 0, 31, 0, fmt_11, 0 };
    static cilist io___11 = { 0, 6, 0, fmt_901, 0 };
    static cilist io___12 = { 0, 6, 0, fmt_901, 0 };


/*  read the ..\database\cirafp.911 file */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/*          this contains rectangle containing CIRAF zones */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
    nch_run__ = lenchar_(crun_directory__1.rundir, (ftnlen)128);
    cciraf_1.nciraf_tp__ = 911;
    o__1.oerr = 1;
    o__1.ounit = 31;
    o__1.ofnmlen = nch_run__ + 16;
/* Writing concatenation */
    i__2[0] = nch_run__ - 3, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 8, a__1[1] = "database";
    i__2[2] = 1, a__1[2] = "/";
    i__2[3] = 10, a__1[3] = "cirafp.911";
    s_cat(ch__1, a__1, i__2, &c__4, (ftnlen)147);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L900;
    }
    al__1.aerr = 0;
    al__1.aunit = 31;
    f_rew(&al__1);
    i__1 = cciraf_1.nciraf_tp__;
    for (itp = 1; itp <= i__1; ++itp) {
	s_rsfe(&io___3);
	do_fio(&c__1, cciraf_1.ciraf + (itp - 1 << 2), (ftnlen)4);
	do_fio(&c__1, (char *)&latd, (ftnlen)sizeof(integer));
	do_fio(&c__1, ns, (ftnlen)1);
	do_fio(&c__1, (char *)&lond, (ftnlen)sizeof(integer));
	do_fio(&c__1, ew, (ftnlen)1);
	e_rsfe();
	if (*(unsigned char *)ns == 'S') {
	    latd = -latd;
	}
	if (*(unsigned char *)ew == 'W') {
	    lond = -lond;
	}
	cciraf_1.ciraf_lat__[itp - 1] = (real) latd;
/* L10: */
	cciraf_1.ciraf_lon__[itp - 1] = (real) lond;
    }
    cl__1.cerr = 0;
    cl__1.cunit = 31;
    cl__1.csta = 0;
    f_clos(&cl__1);
    o__1.oerr = 1;
    o__1.ounit = 31;
    o__1.ofnmlen = nch_run__ + 16;
/* Writing concatenation */
    i__2[0] = nch_run__ - 3, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 8, a__1[1] = "database";
    i__2[2] = 1, a__1[2] = "/";
    i__2[3] = 10, a__1[3] = "cirafp.max";
    s_cat(ch__1, a__1, i__2, &c__4, (ftnlen)147);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L910;
    }
    al__1.aerr = 0;
    al__1.aunit = 31;
    f_rew(&al__1);
    for (izn = 1; izn <= 85; ++izn) {
	for (j = 1; j <= 2; ++j) {
	    s_rsfe(&io___10);
	    do_fio(&c__1, (char *)&latd, (ftnlen)sizeof(integer));
	    do_fio(&c__1, ns, (ftnlen)1);
	    do_fio(&c__1, (char *)&lond, (ftnlen)sizeof(integer));
	    do_fio(&c__1, ew, (ftnlen)1);
	    e_rsfe();
	    if (*(unsigned char *)ns == 'S') {
		latd = -latd;
	    }
	    if (*(unsigned char *)ew == 'W') {
		lond = -lond;
	    }
	    cciraf_max__1.ciraf_lat_max__[j + (izn << 2) - 5] = (real) latd;
/* L20: */
	    cciraf_max__1.ciraf_lon_max__[j + (izn << 2) - 5] = (real) lond;
	}
	cciraf_max__1.ciraf_lat_max__[(izn << 2) - 2] = 
		cciraf_max__1.ciraf_lat_max__[(izn << 2) - 4];
	cciraf_max__1.ciraf_lon_max__[(izn << 2) - 2] = 
		cciraf_max__1.ciraf_lon_max__[(izn << 2) - 3];
	cciraf_max__1.ciraf_lat_max__[(izn << 2) - 1] = 
		cciraf_max__1.ciraf_lat_max__[(izn << 2) - 3];
	cciraf_max__1.ciraf_lon_max__[(izn << 2) - 1] = 
		cciraf_max__1.ciraf_lon_max__[(izn << 2) - 4];
/* L30: */
    }
    cl__1.cerr = 0;
    cl__1.cunit = 31;
    cl__1.csta = 0;
    f_clos(&cl__1);
    return 0;
/* *********************************************************** */
L900:
    s_wsfe(&io___11);
    do_fio(&c__1, "../DATABASE/CIRAFP.911", (ftnlen)22);
    e_wsfe();
    s_paus("Could not OPEN file ../DATABASE/CIRAFP.911", (ftnlen)42);
    goto L999;
L910:
    s_wsfe(&io___12);
    do_fio(&c__1, "../DATABASE/CIRAFP.MAX", (ftnlen)22);
    e_wsfe();
    s_paus("Could not OPEN file ../DATABASE/CIRAFP.MAX", (ftnlen)42);
L999:
    return 0;
} /* rdciraf_ */

