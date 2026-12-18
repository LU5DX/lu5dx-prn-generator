/* ./voacapw/areamap.f -- translated by f2c (version 20200916).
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
    integer nparms, nlevels[5];
    real conlevels[50]	/* was [10][5] */;
    integer ishades[50]	/* was [10][5] */;
    real xmin, xmax, ymin, ymax;
    integer ngrid, gridtype, method, ipath, icoeffs;
    real montha[25];
    integer ssna[25];
    real qindexa[25];
    integer ihour[25];
    real freq[25];
    integer noise;
    real amind;
    integer xlufp, rsn;
    real pmp, dmpx, fprob[4], design_freq__, beam_main__, txpower, rec_gain__,
	     rec_bear__;
    char color[36], cityname[12], parms[30], tlatdeg[10], tlondeg[10], tname[
	    20], platdeg[10], plondeg[10], pname[20], xmtr_dir__[8], 
	    xmtr_file__[12], xmtr_model__[10], rec_dir__[8], rec_file__[12];
} zantenna_;

#define zantenna_1 zantenna_

/* Table of constant values */

static integer c__2 = 2;
static integer c__1 = 1;
static integer c__29 = 29;
static integer c__25 = 25;
static integer c__4 = 4;
static integer c__70 = 70;
static integer c__12 = 12;
static integer c__13 = 13;
static integer c__5 = 5;
static integer c__3 = 3;
static integer c__6 = 6;
static integer c__80 = 80;
static real c_b303 = 1.f;
static integer c__0 = 0;
static real c_b308 = 0.f;
static integer c__30 = 30;
static integer c__11 = 11;

