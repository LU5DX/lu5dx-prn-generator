/* ./voacapw/redmap.f -- translated by f2c (version 20200916).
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
    char coeff[4];
} ccoeff_;

#define ccoeff_1 ccoeff_

struct {
    real anew[3], bnew[3], achi[2], bchi[2];
} fone_;

#define fone_1 fone_

struct {
    integer ia[6], ib[6], ikim[60]	/* was [10][6] */;
    real eslcof[275]	/* was [5][55] */, esmcof[427]	/* was [7][61] */, 
	    esucof[275]	/* was [5][55] */, f2cof[988]	/* was [13][76] */, 
	    fm3cof[441]	/* was [9][49] */, ercof[198]	/* was [9][22] */;
} one_;

#define one_1 one_

struct {
    real f2d[576]	/* was [16][6][6] */, fakp[2784]	/* was [29][
	    16][6] */, fakmap[464]	/* was [29][16] */, hmym[464]	/* 
	    was [29][16] */, fakabp[12]	/* was [2][6] */, abmap[6]	/* 
	    was [2][3] */, dud[300]	/* was [5][12][5] */, fam[168]	/* 
	    was [14][12] */, sys[864]	/* was [9][16][6] */, perr[216]	/* 
	    was [9][4][6] */;
} two_;

#define two_1 two_

/* Table of constant values */

static integer c__1 = 1;
static integer c__5 = 5;
static integer c__1976 = 1976;
static integer c__60 = 60;
static integer c__2784 = 2784;
static integer c__12 = 12;
static integer c__300 = 300;
static integer c__168 = 168;
static integer c__864 = 864;
static integer c__882 = 882;
static integer c__576 = 576;
static integer c__216 = 216;
static integer c__3 = 3;
static integer c__2 = 2;
static integer c__464 = 464;
static integer c__6 = 6;
static integer c__854 = 854;
static integer c__928 = 928;
static integer c__550 = 550;
static integer c__396 = 396;

