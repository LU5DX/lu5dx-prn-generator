/* ./voacapw/voacap.f -- translated by f2c (version 20200916).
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
    doublereal montha[10], qindexa[10];
    integer method, icoeffs, year, ssna[10], ihr1, ihr2, ihrinc, itimecode, 
	    ipath;
    real gcdkm, gcdnmi, gcdmi, tazr;
    integer freq[11], noise;
    real amind;
    integer xlufp, rsn;
    real pmp, dmpx, fprob[4], rec_bear__, rec_gain__;
    char methodname[50], tlatdeg[10], tlondeg[10], tname[20], rlatdeg[10], 
	    rlondeg[10], rname[20], rec_dir__[8], rec_file__[12];
} fields_;

#define fields_1 fields_

struct {
    integer numants, index_ant__, minfreq[4], maxfreq[4];
    real design_freq__[4], beam_main__[4], txpower[4];
    char xmtr_dir__[32], xmtr_file__[48], xmtr_model__[40];
} fieldsa_;

#define fieldsa_1 fieldsa_

struct {
    integer nbotlines, linesbot[14];
} cbotlines_;

#define cbotlines_1 cbotlines_

struct {
    integer ntoplines, linestop[7];
} ctoplines_;

#define ctoplines_1 ctoplines_

/* Table of constant values */

static integer c__50 = 50;
static integer c__3 = 3;
static integer c__4 = 4;
static integer c__1 = 1;
static integer c__80 = 80;
static integer c__24 = 24;
static real c_b84 = 1.f;
static integer c__2 = 2;
static integer c__30 = 30;
static real c_b114 = 0.f;
static real c_b127 = -1.f;

/* # ioncap.f */
/* Subroutine */ int voacap_(integer *igraph)
{
    /* Initialized data */

    static char path[1*2] = "S" "L";
    static char coefflist[4*2] = "CCIR" "URSI";

    /* Format strings */
    static char fmt_101[] = "(\002COEFFS    \002,a4)";
    static char fmt_3[] = "(\002TIME      \002,4i5)";
    static char fmt_4[] = "(\002MONTH     \002,i5,10f5.2)";
    static char fmt_2[] = "(\002SUNSPOT   \002,12f5.0)";
    static char fmt_5[] = "(\002LABEL     \002,2a20)";
    static char fmt_6[] = "(\002CIRCUIT   \002,f5.2,a1,3(f9.2,a1),2x,a1,1x,i"
	    "5)";
    static char fmt_111[] = "(\002SYSTEM    \002,f5.0,f5.0,f5.2,f5.0,3f5.2)";
    static char fmt_13[] = "(\002FPROB     \002,4f5.2)";
    static char fmt_11[] = "(\002ANTENNA   \002,4i5,f10.3,\002[\002,a21"
	    ",\002]\002,f5.1,f10.4)";
    static char fmt_7[] = "(\002FREQUENCY \002,11f5.2)";
    static char fmt_17[] = "(\002COMMENT   FREQ \002,11i5)";
    static char fmt_8[] = "(\002METHOD    \002,2i5)";
    static char fmt_23[] = "(\002BOTLINES  \002,14i5)";
    static char fmt_24[] = "(\002TOPLINES  \002,7i5)";

    /* System generated locals */
    address a__1[3], a__2[4];
    integer i__1[3], i__2, i__3[4];
    real r__1, r__2, r__3, r__4;
    char ch__1[140], ch__2[147];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsfe(cilist *), do_fio(integer 
	    *, char *, ftnlen), e_rsfe(void), s_wsfe(cilist *), e_wsfe(void), 
	    f_clos(cllist *);

    /* Local variables */
    extern /* Subroutine */ int benchfix_(char *, real *, real *, ftnlen);
    static integer i__, n;
    static char alf[80];
    static integer nch, met;
    static char rew[1], tew[1], rns[1], tns[1];
    static real rlat, tlat, rlon, tlon;
    static char antfile_name__[21];
    static integer iflag;
    static real rlatd, tlatd, rlond, tlond;
    extern /* Subroutine */ int gettr_(real *, real *, real *, real *);
    static integer npage0;
    extern integer lcount_(char *, integer *, ftnlen);
    static real xnoise;
    extern /* Subroutine */ int antfile_(char *, char *, char *, ftnlen, 
	    ftnlen, ftnlen);
    static integer nch_run__;

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 32, 1, "(a)", 0 };
    static cilist io___7 = { 0, 31, 0, "(a)", 0 };
    static cilist io___8 = { 0, 31, 0, fmt_101, 0 };
    static cilist io___9 = { 0, 31, 0, fmt_3, 0 };
    static cilist io___11 = { 0, 31, 0, fmt_3, 0 };
    static cilist io___12 = { 0, 31, 0, fmt_3, 0 };
    static cilist io___14 = { 0, 31, 0, fmt_4, 0 };
    static cilist io___16 = { 0, 31, 0, fmt_2, 0 };
    static cilist io___21 = { 0, 31, 0, fmt_5, 0 };
    static cilist io___30 = { 0, 31, 0, fmt_6, 0 };
    static cilist io___32 = { 0, 31, 0, fmt_111, 0 };
    static cilist io___33 = { 0, 31, 0, fmt_13, 0 };
    static cilist io___35 = { 0, 31, 0, fmt_11, 0 };
    static cilist io___36 = { 0, 31, 0, fmt_11, 0 };
    static cilist io___37 = { 0, 31, 0, fmt_7, 0 };
    static cilist io___38 = { 0, 31, 0, fmt_17, 0 };
    static cilist io___39 = { 0, 31, 0, fmt_7, 0 };
    static cilist io___41 = { 0, 31, 0, fmt_8, 0 };
    static cilist io___43 = { 0, 31, 0, fmt_8, 0 };
    static cilist io___44 = { 0, 31, 0, fmt_23, 0 };
    static cilist io___45 = { 0, 31, 0, fmt_24, 0 };
    static cilist io___46 = { 0, 31, 0, "(7HEXECUTE)", 0 };
    static cilist io___47 = { 0, 31, 0, "(4HQUIT)", 0 };