/* Subroutine */ int areamap_(char *area, char *filename, char *fileout, char 
	*meth, ftnlen area_len, ftnlen filename_len, ftnlen fileout_len, 
	ftnlen meth_len)
{
    /* Initialized data */

    static char system_type__[4] = "UNIX";
    static integer iyear = 1993;

    /* Format strings */
    static char fmt_806[] = "(10x,a,i4,10(i3,1x,f7.2))";
    static char fmt_810[] = "(10x,i5,f10.3,2i5,2f10.3)";
    static char fmt_811[] = "(10x,i5,f10.3,2i5,i10)";
    static char fmt_812[] = "(10x,1x,a21,1x,7x,2f6.1)";
    static char fmt_813[] = "(10x,1x,a21,1x,f7.3,f6.1,1x,f10.4)";
    static char fmt_1[] = "(\002COMMENT   \002,a6,4x,a)";
    static char fmt_2[] = "(\002COMMENT   \002,6i5,1x,a,/,\002COMMENT   \002"
	    ",2f10.4,1x,a20,1x,f6.1,1x,a,/\002AREA      \002,2f10.4,4f10.2,3i"
	    "5)";
    static char fmt_3[] = "(\002COMMENT   Parameters:\002,i5)";
    static char fmt_6[] = "(\002COMMENT   \002,a,i4,10(i2,\002=\002,f7.2))";
    static char fmt_7[] = "(\002COMMENT   \002,2f10.4,1x,a20,1x,f6.1,1x,a,"
	    "/\002ZONES     \002,a)";
    static char fmt_101[] = "(\002TIME      \002,4i5)";
    static char fmt_102[] = "(\002MONTH     \002,i5,f5.2)";
    static char fmt_103[] = "(\002MONTH     \002,2i5)";
    static char fmt_104[] = "(\002SUNSPOT   \002,f5.0,f5.2)";
    static char fmt_105[] = "(\002LABEL     \002,2a20)";
    static char fmt_106[] = "(\002CIRCUIT   \002,f5.2,a1,3(f9.2,a1),2x,a1,1x"
	    ",i5)";
    static char fmt_107[] = "(a10,a20,f7.2,a1,f10.2,a1,2x,a1,5x,\002D\002)";
    static char fmt_216[] = "(\002SYSTEM    \002,f10.4,f5.2,i5,f5.1)";
    static char fmt_215[] = "(\002SYSTEM    \002,2f5.0,f5.2,f5.0,f5.1,2f5.2)";
    static char fmt_217[] = "(\002NOIS      \002,4i5)";
    static char fmt_116[] = "(\002FPROB     \002,4f5.2)";
    static char fmt_117[] = "(\002ANTENNA   \002,4i5,f10.3,\002[\002,a21,"
	    "\002]\002,a5,f10.4)";
    static char fmt_119[] = "(\002ANTENNA   \002,4i5,f10.3,\002[\002,a21,"
	    "\002]\002,f5.1,f10.4)";
    static char fmt_118[] = "(\002METHOD    \002,2i5)";
    static char fmt_901[] = "(\002In areamap, err=\002,i5,\002 Could not OPE"
	    "N file:\002,a)";

    /* System generated locals */
    address a__1[2], a__2[4], a__3[3], a__4[5];
    integer i__1[2], i__2, i__3, i__4[4], i__5[3], i__6[5];
    real r__1, r__2, r__3, r__4;
    char ch__1[192], ch__2[193], ch__3[148];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_cmp(char *, char *, ftnlen, ftnlen), s_rsfi(icilist *), e_rsfi(
	    void), s_wsfi(icilist *), e_wsfi(void), f_clos(cllist *), s_wsfe(
	    cilist *), e_wsfe(void);

    /* Local variables */
    static char beam_alf__[5], data_dir__[128];
    extern /* Subroutine */ int getfreqs_(real *, real *, integer *);
    static char xmtrfile[21];
    static integer i__, j;
    static char grid_file__[70];
    static real areafreqs[11];
    static integer ii, error_code__;
    static char alf[80], ich[1];
    static integer nch, ios;
    static char pew[1], tew[1], pns[1], tns[1], card[187];
    static integer nchg;
    static char path[5];
    static real plat, tlat, plon;
    static integer npsl;
    static real tlon;
    extern /* Subroutine */ int antfile_name__(char *, char *, ftnlen, ftnlen)
	    ;
    static integer bandw;
    static char model[6];
    static real tlatd, platd, plond, tlond;
    static char sufix[5];
    static integer npage0;
    static char coeffs[4], cirafz[30];
    extern /* Subroutine */ int gettra_(real *, real *, real *, real *);
    static integer nnoise, nfreqs, layers[6];
    extern /* Subroutine */ int unlink_(char *, integer *, ftnlen);
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int suffix_(char *, integer *, char *, integer *, 
	    ftnlen, ftnlen);
    static real xnoise;
    static char recfile[21];
    extern integer lenchar_(char *, ftnlen);
    extern /* Subroutine */ int col_fmt__(integer *, char *, char *, char *, 
	    ftnlen, ftnlen, ftnlen);
    static char fmt_str__[20];
    static integer nmonths;

    /* Fortran I/O blocks */
    static cilist io___6 = { 0, 29, 1, "(a)", 0 };
    static icilist io___10 = { 0, card+10, 0, "(i5)", 5, 1 };
    static cilist io___13 = { 0, 29, 0, fmt_806, 0 };
    static icilist io___16 = { 0, card+10, 0, "(4f10.1)", 40, 1 };
    static icilist io___17 = { 0, card+10, 0, "(2i5)", 10, 1 };
    static icilist io___18 = { 0, card+10, 0, "(i5)", 5, 1 };
    static icilist io___21 = { 0, fmt_str__, 0, "(A,I0,A)", 20, 1 };
    static icilist io___22 = { 0, card, 0, fmt_str__, 187, 1 };
    static icilist io___23 = { 0, fmt_str__, 0, "(A,I0,A)", 20, 1 };
    static icilist io___24 = { 0, card, 0, fmt_str__, 187, 1 };
    static icilist io___25 = { 0, fmt_str__, 0, "(A,I0,A)", 20, 1 };
    static icilist io___26 = { 0, card, 0, fmt_str__, 187, 1 };
    static icilist io___27 = { 0, fmt_str__, 0, "(A,I0,A)", 20, 1 };
    static icilist io___28 = { 0, card, 0, fmt_str__, 187, 1 };
    static icilist io___29 = { 0, fmt_str__, 0, "(A,I0,A)", 20, 1 };
    static icilist io___30 = { 0, card, 0, fmt_str__, 187, 1 };
    static icilist io___31 = { 0, card, 0, fmt_810, 187, 1 };
    static icilist io___32 = { 0, card, 0, fmt_811, 187, 1 };
    static icilist io___34 = { 0, card, 0, "(10x,4f5.2)", 187, 1 };
    static icilist io___35 = { 0, card, 0, fmt_812, 187, 1 };
    static icilist io___37 = { 0, card, 0, fmt_813, 187, 1 };
    static icilist io___51 = { 0, sufix, 0, "(3h.da,i1)", 5, 1 };
    static icilist io___52 = { 0, sufix, 0, "(3h.da,i2)", 5, 1 };
    static cilist io___54 = { 0, 29, 0, fmt_1, 0 };
    static cilist io___55 = { 0, 29, 0, fmt_2, 0 };
    static cilist io___56 = { 0, 29, 0, fmt_3, 0 };
    static cilist io___57 = { 0, 29, 0, fmt_6, 0 };
    static cilist io___58 = { 0, 29, 0, fmt_7, 0 };
    static cilist io___59 = { 0, 32, 1, "(a)", 0 };
    static cilist io___60 = { 0, 29, 0, "(a)", 0 };
    static cilist io___61 = { 0, 29, 0, "(10hCOEFFS    ,a)", 0 };
    static cilist io___62 = { 0, 29, 0, fmt_101, 0 };
    static cilist io___63 = { 0, 29, 0, fmt_102, 0 };
    static cilist io___64 = { 0, 29, 0, fmt_103, 0 };
    static cilist io___65 = { 0, 29, 0, fmt_104, 0 };
    static cilist io___66 = { 0, 29, 0, fmt_104, 0 };
    static cilist io___69 = { 0, 29, 0, "(11hFREQUENCY $,11f6.3)", 0 };
    static cilist io___70 = { 0, 29, 0, "(10hFREQUENCY ,11f5.2)", 0 };
    static cilist io___71 = { 0, 29, 0, "(10hFREQ      ,10f7.3)", 0 };
    static cilist io___80 = { 0, 29, 0, fmt_105, 0 };
    static cilist io___81 = { 0, 29, 0, fmt_106, 0 };
    static cilist io___82 = { 0, 29, 0, fmt_107, 0 };
    static cilist io___83 = { 0, 29, 0, fmt_107, 0 };
    static cilist io___85 = { 0, 29, 0, fmt_216, 0 };
    static cilist io___86 = { 0, 29, 0, fmt_215, 0 };
    static cilist io___88 = { 0, 29, 0, fmt_217, 0 };
    static cilist io___89 = { 0, 29, 0, fmt_116, 0 };
    static icilist io___91 = { 0, beam_alf__, 0, "(f5.1)", 5, 1 };
    static icilist io___92 = { 0, beam_alf__, 0, "(f5.0)", 5, 1 };
    static cilist io___93 = { 0, 29, 0, fmt_117, 0 };
    static cilist io___94 = { 0, 29, 0, fmt_119, 0 };
    static cilist io___96 = { 0, 29, 0, fmt_118, 0 };
    static cilist io___97 = { 0, 29, 0, "(7HEXECUTE)", 0 };
    static cilist io___98 = { 0, 29, 0, "(4HQUIT)", 0 };
    static cilist io___99 = { 0, 6, 0, fmt_901, 0 };


/* ********************************************************** */
/*          Execute with: */
/*                call areamap(area,filename,fileout,meth) */
/*          where: */
/*                area     = 'A' = normal  area coverage */
/*                         = 'I' = INVERSE area coverage */
/*                filename = input data file name to process */
/*                fileout  = output data file name to create */
/*                           If method={c,p} make fileout.da? files */
/*                meth     = 'm' = map only */
/*                         = 'c' = map with contours */
/*                         = 'p' = calculations & plots */
/* ********************************************************** */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */

/* Header file of ficepac.hdr */
/* to declare fields for data entry for area coverage Windows version */

/*  parameters to contour */
/*  contour levels */
/*  shading colors */
/* The followin arrays are dimensioned according to the max */
/* number of area calcs we're performing. */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* jw      integer*2 error_code */
/* jw      character tns*1,tew*1,pns*1,pew*1,alf*80,sufix*4,path*5,coeffs*4 */
/*      character system_type*4,beam_alf*5,card*90,data_dir*9 */
/* jw      data system_type/'DOS '/ */
/* jw      call DOScolr                      !  read color table */
/* jw      call WINcolr                      !  read Windows color table */
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.areadir, (ftnlen)128) - 0, a__1[0] = 
	    crun_directory__1.areadir;
    i__1[1] = 1, a__1[1] = "/";
    s_cat(data_dir__, a__1, i__1, &c__2, (ftnlen)128);
    if (*(unsigned char *)area == 'I') {
/* Writing concatenation */
	i__1[0] = lenchar_(crun_directory__1.areainv, (ftnlen)128), a__1[0] = 
		crun_directory__1.areainv;
	i__1[1] = 1, a__1[1] = "/";
	s_cat(data_dir__, a__1, i__1, &c__2, (ftnlen)128);
    }
    o__1.oerr = 1;
    o__1.ounit = 29;
    o__1.ofnmlen = lenchar_(data_dir__, (ftnlen)128) + 64;
/* Writing concatenation */
    i__1[0] = lenchar_(data_dir__, (ftnlen)128), a__1[0] = data_dir__;
    i__1[1] = 64, a__1[1] = filename;
    s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)192);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    ios = f_open(&o__1);
    if (ios != 0) {
	goto L900;
    }
    al__1.aerr = 0;
    al__1.aunit = 29;
    f_rew(&al__1);
    s_copy(cirafz, "      ", (ftnlen)30, (ftnlen)6);
