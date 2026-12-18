/* fof2bin.f -- translated by f2c (version 20200916).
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
static integer c__2 = 2;
static integer c__4 = 4;
static integer c__1976 = 1976;

/* Main program */ int MAIN__(void)
{
    /* Initialized data */

    static char coeff[4*2] = "CCIR" "URSI";

    /* Format strings */
    static char fmt_101[] = "(\002 Creating:\002,a,\002 from:\002,a,\002 tit"
	    "le=\002,a)";
    static char fmt_1[] = "(6x,i2)";
    static char fmt_3[] = "(6e15.8)";

    /* System generated locals */
    address a__1[2], a__2[4];
    integer i__1[2], i__2[4];
    char ch__1[140];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen), s_cat(char *,
	     char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsfe(cilist *), do_fio(integer 
	    *, char *, ftnlen), e_rsfe(void), s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);
    integer s_wdue(cilist *), do_uio(integer *, char *, ftnlen), e_wdue(void),
	     f_clos(cllist *), s_rsle(cilist *), do_lio(integer *, integer *, 
	    char *, ftnlen), e_rsle(void), s_wsue(cilist *), e_wsue(void);

    /* Local variables */
    static integer mon;
    static char working_dir__[128];
    extern integer iargc_(void);
    static char title[80];
    static integer month;
    static real xf2cof[1976]	/* was [13][76][2] */;
    static integer kfof2r, icoeff;
    static char filein[128];
    extern /* Subroutine */ int getarg_(integer *, char *, ftnlen);
    extern integer lenchar_(char *, ftnlen);
    static char fileout[128];

    /* Fortran I/O blocks */
    static cilist io___6 = { 0, 19, 0, "(a)", 0 };
    static cilist io___8 = { 0, 6, 0, fmt_101, 0 };
    static cilist io___10 = { 0, 19, 0, fmt_1, 0 };
    static cilist io___12 = { 0, 19, 0, fmt_3, 0 };
    static cilist io___14 = { 0, 20, 0, 0, 0 };
    static cilist io___15 = { 0, 6, 0, "(' Creating:fof2daly.bin  from:fof2d"
	    "aly.asc')", 0 };
    static cilist io___16 = { 0, 21, 0, "(a)", 0 };
    static cilist io___17 = { 0, 6, 0, "(1x,a)", 0 };
    static cilist io___19 = { 0, 21, 0, "(a)", 0 };
    static cilist io___20 = { 0, 6, 0, "(1x,a)", 0 };
    static cilist io___21 = { 0, 21, 0, 0, 0 };
    static cilist io___22 = { 0, 22, 0, 0, 0 };


    s_copy(working_dir__, "", (ftnlen)128, (ftnlen)0);
    if (iargc_() == 1) {
	getarg_(&c__1, working_dir__, (ftnlen)128);
/* Writing concatenation */
	i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = 
		working_dir__;
	i__1[1] = 1, a__1[1] = "/";
	s_cat(working_dir__, a__1, i__1, &c__2, (ftnlen)128);
    }
    for (icoeff = 1; icoeff <= 2; ++icoeff) {
/* Writing concatenation */
	i__2[0] = lenchar_(working_dir__, (ftnlen)128), a__2[0] = 
		working_dir__;
	i__2[1] = 4, a__2[1] = "fof2";
	i__2[2] = 4, a__2[2] = coeff + (icoeff - 1 << 2);
	i__2[3] = 4, a__2[3] = ".asc";
	s_cat(filein, a__2, i__2, &c__4, (ftnlen)128);
/* Writing concatenation */
	i__2[0] = lenchar_(working_dir__, (ftnlen)128), a__2[0] = 
		working_dir__;
	i__2[1] = 4, a__2[1] = "fof2";
	i__2[2] = 4, a__2[2] = coeff + (icoeff - 1 << 2);
	i__2[3] = 3, a__2[3] = ".da";
	s_cat(fileout, a__2, i__2, &c__4, (ftnlen)128);
	o__1.oerr = 0;
	o__1.ounit = 19;
	o__1.ofnmlen = 128;
	o__1.ofnm = filein;
	o__1.orl = 0;
	o__1.osta = "old";
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 19;
	f_rew(&al__1);
	s_rsfe(&io___6);
	do_fio(&c__1, title, (ftnlen)80);
	e_rsfe();
	o__1.oerr = 0;
	o__1.ounit = 20;
	o__1.ofnmlen = 128;
	o__1.ofnm = fileout;
	o__1.orl = 7904;
	o__1.osta = 0;
	o__1.oacc = "direct";
	o__1.ofm = "unformatted";
	o__1.oblnk = 0;
	f_open(&o__1);
	s_wsfe(&io___8);
	do_fio(&c__1, fileout, lenchar_(fileout, (ftnlen)128));
	do_fio(&c__1, filein, lenchar_(filein, (ftnlen)128));
	do_fio(&c__1, title, lenchar_(title, (ftnlen)80));
	e_wsfe();
	for (month = 1; month <= 12; ++month) {
	    s_rsfe(&io___10);
	    do_fio(&c__1, (char *)&mon, (ftnlen)sizeof(integer));
	    e_rsfe();
	    if (mon != month) {
		s_stop("month record does not match", (ftnlen)27);
	    }
	    s_rsfe(&io___12);
	    do_fio(&c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
	    e_rsfe();
	    io___14.cirec = month;
	    s_wdue(&io___14);
	    do_uio(&c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
	    e_wdue();
/* L100: */
	}
	cl__1.cerr = 0;
	cl__1.cunit = 20;
	cl__1.csta = 0;
	f_clos(&cl__1);
/* L200: */
	cl__1.cerr = 0;
	cl__1.cunit = 19;
	cl__1.csta = 0;
	f_clos(&cl__1);
    }
    s_wsfe(&io___15);
    e_wsfe();
    o__1.oerr = 0;
    o__1.ounit = 21;
    o__1.ofnmlen = lenchar_(working_dir__, (ftnlen)128) + 12;
/* Writing concatenation */
    i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = working_dir__;
    i__1[1] = 12, a__1[1] = "fof2daly.asc";
    s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)140);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "OLD";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = 21;
    f_rew(&al__1);
    o__1.oerr = 0;
    o__1.ounit = 22;
    o__1.ofnmlen = lenchar_(working_dir__, (ftnlen)128) + 12;
