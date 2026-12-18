/* coeffbin.f -- translated by f2c (version 20200916).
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
    real anew[3], bnew[3], achi[2], bchi[2], fakmap[464]	/* was [29][
	    16] */, abmap[6]	/* was [2][3] */, f2d[576]	/* was [16][6]
	    [6] */, dud[300]	/* was [5][12][5] */, fam[168]	/* was [14][
	    12] */, sys[864]	/* was [9][16][6] */, perr[216]	/* was [9][4][
	    6] */, fakp[2784]	/* was [29][16][6] */, fakabp[12]	/* 
	    was [2][6] */;
    integer ikim[60]	/* was [10][6] */;
    real xf2cof[1976]	/* was [13][76][2] */, xesmcf[854]	/* was [7][61]
	    [2] */, xpmap[928]	/* was [29][16][2] */, xeslcf[550]	/* 
	    was [5][55][2] */, xesucf[550]	/* was [5][55][2] */, xfm3cf[
	    882]	/* was [9][49][2] */, xercof[396]	/* was [9][22]
	    [2] */;
} ccir_;

#define ccir_1 ccir_

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;
static integer c__60 = 60;
static integer c__300 = 300;
static integer c__168 = 168;
static integer c__864 = 864;
static integer c__2784 = 2784;
static integer c__12 = 12;
static integer c__882 = 882;
static integer c__3 = 3;
static integer c__464 = 464;
static integer c__6 = 6;
static integer c__576 = 576;
static integer c__216 = 216;
static integer c__854 = 854;
static integer c__928 = 928;
static integer c__550 = 550;
static integer c__396 = 396;

/* Main program */ int MAIN__(void)
{
    /* Format strings */
    static char fmt_1[] = "(\002 Using:\002,a,\002 to create:\002,a)";
    static char fmt_2[] = "(6x,i2)";
    static char fmt_98[] = "(a)";
    static char fmt_97[] = "(10i5)";
    static char fmt_99[] = "(6e15.8)";

    /* System generated locals */
    address a__1[2];
    integer i__1[2];
    char ch__1[140];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen), s_cat(char *,
	     char **, integer *, integer *, ftnlen);
    integer s_wsfi(icilist *), do_fio(integer *, char *, ftnlen), e_wsfi(void)
	    , f_open(olist *), f_rew(alist *), s_wsfe(cilist *), e_wsfe(void),
	     s_rsfe(cilist *), e_rsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen), f_clos(cllist *), s_wsue(
	    cilist *), do_uio(integer *, char *, ftnlen), e_wsue(void);

    /* Local variables */
    static integer mon;
    static char working_dir__[128], name__[40];
    extern integer iargc_(void);
    static integer month;
    static char filein[12];
    extern /* Subroutine */ int getarg_(integer *, char *, ftnlen);
    extern integer lenchar_(char *, ftnlen);
    static char fileout[12];

    /* Fortran I/O blocks */
    static icilist io___4 = { 0, filein, 0, "(5hcoeff,i2.2,4h.asc)", 12, 1 };
    static icilist io___6 = { 0, fileout, 0, "(5hcoeff,i2.2,4h.bin)", 12, 1 };
    static cilist io___7 = { 0, 6, 0, fmt_1, 0 };
    static cilist io___8 = { 0, 19, 0, fmt_2, 0 };
    static cilist io___10 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___12 = { 0, 19, 0, fmt_97, 0 };
    static cilist io___13 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___14 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___15 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___16 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___17 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___18 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___19 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___20 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___21 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___22 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___23 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___24 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___25 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___26 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___27 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___28 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___29 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___30 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___31 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___32 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___33 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___34 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___35 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___36 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___37 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___38 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___39 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___40 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___41 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___42 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___43 = { 0, 19, 0, fmt_98, 0 };
    static cilist io___44 = { 0, 19, 0, fmt_99, 0 };
    static cilist io___45 = { 0, 20, 0, 0, 0 };
    static cilist io___46 = { 0, 20, 0, 0, 0 };
    static cilist io___47 = { 0, 20, 0, 0, 0 };
    static cilist io___48 = { 0, 20, 0, 0, 0 };
    static cilist io___49 = { 0, 20, 0, 0, 0 };
    static cilist io___50 = { 0, 20, 0, 0, 0 };
    static cilist io___51 = { 0, 20, 0, 0, 0 };
    static cilist io___52 = { 0, 20, 0, 0, 0 };
    static cilist io___53 = { 0, 20, 0, 0, 0 };