/* ****************************************************************** */
/*            this routine executes VOACAP */
/* ****************************************************************** */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */

/* Header file of ICEPAC.FOR */
/* to declare fields for data entry screens */

/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* ****************************************************************** */
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
    if (*igraph == 0) {
	o__1.oerr = 0;
	o__1.ounit = 31;
	o__1.ofnmlen = nch_run__ + 12;
/* Writing concatenation */
	i__1[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
	i__1[1] = 1, a__1[1] = "/";
	i__1[2] = 11, a__1[2] = "voacapx.dat";
	s_cat(ch__1, a__1, i__1, &c__3, (ftnlen)140);
	o__1.ofnm = ch__1;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
    } else {
	o__1.oerr = 0;
	o__1.ounit = 31;
	o__1.ofnmlen = nch_run__ + 12;
/* Writing concatenation */
	i__1[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
	i__1[1] = 1, a__1[1] = "/";
	i__1[2] = 11, a__1[2] = "voacapg.dat";
	s_cat(ch__1, a__1, i__1, &c__3, (ftnlen)140);
	o__1.ofnm = ch__1;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
    }
    al__1.aerr = 0;
    al__1.aunit = 31;
    f_rew(&al__1);
/* *************************************************************** */
/*          Copy defaults from VOACAP.DEF */
    o__1.oerr = 1;
    o__1.ounit = 32;
    o__1.ofnmlen = nch_run__ + 16;
/* Writing concatenation */
    i__3[0] = nch_run__ - 3, a__2[0] = crun_directory__1.rundir;
    i__3[1] = 8, a__2[1] = "database";
    i__3[2] = 1, a__2[2] = "/";
    i__3[3] = 10, a__2[3] = "voacap.def";
    s_cat(ch__2, a__2, i__3, &c__4, (ftnlen)147);
    o__1.ofnm = ch__2;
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
    i__2 = s_rsfe(&io___4);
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
    s_wsfe(&io___7);
    do_fio(&c__1, alf, nch);
    e_wsfe();
    goto L90;
L99:
    cl__1.cerr = 0;
    cl__1.cunit = 32;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* *************************************************************** */
L100:
    s_wsfe(&io___8);
    do_fio(&c__1, coefflist + (fields_1.icoeffs - 1 << 2), (ftnlen)4);
    e_wsfe();
/* *************************************************************** */
    if (*igraph == 0) {
/*  circuit */
	if (fields_1.method == 11 || fields_1.method == 28) {
	    s_wsfe(&io___9);
	    do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c__24, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	    e_wsfe();
/*  MUF-LUF plots */
	} else {
	    iflag = -1;
/*  LMT */
	    if (fields_1.itimecode == 1) {
		iflag = 1;
	    }
/*  UT */
	    s_wsfe(&io___11);
	    do_fio(&c__1, (char *)&fields_1.ihr1, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&fields_1.ihr2, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&fields_1.ihrinc, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&iflag, (ftnlen)sizeof(integer));
	    e_wsfe();
	}
    } else {
/*  graph, force 24 hours UT */
	s_wsfe(&io___12);
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__24, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	e_wsfe();
    }
    for (n = 1; n <= 10; ++n) {
	if (fields_1.montha[n - 1] == 0.f) {
	    goto L125;
	}
/* L120: */
    }
    n = 11;
L125:
    --n;
/* cc      write(31,4) year,(int(montha(i)),i=1,n) */
/* cc4     format('MONTH     ',11i5) */
    s_wsfe(&io___14);
    do_fio(&c__1, (char *)&fields_1.year, (ftnlen)sizeof(integer));
    i__2 = n;
    for (i__ = 1; i__ <= i__2; ++i__) {
	do_fio(&c__1, (char *)&fields_1.montha[i__ - 1], (ftnlen)sizeof(
		doublereal));
    }
    e_wsfe();
    s_wsfe(&io___16);
    i__2 = n;
    for (i__ = 1; i__ <= i__2; ++i__) {
	r__1 = (real) fields_1.ssna[i__ - 1];
	do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    }
    e_wsfe();
    gettr_(&tlat, &tlon, &rlat, &rlon);
    benchfix_(fields_1.rname, &rlat, &rlon, (ftnlen)20);
/*  fix coordinates for benchmark */
    s_wsfe(&io___21);
    do_fio(&c__1, fields_1.tname, (ftnlen)20);
    do_fio(&c__1, fields_1.rname, (ftnlen)20);
    e_wsfe();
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
    rlatd = rlat;
    *(unsigned char *)rns = 'N';
    if (rlatd < 0.f) {
	*(unsigned char *)rns = 'S';
    }
    rlond = rlon;
    if (rlond > 180.f) {
	rlond += -360.f;
    }
    *(unsigned char *)rew = 'E';
    if (rlond < 0.f) {
	*(unsigned char *)rew = 'W';
    }
    s_wsfe(&io___30);
    r__1 = abs(tlatd);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    do_fio(&c__1, tns, (ftnlen)1);
    r__2 = abs(tlond);
    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
    do_fio(&c__1, tew, (ftnlen)1);
    r__3 = abs(rlatd);
    do_fio(&c__1, (char *)&r__3, (ftnlen)sizeof(real));
    do_fio(&c__1, rns, (ftnlen)1);
    r__4 = abs(rlond);
    do_fio(&c__1, (char *)&r__4, (ftnlen)sizeof(real));
    do_fio(&c__1, rew, (ftnlen)1);
    do_fio(&c__1, path + (fields_1.ipath - 1), (ftnlen)1);
    i__2 = fields_1.ipath - 1;
    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
    e_wsfe();
    xnoise = (real) fields_1.noise;
    if (fields_1.noise == 1) {
	xnoise = -1.f;
    }
/*  -140.4 */
    if (fields_1.noise == 2) {
	xnoise = -2.f;
    }
/*  -144.7 */
    if (fields_1.noise == 3) {
	xnoise = -3.f;
    }
/*  -150.0 */
    if (fields_1.noise == 4) {
	xnoise = -4.f;
    }
/*  -164.1 */
    s_wsfe(&io___32);
    do_fio(&c__1, (char *)&c_b84, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&xnoise, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&fields_1.amind, (ftnlen)sizeof(real));
    r__1 = (real) fields_1.xlufp;
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    r__2 = (real) fields_1.rsn;
    do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&fields_1.pmp, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&fields_1.dmpx, (ftnlen)sizeof(real));
    e_wsfe();
    s_wsfe(&io___33);
    do_fio(&c__4, (char *)&fields_1.fprob[0], (ftnlen)sizeof(real));
    e_wsfe();
    i__2 = fieldsa_1.numants;
    for (i__ = 1; i__ <= i__2; ++i__) {
	antfile_(fieldsa_1.xmtr_dir__ + (i__ - 1 << 3), fieldsa_1.xmtr_file__ 
		+ (i__ - 1) * 12, antfile_name__, (ftnlen)8, (ftnlen)12, (
		ftnlen)21);
/* L10: */
	s_wsfe(&io___35);
	do_fio(&c__1, (char *)&c__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&fieldsa_1.minfreq[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&fieldsa_1.maxfreq[i__ - 1], (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&fieldsa_1.design_freq__[i__ - 1], (ftnlen)
		sizeof(real));
	do_fio(&c__1, antfile_name__, (ftnlen)21);
	do_fio(&c__1, (char *)&fieldsa_1.beam_main__[i__ - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&fieldsa_1.txpower[i__ - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
    }
    antfile_(fields_1.rec_dir__, fields_1.rec_file__, antfile_name__, (ftnlen)
	    8, (ftnlen)12, (ftnlen)21);
    s_wsfe(&io___36);
    do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
    i__2 = fieldsa_1.numants + 1;
    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&c__2, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&c__30, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&c_b114, (ftnlen)sizeof(real));
    do_fio(&c__1, antfile_name__, (ftnlen)21);
    do_fio(&c__1, (char *)&fields_1.rec_bear__, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&fields_1.rec_gain__, (ftnlen)sizeof(real));
    e_wsfe();
    if (*igraph == 0) {
	s_wsfe(&io___37);
	for (i__ = 1; i__ <= 11; ++i__) {
	    r__1 = (real) fields_1.freq[i__ - 1] / 1e3f;
	    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	}
	e_wsfe();
    } else {
	s_wsfe(&io___38);
	for (i__ = 1; i__ <= 11; ++i__) {
	    do_fio(&c__1, (char *)&fields_1.freq[i__ - 1], (ftnlen)sizeof(
		    integer));
	}
	e_wsfe();
/* cc         write(31,8) 26,0                 !  method 26 is LUF-MUF table */
/* cc         write(31,'(7HEXECUTE)') */
	s_wsfe(&io___39);
	do_fio(&c__1, (char *)&c_b127, (ftnlen)sizeof(real));
	e_wsfe();
/*  do all frequencies for graph */
    }
    npage0 = 0;
    if (*igraph == 0) {
	s_wsfe(&io___41);
	do_fio(&c__1, (char *)&fields_1.method, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&npage0, (ftnlen)sizeof(integer));
	e_wsfe();
    } else {
	met = fields_1.method;
	if (met < 16 || met > 23) {
	    met = 16;
	}
	if (fields_1.method == 30) {
	    met = 30;
	}
/*  method 30 is allowed for graphs */
	s_wsfe(&io___43);
	do_fio(&c__1, (char *)&met, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&npage0, (ftnlen)sizeof(integer));
	e_wsfe();
    }
    if (fields_1.method == 23) {
	if (cbotlines_1.nbotlines == 0) {
	    cbotlines_1.nbotlines = 7;
	    cbotlines_1.linesbot[0] = 1;
/*  MODE */
	    cbotlines_1.linesbot[1] = 2;
/*  ANGLE */
	    cbotlines_1.linesbot[2] = 19;
/*  Tgain */
	    cbotlines_1.linesbot[3] = 7;
/*  DBU */
	    cbotlines_1.linesbot[4] = 10;
/*  SNR */
	    cbotlines_1.linesbot[5] = 21;
/*  SNR90 */
	    cbotlines_1.linesbot[6] = 12;
/*  REL */
	}
	s_wsfe(&io___44);
	i__2 = cbotlines_1.nbotlines;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&cbotlines_1.linesbot[i__ - 1], (ftnlen)
		    sizeof(integer));
	}
	e_wsfe();
	if (ctoplines_1.ntoplines == 0) {
	    ctoplines_1.ntoplines = 7;
	    for (i__ = 1; i__ <= 7; ++i__) {
/* L123: */
		ctoplines_1.linestop[i__ - 1] = i__;
	    }
/*  turn on all */
	}
	s_wsfe(&io___45);
	i__2 = ctoplines_1.ntoplines;
	for (i__ = 1; i__ <= i__2; ++i__) {
	    do_fio(&c__1, (char *)&ctoplines_1.linestop[i__ - 1], (ftnlen)
		    sizeof(integer));
	}
	e_wsfe();
    }
    s_wsfe(&io___46);
    e_wsfe();
    s_wsfe(&io___47);
    e_wsfe();
    cl__1.cerr = 0;
    cl__1.cunit = 31;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* cc      if(igraph.eq.0) then */
/* cc         if(method.eq.11 .or.method.eq.28) stop 25   !  graphics plots */
/* cc         stop 5 */
/* cc      else */
/* cc         stop 15 */
/* cc      end if */
    return 0;
} /* voacap_ */