L800:
    i__2 = s_rsfe(&io___6);
    if (i__2 != 0) {
	goto L890;
    }
    i__2 = do_fio(&c__1, card, (ftnlen)187);
    if (i__2 != 0) {
	goto L890;
    }
    i__2 = e_rsfe();
    if (i__2 != 0) {
	goto L890;
    }
    if (s_cmp(card, "Model    :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(model, card + 10, (ftnlen)6, (ftnlen)6);
    } else if (s_cmp(card, "Colors   :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(alf, card + 10, (ftnlen)80, (ftnlen)80);
/*          read COLOR & CITYNAME whether OLD or NEW format */
	col_fmt__(&c__29, alf, zantenna_1.color, zantenna_1.cityname, (ftnlen)
		80, (ftnlen)6, (ftnlen)12);
    } else if (s_cmp(card, "Nparms   :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___10);
	do_fio(&c__1, (char *)&zantenna_1.nparms, (ftnlen)sizeof(integer));
	e_rsfi();
	for (i__ = 1; i__ <= 5; ++i__) {
	    s_copy(zantenna_1.parms + (i__ - 1) * 6, "      ", (ftnlen)6, (
		    ftnlen)6);
	    zantenna_1.nlevels[i__ - 1] = 0;
	    for (j = 1; j <= 10; ++j) {
		zantenna_1.conlevels[j + i__ * 10 - 11] = -1.f;
/* L803: */
		zantenna_1.ishades[j + i__ * 10 - 11] = -1;
	    }
	}
	i__2 = zantenna_1.nparms;
	for (i__ = 1; i__ <= i__2; ++i__) {
/* L805: */
	    s_rsfe(&io___13);
	    do_fio(&c__1, zantenna_1.parms + (i__ - 1) * 6, (ftnlen)6);
	    do_fio(&c__1, (char *)&zantenna_1.nlevels[i__ - 1], (ftnlen)
		    sizeof(integer));
	    i__3 = zantenna_1.nlevels[i__ - 1];
	    for (j = 1; j <= i__3; ++j) {
		do_fio(&c__1, (char *)&zantenna_1.ishades[j + i__ * 10 - 11], 
			(ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&zantenna_1.conlevels[j + i__ * 10 - 11]
			, (ftnlen)sizeof(real));
	    }
	    e_rsfe();
	}
    } else if (s_cmp(card, "Transmit :", (ftnlen)10, (ftnlen)10) == 0 || 
	    s_cmp(card, "Receive  :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(zantenna_1.tlatdeg, card + 10, (ftnlen)10, (ftnlen)10);
	s_copy(zantenna_1.tlondeg, card + 20, (ftnlen)10, (ftnlen)10);
	s_copy(zantenna_1.tname, card + 30, (ftnlen)20, (ftnlen)20);
	s_copy(path, card + 51, (ftnlen)5, (ftnlen)5);
	if (*(unsigned char *)path == 'L') {
	    s_copy(path, "Long ", (ftnlen)5, (ftnlen)5);
	    npsl = 1;
	} else {
	    s_copy(path, "Short", (ftnlen)5, (ftnlen)5);
	    npsl = 0;
	}
    } else if (s_cmp(card, "Pcenter  :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(zantenna_1.platdeg, card + 10, (ftnlen)10, (ftnlen)10);
	s_copy(zantenna_1.plondeg, card + 20, (ftnlen)10, (ftnlen)10);
	s_copy(zantenna_1.pname, card + 30, (ftnlen)20, (ftnlen)20);
    } else if (s_cmp(card, "Area     :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___16);
	do_fio(&c__1, (char *)&zantenna_1.xmin, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.xmax, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.ymin, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.ymax, (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "Gridsize :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___17);
	do_fio(&c__1, (char *)&zantenna_1.ngrid, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&zantenna_1.gridtype, (ftnlen)sizeof(integer));
	e_rsfi();
    } else if (s_cmp(card, "Method   :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___18);
	do_fio(&c__1, (char *)&zantenna_1.method, (ftnlen)sizeof(integer));
	e_rsfi();
    } else if (s_cmp(card, "Coeffs   :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(coeffs, card + 10, (ftnlen)4, (ftnlen)4);
/* The following inputs have been modified to work with a larger */
/* number of area plots */
    } else if (s_cmp(card, "Months   :", (ftnlen)10, (ftnlen)10) == 0) {
	s_wsfi(&io___21);
	do_fio(&c__1, "(10x,", (ftnlen)5);
	do_fio(&c__1, (char *)&c__25, (ftnlen)sizeof(integer));
	do_fio(&c__1, "f7.2)", (ftnlen)5);
	e_wsfi();
	s_rsfi(&io___22);
	do_fio(&c__25, (char *)&zantenna_1.montha[0], (ftnlen)sizeof(real));
	e_rsfi();
	for (i__ = 1; i__ <= 25; ++i__) {
/*  fix old integer months (before MONTH.DAY) */
	    if (zantenna_1.montha[i__ - 1] > 0.f && zantenna_1.montha[i__ - 1]
		     < 1.f) {
		zantenna_1.montha[i__ - 1] *= 100.f;
	    }
/* L305: */
	}
    } else if (s_cmp(card, "Ssns     :", (ftnlen)10, (ftnlen)10) == 0) {
	s_wsfi(&io___23);
	do_fio(&c__1, "(10x,", (ftnlen)5);
	do_fio(&c__1, (char *)&c__25, (ftnlen)sizeof(integer));
	do_fio(&c__1, "I7)", (ftnlen)3);
	e_wsfi();
	s_rsfi(&io___24);
	do_fio(&c__25, (char *)&zantenna_1.ssna[0], (ftnlen)sizeof(integer));
	e_rsfi();
    } else if (s_cmp(card, "Qindexs  :", (ftnlen)10, (ftnlen)10) == 0) {
	s_wsfi(&io___25);
	do_fio(&c__1, "(10x,", (ftnlen)5);
	do_fio(&c__1, (char *)&c__25, (ftnlen)sizeof(integer));
	do_fio(&c__1, "I7)", (ftnlen)3);
	e_wsfi();
	s_rsfi(&io___26);
	do_fio(&c__25, (char *)&zantenna_1.qindexa[0], (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "Hours    :", (ftnlen)10, (ftnlen)10) == 0) {
	s_wsfi(&io___27);
	do_fio(&c__1, "(10x,", (ftnlen)5);
	do_fio(&c__1, (char *)&c__25, (ftnlen)sizeof(integer));
	do_fio(&c__1, "I7)", (ftnlen)3);
	e_wsfi();
	s_rsfi(&io___28);
	do_fio(&c__25, (char *)&zantenna_1.ihour[0], (ftnlen)sizeof(integer));
	e_rsfi();
    } else if (s_cmp(card, "Freqs    :", (ftnlen)10, (ftnlen)10) == 0) {
	s_wsfi(&io___29);
	do_fio(&c__1, "(10x,", (ftnlen)5);
	do_fio(&c__1, (char *)&c__25, (ftnlen)sizeof(integer));
	do_fio(&c__1, "f7.3)", (ftnlen)5);
	e_wsfi();
	s_rsfi(&io___30);
	do_fio(&c__25, (char *)&zantenna_1.freq[0], (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "System   :", (ftnlen)10, (ftnlen)10) == 0) {
	if (s_cmp(model, "ICEPAC", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"VOACAP", (ftnlen)6, (ftnlen)6) == 0) {
	    s_rsfi(&io___31);
	    do_fio(&c__1, (char *)&zantenna_1.noise, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.amind, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.xlufp, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.rsn, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.pmp, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.dmpx, (ftnlen)sizeof(real));
	    e_rsfi();
	} else if (s_cmp(model, "REC533", (ftnlen)6, (ftnlen)6) == 0) {
	    s_rsfi(&io___32);
	    do_fio(&c__1, (char *)&zantenna_1.noise, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.amind, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.xlufp, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.rsn, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&bandw, (ftnlen)sizeof(integer));
	    e_rsfi();
	}
    } else if (s_cmp(card, "Fprob    :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___34);
	do_fio(&c__4, (char *)&zantenna_1.fprob[0], (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "Rec Ants :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___35);
	do_fio(&c__1, recfile, (ftnlen)21);
	do_fio(&c__1, (char *)&zantenna_1.rec_gain__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.rec_bear__, (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "Tx Ants  :", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___37);
	do_fio(&c__1, xmtrfile, (ftnlen)21);
	do_fio(&c__1, (char *)&zantenna_1.design_freq__, (ftnlen)sizeof(real))
		;
	do_fio(&c__1, (char *)&zantenna_1.beam_main__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.txpower, (ftnlen)sizeof(real));
	e_rsfi();
    } else if (s_cmp(card, "Zones    :", (ftnlen)10, (ftnlen)10) == 0) {
	s_copy(cirafz, card + 10, (ftnlen)30, (ftnlen)30);
/*  CIRAF zones to calculate */
	s_copy(zantenna_1.platdeg, zantenna_1.tlatdeg, (ftnlen)10, (ftnlen)10)
		;
	s_copy(zantenna_1.plondeg, zantenna_1.tlondeg, (ftnlen)10, (ftnlen)10)
		;
	s_copy(zantenna_1.pname, zantenna_1.tname, (ftnlen)20, (ftnlen)20);
    }
    goto L800;
L890:
    cl__1.cerr = 0;
    cl__1.cunit = 29;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* ******************************************** */
    for (i__ = 1; i__ <= 6; ++i__) {
	layers[i__ - 1] = -1;
	*(unsigned char *)ich = *(unsigned char *)&zantenna_1.color[(i__ - 1) 
		* 6];
	if (*(unsigned char *)ich >= '0' && *(unsigned char *)ich <= '9') {
	    layers[i__ - 1] = *(unsigned char *)ich - '0';
	}
/* L10: */
    }
    gettra_(&tlat, &tlon, &plat, &plon);
/*  convert to decimal degrees */
    for (nmonths = 1; nmonths <= 25; ++nmonths) {
/*  find out how many months */
	if (zantenna_1.montha[nmonths - 1] == 0.f) {
	    goto L25;
	}
/* L20: */
    }
L25:
    --nmonths;
    if (*(unsigned char *)meth == 'm') {
	nmonths = 1;
/*  only 1 plot for map only */
	s_copy(model, "      ", (ftnlen)6, (ftnlen)6);
/*  map only, no calculation model */
    }
/*      nch=lcount(filename,30) */
/* Writing concatenation */
    i__4[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rootdir;
    i__4[1] = 128, a__2[1] = data_dir__;
    i__4[2] = nch - 2, a__2[2] = filename;
    i__4[3] = 2, a__2[3] = "g?";
    s_cat(grid_file__, a__2, i__4, &c__4, (ftnlen)70);
    nchg = lcount_(grid_file__, &c__70, (ftnlen)70);
    for (ii = 1; ii <= 25; ++ii) {
/* jw      call yieldit                   !  yield for windows control */
/*  create a file for each plot */
	if (ii <= 9) {
	    s_wsfi(&io___51);
	    do_fio(&c__1, (char *)&ii, (ftnlen)sizeof(integer));
	    e_wsfi();
	    suffix_(fileout, &c__12, sufix, &c__4, (ftnlen)64, (ftnlen)5);
/*  append suffix */
	} else {
	    s_wsfi(&io___52);
	    do_fio(&c__1, (char *)&ii, (ftnlen)sizeof(integer));
	    e_wsfi();
	    suffix_(fileout, &c__13, sufix, &c__5, (ftnlen)64, (ftnlen)5);
/*  append suffix */
	}
/* jw      call erase@(fileout,error_code)!  delete file first */
/* Writing concatenation */
	i__5[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__3[0] = 
		crun_directory__1.rundir;
	i__5[1] = 1, a__3[1] = "/";
	i__5[2] = 64, a__3[2] = fileout;
	s_cat(ch__2, a__3, i__5, &c__3, (ftnlen)193);
	unlink_(ch__2, &error_code__, lenchar_(crun_directory__1.rundir, (
		ftnlen)128) + 65);
/*  delete file first */
	*(unsigned char *)&grid_file__[nchg - 1] = *(unsigned char *)&sufix[3]
		;
/* jw      call erase@(grid_file,error_code)!  delete *.vg? files */
	unlink_(grid_file__, &error_code__, (ftnlen)70);
/*  delete *.vg? files */
	if (ii > nmonths) {
	    goto L500;
	}
/*      open(29,file=rundir(1:nch_run)//sep//fileout) */
	o__1.oerr = 0;
	o__1.ounit = 29;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 65;
/* Writing concatenation */
	i__5[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__3[0] = 
		crun_directory__1.rundir;
	i__5[1] = 1, a__3[1] = "/";
	i__5[2] = 64, a__3[2] = fileout;
	s_cat(ch__2, a__3, i__5, &c__3, (ftnlen)193);
	o__1.ofnm = ch__2;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 29;
	f_rew(&al__1);
	s_wsfe(&io___54);
	do_fio(&c__1, model, (ftnlen)6);
	do_fio(&c__1, filename, (ftnlen)64);
	e_wsfe();
	if (s_cmp(cirafz, "          ", (ftnlen)10, (ftnlen)10) == 0) {
/*  normal area */
	    s_wsfe(&io___55);
	    do_fio(&c__6, (char *)&layers[0], (ftnlen)sizeof(integer));
	    do_fio(&c__1, zantenna_1.cityname, (ftnlen)12);
	    do_fio(&c__1, (char *)&tlat, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&tlon, (ftnlen)sizeof(real));
	    do_fio(&c__1, zantenna_1.tname, (ftnlen)20);
	    do_fio(&c__1, (char *)&zantenna_1.beam_main__, (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, path, (ftnlen)5);
	    do_fio(&c__1, (char *)&plat, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&plon, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.xmin, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.xmax, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.ymin, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.ymax, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.ngrid, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.ngrid, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.gridtype, (ftnlen)sizeof(
		    integer));
	    e_wsfe();
	    if (*(unsigned char *)meth == 'm') {
		goto L500;
	    }
/*  don't output model info */
	    s_wsfe(&io___56);
	    do_fio(&c__1, (char *)&zantenna_1.nparms, (ftnlen)sizeof(integer))
		    ;
	    e_wsfe();
	    i__3 = zantenna_1.nparms;
	    for (i__ = 1; i__ <= i__3; ++i__) {
/* L5: */
		s_wsfe(&io___57);
		do_fio(&c__1, zantenna_1.parms + (i__ - 1) * 6, (ftnlen)6);
		do_fio(&c__1, (char *)&zantenna_1.nlevels[i__ - 1], (ftnlen)
			sizeof(integer));
		i__2 = zantenna_1.nlevels[i__ - 1];
		for (j = 1; j <= i__2; ++j) {
		    do_fio(&c__1, (char *)&zantenna_1.ishades[j + i__ * 10 - 
			    11], (ftnlen)sizeof(integer));
		    do_fio(&c__1, (char *)&zantenna_1.conlevels[j + i__ * 10 
			    - 11], (ftnlen)sizeof(real));
		}
		e_wsfe();
	    }
	} else {
	    s_wsfe(&io___58);
	    do_fio(&c__1, (char *)&tlat, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&tlon, (ftnlen)sizeof(real));
	    do_fio(&c__1, zantenna_1.tname, (ftnlen)20);
	    do_fio(&c__1, (char *)&zantenna_1.beam_main__, (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, path, (ftnlen)5);
	    do_fio(&c__1, cirafz, (ftnlen)30);
	    e_wsfe();
	}
/* ****************************************************************** */
	if (s_cmp(model, "VOACAP", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"ICEPAC", (ftnlen)6, (ftnlen)6) == 0) {
/*             Copy defaults from VOACAP.DEF */
	    o__1.oerr = 1;
	    o__1.ounit = 32;
	    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 
		    20;
/* Writing concatenation */
	    i__6[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__4[
		    0] = crun_directory__1.rootdir;
	    i__6[1] = 1, a__4[1] = "/";
	    i__6[2] = 8, a__4[2] = "database";
	    i__6[3] = 1, a__4[3] = "/";
	    i__6[4] = 10, a__4[4] = "voacap.def";
	    s_cat(ch__3, a__4, i__6, &c__5, (ftnlen)148);
	    o__1.ofnm = ch__3;
	    o__1.orl = 0;
	    o__1.osta = "old";
	    o__1.oacc = 0;
	    o__1.ofm = 0;
	    o__1.oblnk = 0;
	    i__2 = f_open(&o__1);
	    if (i__2 != 0) {
		goto L100;
	    }
L90:
	    i__2 = s_rsfe(&io___59);
	    if (i__2 != 0) {
		goto L99;
	    }
	    i__2 = do_fio(&c__1, alf, (ftnlen)80);
	    if (i__2 != 0) {
		goto L99;
	    }
	    i__2 = e_rsfe();
	    if (i__2 != 0) {
		goto L99;
	    }
	    nch = lcount_(alf, &c__80, (ftnlen)80);
	    s_wsfe(&io___60);
	    do_fio(&c__1, alf, nch);
	    e_wsfe();
	    goto L90;
L99:
	    cl__1.cerr = 0;
	    cl__1.cunit = 32;
	    cl__1.csta = 0;
	    f_clos(&cl__1);
	}
/* *************************************************************** */
L100:
	s_wsfe(&io___61);
	do_fio(&c__1, coeffs, (ftnlen)4);
	e_wsfe();
	s_wsfe(&io___62);
	do_fio(&c__1, (char *)&zantenna_1.ihour[ii - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&zantenna_1.ihour[ii - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	e_wsfe();
/*  always UT */
	if (s_cmp(model, "ICEPAC", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"VOACAP", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___63);
	    do_fio(&c__1, (char *)&iyear, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.montha[ii - 1], (ftnlen)sizeof(
		    real));
	    e_wsfe();
	} else {
	    s_wsfe(&io___64);
	    do_fio(&c__1, (char *)&iyear, (ftnlen)sizeof(integer));
	    i__2 = (integer) zantenna_1.montha[ii - 1];
	    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
	if (s_cmp(model, "VOACAP", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"REC533", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___65);
	    r__1 = (real) zantenna_1.ssna[ii - 1];
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    e_wsfe();
	} else if (s_cmp(model, "ICEPAC", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___66);
	    r__1 = (real) zantenna_1.ssna[ii - 1];
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.qindexa[ii - 1], (ftnlen)sizeof(
		    real));
	    e_wsfe();
	}
	if (s_cmp(model, "VOACAP", (ftnlen)6, (ftnlen)6) == 0) {
	    getfreqs_(&zantenna_1.freq[ii - 1], areafreqs, &nfreqs);
	    s_wsfe(&io___69);
	    i__2 = nfreqs;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		do_fio(&c__1, (char *)&areafreqs[i__ - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	} else if (s_cmp(model, "ICEPAC", (ftnlen)6, (ftnlen)6) == 0) {
	    getfreqs_(&zantenna_1.freq[ii - 1], areafreqs, &nfreqs);
	    s_wsfe(&io___70);
	    i__2 = nfreqs;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		do_fio(&c__1, (char *)&areafreqs[i__ - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	} else {
	    getfreqs_(&zantenna_1.freq[ii - 1], areafreqs, &nfreqs);
	    s_wsfe(&io___71);
	    i__2 = nfreqs;
	    for (i__ = 1; i__ <= i__2; ++i__) {
		do_fio(&c__1, (char *)&areafreqs[i__ - 1], (ftnlen)sizeof(
			real));
	    }
	    e_wsfe();
	}
	tlatd = tlat;
	*(unsigned char *)tns = 'N';
	if (tlatd < 0.f) {
	    *(unsigned char *)tns = 'S';
	}
	tlond = tlon;
	if (tlond > 180.f) {
	    tlond += -360.f;
	}
	*(unsigned char *)tew = 'E';
	if (tlond < 0.f) {
	    *(unsigned char *)tew = 'W';
	}
	platd = plat;
	*(unsigned char *)pns = 'N';
	if (platd < 0.f) {
	    *(unsigned char *)pns = 'S';
	}
	plond = plon;
	if (plond > 180.f) {
	    plond += -360.f;
	}
	*(unsigned char *)pew = 'E';
	if (plond < 0.f) {
	    *(unsigned char *)pew = 'W';
	}
	if (s_cmp(model, "VOACAP", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"ICEPAC", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___80);
	    do_fio(&c__1, zantenna_1.tname, (ftnlen)20);
	    do_fio(&c__1, zantenna_1.pname, (ftnlen)20);
	    e_wsfe();
	    s_wsfe(&io___81);
	    r__1 = abs(tlatd);
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    do_fio(&c__1, tns, (ftnlen)1);
	    r__2 = abs(tlond);
	    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
	    do_fio(&c__1, tew, (ftnlen)1);
	    r__3 = abs(platd);
	    do_fio(&c__1, (char *)&r__3, (ftnlen)sizeof(real));
	    do_fio(&c__1, pns, (ftnlen)1);
	    r__4 = abs(plond);
	    do_fio(&c__1, (char *)&r__4, (ftnlen)sizeof(real));
	    do_fio(&c__1, pew, (ftnlen)1);
	    do_fio(&c__1, path, (ftnlen)1);
	    do_fio(&c__1, (char *)&npsl, (ftnlen)sizeof(integer));
	    e_wsfe();
	} else if (s_cmp(model, "REC533", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___82);
	    do_fio(&c__1, "TRANS     ", (ftnlen)10);
	    do_fio(&c__1, zantenna_1.tname, (ftnlen)20);
	    r__1 = abs(tlatd);
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    do_fio(&c__1, tns, (ftnlen)1);
	    r__2 = abs(tlond);
	    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
	    do_fio(&c__1, tew, (ftnlen)1);
	    do_fio(&c__1, path, (ftnlen)1);
	    e_wsfe();
	    s_wsfe(&io___83);
	    do_fio(&c__1, "RECVR     ", (ftnlen)10);
	    do_fio(&c__1, zantenna_1.pname, (ftnlen)20);
	    r__1 = abs(platd);
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    do_fio(&c__1, pns, (ftnlen)1);
	    r__2 = abs(plond);
	    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
	    do_fio(&c__1, pew, (ftnlen)1);
	    do_fio(&c__1, path, (ftnlen)1);
	    e_wsfe();
	}
	xnoise = (real) zantenna_1.noise;
	if (zantenna_1.noise == 1) {
	    xnoise = -1.f;
	}
/*  =-140.4 */
	if (zantenna_1.noise == 2) {
	    xnoise = -2.f;
	}
/*  =-144.7 */
	if (zantenna_1.noise == 3) {
	    xnoise = -3.f;
	}
/*  =-150.0 */
	if (zantenna_1.noise == 4) {
	    xnoise = -4.f;
	}
/*  =-164.1 */
	if (zantenna_1.noise == 5) {
	    xnoise = -5.f;
	}
/*  =-138.7 */
	if (zantenna_1.noise == 6) {
	    xnoise = -6.f;
	}
/*  =-152.7 */
	if (s_cmp(model, "REC533", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___85);
	    do_fio(&c__1, (char *)&c_b303, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.amind, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&c__0, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c_b308, (ftnlen)sizeof(real));
	    e_wsfe();
	} else {
	    s_wsfe(&io___86);
	    do_fio(&c__1, (char *)&c_b303, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&xnoise, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.amind, (ftnlen)sizeof(real));
	    r__1 = (real) zantenna_1.xlufp;
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	    r__2 = (real) zantenna_1.rsn;
	    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.pmp, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&zantenna_1.dmpx, (ftnlen)sizeof(real));
	    e_wsfe();
	}
	if (s_cmp(model, "REC533", (ftnlen)6, (ftnlen)6) == 0) {
	    nnoise = zantenna_1.noise;
	    if (nnoise >= 1 && nnoise <= 6) {
		nnoise = -nnoise;
	    }
/*  noise category */
	    s_wsfe(&io___88);
	    i__2 = -nnoise;
	    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&bandw, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.rsn, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&zantenna_1.xlufp, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
	if (s_cmp(model, "VOACAP", (ftnlen)6, (ftnlen)6) == 0 || s_cmp(model, 
		"ICEPAC", (ftnlen)6, (ftnlen)6) == 0) {
	    s_wsfe(&io___89);
	    do_fio(&c__4, (char *)&zantenna_1.fprob[0], (ftnlen)sizeof(real));
	    e_wsfe();
	}
	antfile_name__(xmtrfile, system_type__, (ftnlen)21, (ftnlen)4);
/*          negative beam_main is for NON-terminated horizontal rhombics */
	s_wsfi(&io___91);
	do_fio(&c__1, (char *)&zantenna_1.beam_main__, (ftnlen)sizeof(real));
	e_wsfi();
	if (s_cmp(beam_alf__, "*****", (ftnlen)5, (ftnlen)5) == 0) {
	    s_wsfi(&io___92);
	    do_fio(&c__1, (char *)&zantenna_1.beam_main__, (ftnlen)sizeof(
		    real));
	    e_wsfi();
	}
	s_wsfe(&io___93);
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__30, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&zantenna_1.design_freq__, (ftnlen)sizeof(real))
		;
	do_fio(&c__1, xmtrfile, (ftnlen)21);
	do_fio(&c__1, beam_alf__, (ftnlen)5);
	do_fio(&c__1, (char *)&zantenna_1.txpower, (ftnlen)sizeof(real));
	e_wsfe();
	antfile_name__(recfile, system_type__, (ftnlen)21, (ftnlen)4);
	s_wsfe(&io___94);
	do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__30, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c_b308, (ftnlen)sizeof(real));
	do_fio(&c__1, recfile, (ftnlen)21);
	do_fio(&c__1, (char *)&zantenna_1.rec_bear__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&zantenna_1.rec_gain__, (ftnlen)sizeof(real));
	e_wsfe();
	npage0 = 0;
	s_wsfe(&io___96);
	i__2 = zantenna_1.method + 100;
	do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&npage0, (ftnlen)sizeof(integer));
	e_wsfe();
	s_wsfe(&io___97);
	e_wsfe();
	s_wsfe(&io___98);
	e_wsfe();
L500:
	cl__1.cerr = 0;
	cl__1.cunit = 29;
	cl__1.csta = 0;
	f_clos(&cl__1);
    }
    return 0;
/* *************************************************** */
L900:
    s_wsfe(&io___99);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
/* Writing concatenation */
    i__1[0] = 128, a__1[0] = data_dir__;
    i__1[1] = 64, a__1[1] = filename;
    s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)192);
    do_fio(&c__1, ch__1, (ftnlen)192);
    e_wsfe();
    return 0;
} /* areamap_ */

/* -------------------------------------------------------------------- * */
/* Subroutine */ int getfreqs_(real *freq, real *areafreqs, integer *nfreqs)
{
    /* Format strings */
    static char fmt_121[] = "(\002 Choosing MAXIMUM values from frequency fi"
	    "le:\002,a,/\002 Freqs=\002,11f6.2)";
    static char fmt_122[] = "(\002 TRANSMIT antenna MUST BE non-directional "
	    "for this\002,\002 purpose!\002)";

    /* System generated locals */
    address a__1[3], a__2[4];
    integer i__1, i__2[3], i__3[4];
    char ch__1[141], ch__2[149];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsle(cilist *), do_lio(integer 
	    *, integer *, char *, ftnlen), e_rsle(void), f_clos(cllist *), 
	    s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static char filename[24];
    static integer i__;
    extern integer lenchar_(char *, ftnlen);

    /* Fortran I/O blocks */
    static cilist io___101 = { 0, 41, 0, 0, 0 };
    static cilist io___103 = { 0, 6, 0, fmt_121, 0 };
    static cilist io___104 = { 0, 6, 0, fmt_122, 0 };


/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
    /* Parameter adjustments */
    --areafreqs;

    /* Function Body */
    areafreqs[1] = *freq;
    *nfreqs = 1;
    if (*freq > .5f) {
	return 0;
    }
/*           get frequencies from areafreq.dat */
/*      nch_run=lcount(rundir,50) */
    o__1.oerr = 1;
    o__1.ounit = 41;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 13;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 12, a__1[2] = "areafreq.dat";
    s_cat(ch__1, a__1, i__2, &c__3, (ftnlen)141);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L100;
    }
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 12, a__1[2] = "areafreq.dat";
    s_cat(filename, a__1, i__2, &c__3, (ftnlen)24);
    goto L110;
L100:
    o__1.oerr = 1;
    o__1.ounit = 41;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 21;
/* Writing concatenation */
    i__3[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rootdir;
    i__3[1] = 8, a__2[1] = "database";
    i__3[2] = 1, a__2[2] = "/";
    i__3[3] = 12, a__2[3] = "areafreq.dat";
    s_cat(ch__2, a__2, i__3, &c__4, (ftnlen)149);
    o__1.ofnm = ch__2;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L200;
    }
/* Writing concatenation */
    i__3[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rootdir;
    i__3[1] = 8, a__2[1] = "database";
    i__3[2] = 1, a__2[2] = "/";
    i__3[3] = 12, a__2[3] = "areafreq.dat";
    s_cat(filename, a__2, i__3, &c__4, (ftnlen)24);
L110:
    al__1.aerr = 0;
    al__1.aunit = 41;
    f_rew(&al__1);
    s_rsle(&io___101);
    do_lio(&c__4, &c__11, (char *)&areafreqs[1], (ftnlen)sizeof(real));
    e_rsle();
    cl__1.cerr = 0;
    cl__1.cunit = 41;
    cl__1.csta = 0;
    f_clos(&cl__1);
    for (i__ = 1; i__ <= 11; ++i__) {
	if (areafreqs[i__] > 0.f) {
	    *nfreqs = i__;
	}
/* L120: */
    }
    s_wsfe(&io___103);
    do_fio(&c__1, filename, (ftnlen)24);
    i__1 = *nfreqs;
    for (i__ = 1; i__ <= i__1; ++i__) {
	do_fio(&c__1, (char *)&areafreqs[i__], (ftnlen)sizeof(real));
    }
    e_wsfe();
    s_wsfe(&io___104);
    e_wsfe();
L200:
    return 0;
} /* getfreqs_ */

/* -------------------------------------------------------------------- * */
/* Subroutine */ int antfile_name__(char *file, char *system_type__, ftnlen 
	file_len, ftnlen system_type_len)
{
    /* Builtin functions */
    integer s_cmp(char *, char *, ftnlen, ftnlen), i_indx(char *, char *, 
	    ftnlen, ftnlen);

    /* Local variables */
    static char dir_good__[1];
    static integer nch, idx;
    static char dir_bad__[1];
    extern /* Subroutine */ int rblankc_(char *, integer *, ftnlen);

    if (s_cmp(system_type__, "DOS ", (ftnlen)4, (ftnlen)4) == 0) {
	*(unsigned char *)dir_bad__ = '/';
	*(unsigned char *)dir_good__ = '\\';
    } else {
	*(unsigned char *)dir_bad__ = '\\';
	*(unsigned char *)dir_good__ = '/';
    }
    nch = 21;
    rblankc_(file, &nch, (ftnlen)21);
/* jw      call lcase(file,nch)       !  convert to lower case */
/*  remove blanks */
    idx = i_indx(file, dir_bad__, (ftnlen)21, (ftnlen)1);
/*  change / or \ to for proper op sys */
    if (idx > 0) {
	*(unsigned char *)&file[idx - 1] = *(unsigned char *)dir_good__;
    }
    return 0;
} /* antfile_name__ */

/* -------------------------------------------------------------------- * */
/* Subroutine */ int gettra_(real *tlat, real *tlon, real *plat, real *plon)
{
    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer nch;
    static char cdeg[10];
    static integer ierr;
    extern /* Subroutine */ int chardeg_(char *, integer *, real *, integer *,
	     ftnlen), rblankc_(char *, integer *, ftnlen);


/* Header file of ficepac.hdr */
/* to declare fields for data entry for area coverage Windows version */

/* ---- converted from module voacapl_defs ---- */
/*  parameters to contour */
/*  contour levels */
/*  shading colors */
/* The followin arrays are dimensioned according to the max */
/* number of area calcs we're performing. */
    s_copy(cdeg, zantenna_1.tlatdeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__0, tlat, &ierr, (ftnlen)10);
    s_copy(cdeg, zantenna_1.tlondeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__1, tlon, &ierr, (ftnlen)10);
    s_copy(cdeg, zantenna_1.platdeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__0, plat, &ierr, (ftnlen)10);
    s_copy(cdeg, zantenna_1.plondeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__1, plon, &ierr, (ftnlen)10);
    return 0;
} /* gettra_ */

/* -------------------------------------------------------------------- * */
/* Subroutine */ int col_fmt__(integer *lu, char *card, char *color, char *
	cityname, ftnlen card_len, ftnlen color_len, ftnlen cityname_len)
{
    /* Initialized data */

    static char cities[6*6] = "BLACK " "black " "RED   " "red   " "BLUE  " 
	    "blue  ";
    static char shads[20*7] = "Black with shading  " "Red   with shading  " 
	    "Black  NO  shading  " "Red    NO  shading  " "Shading, no conto"
	    "urs" "Bin color shading   " "Bin  B/W  shading   ";

    /* Format strings */
    static char fmt_2[] = "(5(a6,4x),a20)";
    static char fmt_1[] = "(6(a6,3x),a)";

    /* System generated locals */
    integer i__1;
    char ch__1[6];
    icilist ici__1;

    /* Builtin functions */
    integer s_rsfi(icilist *), do_fio(integer *, char *, ftnlen), e_rsfi(void)
	    ;
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen), s_wsfi(icilist *), e_wsfi(
	    void), s_rsfe(cilist *), e_rsfe(void);

    /* Local variables */
    extern /* Subroutine */ int colortab_(integer *, char *, ftnlen);
    static integer i__;
    static char color_new__[6*5], ich[1];
    static integer nchc;
    extern integer lcount_(char *, integer *, ftnlen);
    static char shading[20];
    extern /* Character */ VOID col_dos__(char *, ftnlen, integer *, integer *
	    );
    extern integer icoldos_(char *, ftnlen);

    /* Fortran I/O blocks */
    static cilist io___117 = { 0, 0, 0, "(a)", 0 };


/*          read the COLORS & CITYNAME */
/*          handle both OLD & NEW formats */
/*          NEW format is compatible with HP UNIX format */
    /* Parameter adjustments */
    color -= 6;

    /* Function Body */
    if (*(unsigned char *)&card[9] == ':') {
/*  new format */
	ici__1.icierr = 0;
	ici__1.iciend = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 80;
	ici__1.iciunit = card;
	ici__1.icifmt = fmt_2;
	s_rsfi(&ici__1);
	do_fio(&c__5, color_new__, (ftnlen)6);
	do_fio(&c__1, shading, (ftnlen)20);
	e_rsfi();
	i__1 = icoldos_(color_new__, (ftnlen)6);
	col_dos__(ch__1, (ftnlen)6, &i__1, &c__1);
	s_copy(color + 6, ch__1, (ftnlen)6, (ftnlen)6);
/*  GRID */
	i__1 = icoldos_(color_new__ + 6, (ftnlen)6);
	col_dos__(ch__1, (ftnlen)6, &i__1, &c__1);
	s_copy(color + 12, ch__1, (ftnlen)6, (ftnlen)6);
/*  COUNTRIES */
	i__1 = icoldos_(color_new__ + 12, (ftnlen)6);
	col_dos__(ch__1, (ftnlen)6, &i__1, &c__1);
	s_copy(color + 18, ch__1, (ftnlen)6, (ftnlen)6);
/*  ZONES */
	i__1 = icoldos_(color_new__ + 24, (ftnlen)6);
	col_dos__(ch__1, (ftnlen)6, &i__1, &c__1);
	s_copy(color + 30, ch__1, (ftnlen)6, (ftnlen)6);
/* *********************************** */
/*          CITIES (4) is different */
/*  MAINBEAM */
	s_copy(color + 24, "Ignore", (ftnlen)6, (ftnlen)6);
	for (i__ = 1; i__ <= 6; ++i__) {
	    if (s_cmp(color_new__ + 18, cities + (i__ - 1) * 6, (ftnlen)6, (
		    ftnlen)6) == 0) {
		ici__1.icierr = 0;
		ici__1.icirnum = 1;
		ici__1.icirlen = 6;
		ici__1.iciunit = color + 24;
		ici__1.icifmt = "(i1)";
		s_wsfi(&ici__1);
		i__1 = i__ - 1;
		do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
		e_wsfi();
	    }
/* L10: */
	}
	colortab_(&c__4, color + 24, (ftnlen)6);
/* *********************************** */
/*          SHADING (6) is different */
	s_copy(color + 36, "Ignore", (ftnlen)6, (ftnlen)6);
	for (i__ = 1; i__ <= 7; ++i__) {
	    if (s_cmp(shading, shads + (i__ - 1) * 20, (ftnlen)20, (ftnlen)20)
		     == 0) {
		ici__1.icierr = 0;
		ici__1.icirnum = 1;
		ici__1.icirlen = 6;
		ici__1.iciunit = color + 36;
		ici__1.icifmt = "(i1)";
		s_wsfi(&ici__1);
		i__1 = i__ - 1;
		do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
		e_wsfi();
	    }
/* L20: */
	}
	colortab_(&c__6, color + 36, (ftnlen)6);
/* *********************************** */
	io___117.ciunit = *lu;
	s_rsfe(&io___117);
	do_fio(&c__1, card, (ftnlen)80);
	e_rsfe();
/*  read cities file name */
	nchc = lcount_(card, &c__80, (ftnlen)80);
	for (i__ = nchc; i__ >= 1; --i__) {
	    *(unsigned char *)ich = *(unsigned char *)&card[i__ - 1];
	    if (*(unsigned char *)ich == '/' || *(unsigned char *)ich == '\\' 
		    || *(unsigned char *)ich == ':') {
		i__1 = i__;
		s_copy(cityname, card + i__1, (ftnlen)12, nchc - i__1);
		goto L800;
	    }
/* L30: */
	}
    } else {
/*  old format */
	ici__1.icierr = 0;
	ici__1.iciend = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 80;
	ici__1.iciunit = card;
	ici__1.icifmt = fmt_1;
	s_rsfi(&ici__1);
	do_fio(&c__6, color + 6, (ftnlen)6);
	do_fio(&c__1, cityname, (ftnlen)12);
	e_rsfi();
    }
L800:
    if (*(unsigned char *)cityname == ' ') {
	s_copy(cityname, "receive.cty", (ftnlen)12, (ftnlen)11);
    }
    return 0;
} /* col_fmt__ */

/* ----------------------------------------------------------------- */
/* Subroutine */ int colortab_(integer *idx, char *color, ftnlen color_len)
{
    /* Initialized data */

    static char colors[6*16] = "0=Blck" "1=Red " "2=Grn " "3=Yell" "4=Blue" 
	    "5=Magn" "6=Cyan" "7=Grey" "8=DGry" "9=Orng" "A=Lgrn" "B=Brwn" 
	    "C=Lblu" "D=Pink" "E=LLbl" "F=Whit";
    static char contours[6*7] = "0=BLCK" "1=RED " "2=blck" "3=red " "4=Shad" 
	    "5=Bin " "6=bin ";
    static char cities[6*6] = "0=BLCK" "1=blck" "2=RED " "3=red " "4=BLUE" 
	    "5=blue";

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer i__;
    static char ich[1];

/*  set color from color table */
    *(unsigned char *)ich = *(unsigned char *)color;
    if (*idx == 4) {
	goto L50;
    }
/*  Cities   are different */
    if (*idx == 6) {
	goto L100;
    }
/*  Contours are different */
    for (i__ = 1; i__ <= 16; ++i__) {
	if (*(unsigned char *)ich != *(unsigned char *)&colors[(i__ - 1) * 6])
		 {
	    goto L10;
	}
	s_copy(color, colors + (i__ - 1) * 6, (ftnlen)6, (ftnlen)6);
	return 0;
L10:
	;
    }
    s_copy(color, "Ignore", (ftnlen)6, (ftnlen)6);
    return 0;
L50:
    for (i__ = 1; i__ <= 6; ++i__) {
	if (*(unsigned char *)ich != *(unsigned char *)&cities[(i__ - 1) * 6])
		 {
	    goto L60;
	}
	s_copy(color, cities + (i__ - 1) * 6, (ftnlen)6, (ftnlen)6);
	return 0;
L60:
	;
    }
    s_copy(color, "Ignore", (ftnlen)6, (ftnlen)6);
    return 0;
L100:
    for (i__ = 1; i__ <= 7; ++i__) {
	if (*(unsigned char *)ich != *(unsigned char *)&contours[(i__ - 1) * 
		6]) {
	    goto L110;
	}
	s_copy(color, contours + (i__ - 1) * 6, (ftnlen)6, (ftnlen)6);
	return 0;
L110:
	;
    }
    s_copy(color, "Ignore", (ftnlen)6, (ftnlen)6);
    return 0;
} /* colortab_ */