/*  make coeffxx.bin files from coeffxx.asc files */
    s_copy(working_dir__, "", (ftnlen)128, (ftnlen)0);
    if (iargc_() == 1) {
	getarg_(&c__1, working_dir__, (ftnlen)128);
/* Writing concatenation */
	i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = 
		working_dir__;
	i__1[1] = 1, a__1[1] = "/";
	s_cat(working_dir__, a__1, i__1, &c__2, (ftnlen)128);
    }
    for (month = 1; month <= 12; ++month) {
	s_wsfi(&io___4);
	do_fio(&c__1, (char *)&month, (ftnlen)sizeof(integer));
	e_wsfi();
	s_wsfi(&io___6);
	do_fio(&c__1, (char *)&month, (ftnlen)sizeof(integer));
	e_wsfi();
	o__1.oerr = 0;
	o__1.ounit = 19;
	o__1.ofnmlen = lenchar_(working_dir__, (ftnlen)128) + 12;
/* Writing concatenation */
	i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = 
		working_dir__;
	i__1[1] = 12, a__1[1] = filein;
	s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)140);
	o__1.ofnm = ch__1;
	o__1.orl = 0;
	o__1.osta = "old";
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 19;
	f_rew(&al__1);
	o__1.oerr = 0;
	o__1.ounit = 20;
	o__1.ofnmlen = lenchar_(working_dir__, (ftnlen)128) + 12;