/* Writing concatenation */
    i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = working_dir__;
    i__1[1] = 12, a__1[1] = "fof2daly.bin";
    s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)140);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = 0;
    o__1.oacc = 0;
    o__1.ofm = "unformatted";
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = 22;
    f_rew(&al__1);
    s_rsfe(&io___16);
    do_fio(&c__1, title, (ftnlen)80);
    e_rsfe();
    s_wsfe(&io___17);
    do_fio(&c__1, title, (ftnlen)70);
    e_wsfe();
    for (kfof2r = 1; kfof2r <= 9; ++kfof2r) {
	s_rsfe(&io___19);
	do_fio(&c__1, title, (ftnlen)80);
	e_rsfe();
	s_wsfe(&io___20);
	do_fio(&c__1, title, (ftnlen)70);
	e_wsfe();
	s_rsle(&io___21);
	do_lio(&c__4, &c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
	e_rsle();
/* L10: */
	s_wsue(&io___22);
	do_uio(&c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
	e_wsue();
    }
    cl__1.cerr = 0;
    cl__1.cunit = 22;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = 21;
    cl__1.csta = 0;
    f_clos(&cl__1);
    s_stop("foF2 BINARY COEFFICIENTS created", (ftnlen)32);
    return 0;
} /* MAIN__ */

/* Main program alias */ int fof2bin_ () { MAIN__ (); return 0; }