/* # redmap.f */
/* Subroutine */ int redmap_(real *ssn, integer *month)
{
    /* System generated locals */
    address a__1[5];
    integer i__1[5], i__2;
    char ch__1[148];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    integer s_cmp(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfi(icilist *), do_fio(integer *, char *, ftnlen), e_wsfi(void)
	    ;
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), s_rdue(cilist *), do_uio(integer *, char *, 
	    ftnlen), e_rdue(void), f_clos(cllist *), f_rew(alist *), s_rsue(
	    cilist *), e_rsue(void);
    /* Subroutine */ int s_paus(char *, ftnlen);

    /* Local variables */
    static char fof2_name__[12];
    static integer i__, j;
    static char coeff_name__[12];
    static real ssn10, ssn25, ssn100, ssn150, ssn125, xpmap[928]	/* 
	    was [29][16][2] */, xfm3cf[882]	/* was [9][49][2] */, xf2cof[
	    1976]	/* was [13][76][2] */, xeslcf[550]	/* was [5][55]
	    [2] */, xesmcf[854]	/* was [7][61][2] */, xercof[396]	/* 
	    was [9][22][2] */, xesucf[550]	/* was [5][55][2] */;
    extern integer lenchar_(char *, ftnlen);

    /* Fortran I/O blocks */
    static icilist io___2 = { 0, fof2_name__, 0, "(4hfof2,a4,4h.daw)", 12, 1 }
	    ;
    static cilist io___3 = { 0, 27, 0, 0, 0 };
    static icilist io___6 = { 0, coeff_name__, 0, "(5hcoeff,i2.2,5hw.bin)", 
	    12, 1 };
    static cilist io___7 = { 1, 27, 1, 0, 0 };
    static cilist io___8 = { 1, 27, 1, 0, 0 };
    static cilist io___9 = { 1, 27, 1, 0, 0 };
    static cilist io___10 = { 1, 27, 1, 0, 0 };
    static cilist io___12 = { 1, 27, 1, 0, 0 };
    static cilist io___13 = { 1, 27, 1, 0, 0 };
    static cilist io___14 = { 1, 27, 1, 0, 0 };
    static cilist io___17 = { 1, 27, 1, 0, 0 };
    static cilist io___20 = { 1, 27, 1, 0, 0 };


/* -------------------------------- */

/*     THIS ROUTINE READS THE IONOSPHERIC LONG TERM DATA BASE FILE */
/* ***************************************************************** */
/*     An error in the coefficient data file was corrected on 3.Nov.94 */
/*     The values for SYS(9,2,6) & SYS(9,10,6) for SPRING & FALL were wrong. */
/*     They were 115.2 and should have been 11.52. */
/*     This required no programming change, but the comment was placed here */
/*     to record the error for posterity.  The change was corrected in the */
/*     ASCII data file and then it was converted to binary. */
/* ***************************************************************** */

/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* .....F1 LAYER MONTHLY COEFFICIENTS */
/* .....COEFFICIENTS FOR CRITICAL FREQUENCIES AND F2 LAYER HEIGHT OF */
/* .....MAXIMUM / SEMITHICKNESS RATIO */
/* cc   COMMON / RAYS / ANG(40), IFOB(40,30,5), NANG */
/*  PROGRAM VERSION NUMBER, PROGRAM CONTROL VARIABLES */
/* .....NOISE COEFFICIENTS AND DISTRIBUTION TABLES */
/* .....VARIABLES FROM THE DATA BASE FILE BEFORE SUNSPOT INTERPOLATION */
/* cc   DIMENSION STOCOF(3600), */
/* cc  A START(1000), END(2000) */
/* .....EQUIVALENCE ALL DATA FILE VARIABLES TO IFOB(40,30,5) */
/* cc   EQUIVALENCE(STOCOF(1), IFOB(1,1,1)) */
/* cc   EQUIVALENCE(START(1), STOCOF(1)) */
/* cc   EQUIVALENCE(END(1), STOCOF(1001)) */
/* cc   EQUIVALENCE(XESMCF(1,1,1), START(1)) */
/* cc   EQUIVALENCE(XESLCF(1,1,1), START(1)) */
/* cc   EQUIVALENCE(XESUCF(1,1,1), END(1)) */
/* cc   EQUIVALENCE(XFM3CF(1,1,1), START(1)) */
/* cc   EQUIVALENCE(XERCOF(1,1,1), END(1)) */
/* cc   EQUIVALENCE(XF2COF(1,1,1), END(1)) */
/* -------------------------------- */
/* ***************************************************************** */
/*      nch_run=lcount(rundir,50) */
    if (s_cmp(ccoeff_1.coeff, "URSI", (ftnlen)4, (ftnlen)4) != 0) {
	s_copy(ccoeff_1.coeff, "CCIR", (ftnlen)4, (ftnlen)4);
    }
/*          read the foF2 coefficients (CCIR or URSI88) */
/*  default is CCIR */
    s_wsfi(&io___2);
    do_fio(&c__1, ccoeff_1.coeff, (ftnlen)4);
    e_wsfi();
    o__1.oerr = 0;
    o__1.ounit = 27;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 20;
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rootdir;
    i__1[1] = 1, a__1[1] = "/";
    i__1[2] = 6, a__1[2] = "coeffs";
    i__1[3] = 1, a__1[3] = "/";
    i__1[4] = 12, a__1[4] = fof2_name__;
    s_cat(ch__1, a__1, i__1, &c__5, (ftnlen)148);
    o__1.ofnm = ch__1;
    o__1.orl = 7904;
    o__1.osta = "old";
    o__1.oacc = "direct";
    o__1.ofm = "unformatted";
    o__1.oblnk = 0;
    f_open(&o__1);
    io___3.cirec = *month;
    s_rdue(&io___3);
    do_uio(&c__1976, (char *)&xf2cof[0], (ftnlen)sizeof(real));
    e_rdue();
    cl__1.cerr = 0;
    cl__1.cunit = 27;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* ***************************************************************** */
/*          read the rest of the coefficients */
    s_wsfi(&io___6);
    do_fio(&c__1, (char *)&(*month), (ftnlen)sizeof(integer));
    e_wsfi();
    o__1.oerr = 0;
    o__1.ounit = 27;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 20;
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rootdir;
    i__1[1] = 1, a__1[1] = "/";
    i__1[2] = 6, a__1[2] = "coeffs";
    i__1[3] = 1, a__1[3] = "/";
    i__1[4] = 12, a__1[4] = coeff_name__;
    s_cat(ch__1, a__1, i__1, &c__5, (ftnlen)148);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = "unformatted";
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = 27;
    f_rew(&al__1);
    i__2 = s_rsue(&io___7);
    if (i__2 != 0) {
	goto L100001;
    }
    i__2 = do_uio(&c__60, (char *)&one_1.ikim[0], (ftnlen)sizeof(integer));
    if (i__2 != 0) {
	goto L100001;
    }
    i__2 = e_rsue();
L100001:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___8);
    if (i__2 != 0) {
	goto L100002;
    }
    i__2 = do_uio(&c__2784, (char *)&two_1.fakp[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100002;
    }
    i__2 = do_uio(&c__12, (char *)&two_1.fakabp[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100002;
    }
    i__2 = e_rsue();
L100002:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___9);
    if (i__2 != 0) {
	goto L100003;
    }
    i__2 = do_uio(&c__300, (char *)&two_1.dud[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100003;
    }
    i__2 = do_uio(&c__168, (char *)&two_1.fam[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100003;
    }
    i__2 = do_uio(&c__864, (char *)&two_1.sys[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100003;
    }
    i__2 = e_rsue();
L100003:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___10);
    if (i__2 != 0) {
	goto L100004;
    }
    i__2 = do_uio(&c__882, (char *)&xfm3cf[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100004;
    }
    i__2 = e_rsue();
L100004:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___12);
    if (i__2 != 0) {
	goto L100005;
    }
    i__2 = do_uio(&c__576, (char *)&two_1.f2d[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100005;
    }
    i__2 = do_uio(&c__216, (char *)&two_1.perr[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100005;
    }
    i__2 = e_rsue();
L100005:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___13);
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__3, (char *)&fone_1.anew[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__3, (char *)&fone_1.bnew[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__2, (char *)&fone_1.achi[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__2, (char *)&fone_1.bchi[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__464, (char *)&two_1.fakmap[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = do_uio(&c__6, (char *)&two_1.abmap[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100006;
    }
    i__2 = e_rsue();
L100006:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___14);
    if (i__2 != 0) {
	goto L100007;
    }
    i__2 = do_uio(&c__854, (char *)&xesmcf[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100007;
    }
    i__2 = do_uio(&c__928, (char *)&xpmap[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100007;
    }
    i__2 = e_rsue();
L100007:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___17);
    if (i__2 != 0) {
	goto L100008;
    }
    i__2 = do_uio(&c__550, (char *)&xeslcf[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100008;
    }
    i__2 = do_uio(&c__550, (char *)&xesucf[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100008;
    }
    i__2 = e_rsue();
L100008:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
    i__2 = s_rsue(&io___20);
    if (i__2 != 0) {
	goto L100009;
    }
    i__2 = do_uio(&c__396, (char *)&xercof[0], (ftnlen)sizeof(real));
    if (i__2 != 0) {
	goto L100009;
    }
    i__2 = e_rsue();
L100009:
    if (i__2 < 0) {
	goto L300;
    }
    if (i__2 > 0) {
	goto L400;
    }
/* ***************************************************************** */
    ssn100 = 100.f - *ssn;
    for (i__ = 1; i__ <= 13; ++i__) {
	for (j = 1; j <= 76; ++j) {
/* L200: */
	    one_1.f2cof[i__ + j * 13 - 14] = (xf2cof[i__ + (j + 76) * 13 - 
		    1002] * ssn100 + xf2cof[i__ + (j + 152) * 13 - 1002] * *
		    ssn) / 100.f;
	}
    }
    ssn150 = 150.f - *ssn;
    ssn10 = *ssn - 10.f;
    for (i__ = 1; i__ <= 7; ++i__) {
	for (j = 1; j <= 61; ++j) {
/* L210: */
	    one_1.esmcof[i__ + j * 7 - 8] = (xesmcf[i__ + (j + 61) * 7 - 435] 
		    * ssn150 + xesmcf[i__ + (j + 122) * 7 - 435] * ssn10) / 
		    140.f;
	}
    }
    ssn125 = 125.f - *ssn;
    ssn25 = *ssn - 25.f;
    for (i__ = 1; i__ <= 29; ++i__) {
	for (j = 1; j <= 16; ++j) {
/* L220: */
	    two_1.hmym[i__ + j * 29 - 30] = (xpmap[i__ + (j + 16) * 29 - 494] 
		    * ssn125 + xpmap[i__ + (j + 32) * 29 - 494] * ssn25) / 
		    100.f;
	}
    }
    for (i__ = 1; i__ <= 5; ++i__) {
	for (j = 1; j <= 55; ++j) {
	    one_1.eslcof[i__ + j * 5 - 6] = (xeslcf[i__ + (j + 55) * 5 - 281] 
		    * ssn150 + xeslcf[i__ + (j + 110) * 5 - 281] * ssn10) / 
		    140.f;
/* L230: */
	    one_1.esucof[i__ + j * 5 - 6] = (xesucf[i__ + (j + 55) * 5 - 281] 
		    * ssn150 + xesucf[i__ + (j + 110) * 5 - 281] * ssn10) / 
		    140.f;
	}
    }
    for (i__ = 1; i__ <= 9; ++i__) {
	for (j = 1; j <= 49; ++j) {
/* L240: */
	    one_1.fm3cof[i__ + j * 9 - 10] = (xfm3cf[i__ + (j + 49) * 9 - 451]
		     * ssn100 + xfm3cf[i__ + (j + 98) * 9 - 451] * *ssn) / 
		    100.f;
	}
    }
    for (i__ = 1; i__ <= 9; ++i__) {
	for (j = 1; j <= 22; ++j) {
/* L250: */
	    one_1.ercof[i__ + j * 9 - 10] = (xercof[i__ + (j + 22) * 9 - 208] 
		    * ssn150 + xercof[i__ + (j + 44) * 9 - 208] * ssn10) / 
		    140.f;
	}
    }
    goto L500;
/* ***************************************************************** */
L300:
    s_paus("END OF FILE ON DATA BASE in REDMAP", (ftnlen)34);
    goto L500;
L400:
    s_paus("ERROR ON DATA BASE READ in REDMAP", (ftnlen)33);
L500:
    cl__1.cerr = 0;
    cl__1.cunit = 27;
    cl__1.csta = 0;
    f_clos(&cl__1);
    return 0;
} /* redmap_ */