/* Writing concatenation */
	i__1[0] = lenchar_(working_dir__, (ftnlen)128), a__1[0] = 
		working_dir__;
	i__1[1] = 12, a__1[1] = fileout;
	s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)140);
	o__1.ofnm = ch__1;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = "unformatted";
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 20;
	f_rew(&al__1);
	s_wsfe(&io___7);
	do_fio(&c__1, filein, (ftnlen)12);
	do_fio(&c__1, fileout, (ftnlen)12);
	e_wsfe();
	s_rsfe(&io___8);
	do_fio(&c__1, (char *)&mon, (ftnlen)sizeof(integer));
	e_rsfe();
	if (month != mon) {
	    s_stop("month does not match", (ftnlen)20);
	}
	s_rsfe(&io___10);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "IKIM", (ftnlen)4, (ftnlen)4) != 0) {
	    s_stop("name does not match IKIM", (ftnlen)24);
	}
	s_rsfe(&io___12);
	do_fio(&c__60, (char *)&ccir_1.ikim[0], (ftnlen)sizeof(integer));
	e_rsfe();
	s_rsfe(&io___13);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "DUD", (ftnlen)3, (ftnlen)3) != 0) {
	    s_stop("name does not match DUD", (ftnlen)23);
	}
	s_rsfe(&io___14);
	do_fio(&c__300, (char *)&ccir_1.dud[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___15);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "FAM", (ftnlen)3, (ftnlen)3) != 0) {
	    s_stop("name does not match FAM", (ftnlen)23);
	}
	s_rsfe(&io___16);
	do_fio(&c__168, (char *)&ccir_1.fam[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___17);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "SYS", (ftnlen)3, (ftnlen)3) != 0) {
	    s_stop("name does not match SYS", (ftnlen)23);
	}
	s_rsfe(&io___18);
	do_fio(&c__864, (char *)&ccir_1.sys[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___19);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "FAKP", (ftnlen)4, (ftnlen)4) != 0) {
	    s_stop("name does not match FAKP", (ftnlen)24);
	}
	s_rsfe(&io___20);
	do_fio(&c__2784, (char *)&ccir_1.fakp[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___21);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "FAKABP", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match FAKABP", (ftnlen)26);
	}
	s_rsfe(&io___22);
	do_fio(&c__12, (char *)&ccir_1.fakabp[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___23);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XFM3CF", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match XFM3CF", (ftnlen)26);
	}
	s_rsfe(&io___24);
	do_fio(&c__882, (char *)&ccir_1.xfm3cf[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___25);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "ANEW(3),BNEW(3),ACHI(2),BCHI(2)", (ftnlen)31, (
		ftnlen)31) != 0) {
	    s_stop("name does not match ANEW,BNEW,ACHI,BCHI", (ftnlen)39);
	}
	s_rsfe(&io___26);
	do_fio(&c__3, (char *)&ccir_1.anew[0], (ftnlen)sizeof(real));
	do_fio(&c__3, (char *)&ccir_1.bnew[0], (ftnlen)sizeof(real));
	do_fio(&c__2, (char *)&ccir_1.achi[0], (ftnlen)sizeof(real));
	do_fio(&c__2, (char *)&ccir_1.bchi[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___27);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "FAKMAP", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match FAKMAP", (ftnlen)26);
	}
	s_rsfe(&io___28);
	do_fio(&c__464, (char *)&ccir_1.fakmap[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___29);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "ABMAP", (ftnlen)5, (ftnlen)5) != 0) {
	    s_stop("name does not match ABMAP", (ftnlen)25);
	}
	s_rsfe(&io___30);
	do_fio(&c__6, (char *)&ccir_1.abmap[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___31);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "F2D", (ftnlen)3, (ftnlen)3) != 0) {
	    s_stop("name does not match F2D", (ftnlen)23);
	}
	s_rsfe(&io___32);
	do_fio(&c__576, (char *)&ccir_1.f2d[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___33);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "PERR", (ftnlen)4, (ftnlen)4) != 0) {
	    s_stop("name does not match PERR", (ftnlen)24);
	}
	s_rsfe(&io___34);
	do_fio(&c__216, (char *)&ccir_1.perr[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___35);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XESMCF", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match XESMCF", (ftnlen)26);
	}
	s_rsfe(&io___36);
	do_fio(&c__854, (char *)&ccir_1.xesmcf[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___37);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XPMAP", (ftnlen)5, (ftnlen)5) != 0) {
	    s_stop("name does not match XPMAP", (ftnlen)25);
	}
	s_rsfe(&io___38);
	do_fio(&c__928, (char *)&ccir_1.xpmap[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___39);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XESLCF", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match XESLCF", (ftnlen)26);
	}
	s_rsfe(&io___40);
	do_fio(&c__550, (char *)&ccir_1.xeslcf[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___41);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XESUCF", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match XESUCF", (ftnlen)26);
	}
	s_rsfe(&io___42);
	do_fio(&c__550, (char *)&ccir_1.xesucf[0], (ftnlen)sizeof(real));
	e_rsfe();
	s_rsfe(&io___43);
	do_fio(&c__1, name__, (ftnlen)40);
	e_rsfe();
	if (s_cmp(name__, "XERCOF", (ftnlen)6, (ftnlen)6) != 0) {
	    s_stop("name does not match XERCOF", (ftnlen)26);
	}
	s_rsfe(&io___44);
	do_fio(&c__396, (char *)&ccir_1.xercof[0], (ftnlen)sizeof(real));
	e_rsfe();
	cl__1.cerr = 0;
	cl__1.cunit = 19;
	cl__1.csta = 0;
	f_clos(&cl__1);
	s_wsue(&io___45);
	do_uio(&c__60, (char *)&ccir_1.ikim[0], (ftnlen)sizeof(integer));
	e_wsue();
	s_wsue(&io___46);
	do_uio(&c__2784, (char *)&ccir_1.fakp[0], (ftnlen)sizeof(real));
	do_uio(&c__12, (char *)&ccir_1.fakabp[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___47);
	do_uio(&c__300, (char *)&ccir_1.dud[0], (ftnlen)sizeof(real));
	do_uio(&c__168, (char *)&ccir_1.fam[0], (ftnlen)sizeof(real));
	do_uio(&c__864, (char *)&ccir_1.sys[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___48);
	do_uio(&c__882, (char *)&ccir_1.xfm3cf[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___49);
	do_uio(&c__576, (char *)&ccir_1.f2d[0], (ftnlen)sizeof(real));
	do_uio(&c__216, (char *)&ccir_1.perr[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___50);
	do_uio(&c__3, (char *)&ccir_1.anew[0], (ftnlen)sizeof(real));
	do_uio(&c__3, (char *)&ccir_1.bnew[0], (ftnlen)sizeof(real));
	do_uio(&c__2, (char *)&ccir_1.achi[0], (ftnlen)sizeof(real));
	do_uio(&c__2, (char *)&ccir_1.bchi[0], (ftnlen)sizeof(real));
	do_uio(&c__464, (char *)&ccir_1.fakmap[0], (ftnlen)sizeof(real));
	do_uio(&c__6, (char *)&ccir_1.abmap[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___51);
	do_uio(&c__854, (char *)&ccir_1.xesmcf[0], (ftnlen)sizeof(real));
	do_uio(&c__928, (char *)&ccir_1.xpmap[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___52);
	do_uio(&c__550, (char *)&ccir_1.xeslcf[0], (ftnlen)sizeof(real));
	do_uio(&c__550, (char *)&ccir_1.xesucf[0], (ftnlen)sizeof(real));
	e_wsue();
	s_wsue(&io___53);
	do_uio(&c__396, (char *)&ccir_1.xercof[0], (ftnlen)sizeof(real));
	e_wsue();
	cl__1.cerr = 0;
	cl__1.cunit = 20;
	cl__1.csta = 0;
	f_clos(&cl__1);
/* L100: */
    }
    return 0;
} /* MAIN__ */

/* Main program alias */ int coeffbin_ () { MAIN__ (); return 0; }
