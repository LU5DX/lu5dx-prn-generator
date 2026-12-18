/* ./voacapw/read_asc.f -- translated by f2c (version 20200916).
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
    doublereal flat[5], flon[5], fof2[5];
    integer utime[5];
    real ssn_eff__[5], ssn_ave__;
} field_ssn__;

#define field_ssn__1 field_ssn__

struct {
    integer nbotlines, linesbot[14];
} cbotlines_;

#define cbotlines_1 cbotlines_

struct {
    integer ntoplines, linestop[7];
} ctoplines_;

#define ctoplines_1 ctoplines_

struct {
    integer kmeth;
} zmethod_;

#define zmethod_1 zmethod_

/* Table of constant values */

static integer c__50 = 50;
static integer c__4 = 4;
static integer c__1 = 1;
static integer c__10 = 10;
static integer c__11 = 11;
static integer c__14 = 14;
static integer c__7 = 7;
static integer c__5 = 5;

/* Subroutine */ int read_asc__(char *model, ftnlen model_len)
{
    /* Format strings */
    static char fmt_1[] = "(i2,1x,a)";
    static char fmt_2[] = "(11i6)";
    static char fmt_3[] = "(10f7.2)";
    static char fmt_4[] = "(10i7)";
    static char fmt_5[] = "(3a)";
    static char fmt_6[] = "(i5,3f10.2,f10.4)";
    static char fmt_7[] = "(i5,f10.6,2i5,2f10.4,4f10.5)";
    static char fmt_8[] = "(a,1x,a,2f10.5)";
    static char fmt_9[] = "(2i5,f10.5,1x,a,1x,a,1x,a,f10.5,f20.10)";
    static char fmt_11[] = "(20i4)";
    static char fmt_12[] = "(5f15.8)";

    /* System generated locals */
    address a__1[4];
    integer i__1, i__2[4], i__3;
    char ch__1[140];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsfe(cilist *), do_fio(integer 
	    *, char *, ftnlen), e_rsfe(void), f_clos(cllist *);

    /* Local variables */
    static integer i__, i999;
    extern integer lcount_(char *, integer *, ftnlen);
    static integer nch_run__;

    /* Fortran I/O blocks */
    static cilist io___3 = { 1, 29, 0, fmt_1, 0 };
    static cilist io___4 = { 1, 29, 0, fmt_2, 0 };
    static cilist io___5 = { 1, 29, 0, fmt_3, 0 };
    static cilist io___6 = { 1, 29, 0, fmt_4, 0 };
    static cilist io___7 = { 1, 29, 0, fmt_3, 0 };
    static cilist io___8 = { 1, 29, 0, fmt_2, 0 };
    static cilist io___9 = { 1, 29, 0, fmt_5, 0 };
    static cilist io___10 = { 1, 29, 0, fmt_5, 0 };
    static cilist io___11 = { 1, 29, 0, fmt_6, 0 };
    static cilist io___12 = { 1, 29, 0, fmt_2, 0 };
    static cilist io___13 = { 1, 29, 0, fmt_7, 0 };
    static cilist io___14 = { 1, 29, 0, fmt_8, 0 };
    static cilist io___15 = { 1, 29, 0, fmt_2, 0 };
    static cilist io___17 = { 1, 29, 0, fmt_9, 0 };
    static cilist io___18 = { 1, 29, 0, fmt_11, 0 };
    static cilist io___19 = { 1, 29, 0, fmt_11, 0 };
    static cilist io___20 = { 1, 29, 0, fmt_12, 0 };
    static cilist io___21 = { 1, 29, 0, fmt_12, 0 };
    static cilist io___22 = { 1, 29, 0, fmt_11, 0 };
    static cilist io___23 = { 1, 29, 0, fmt_12, 0 };
    static cilist io___24 = { 1, 29, 0, fmt_12, 0 };
    static cilist io___25 = { 1, 29, 0, fmt_12, 0 };
    static cilist io___26 = { 1, 29, 0, fmt_1, 0 };
    static cilist io___27 = { 1, 29, 0, fmt_2, 0 };


/* ---- converted from module voacapl_defs ---- */
/*  read common from modelW.ASC */
/* ---- converted from module crun_directory ---- */

/* Header file of ICEPAC.FOR */
/* to declare fields for data entry screens */


/* Header file of C:\SC3\ICE_SSN.FOR */
/* to declare fields for data entry screens */

/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* ********************************************************************** */
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
    o__1.oerr = 1;
    o__1.ounit = 29;
    o__1.ofnmlen = nch_run__ + 12;
/* Writing concatenation */
    i__2[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 6, a__1[2] = model;
    i__2[3] = 5, a__1[3] = "w.asc";
    s_cat(ch__1, a__1, i__2, &c__4, (ftnlen)140);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L999;
    }
    al__1.aerr = 0;
    al__1.aunit = 29;
    f_rew(&al__1);
    i999 = 0;
    i__1 = s_rsfe(&io___3);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.method, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.methodname, (ftnlen)50);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___4);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.icoeffs, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.year, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___5);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__10, (char *)&fields_1.montha[0], (ftnlen)sizeof(
	    doublereal));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___6);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__10, (char *)&fields_1.ssna[0], (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___7);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__10, (char *)&fields_1.qindexa[0], (ftnlen)sizeof(
	    doublereal));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___8);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.ihr1, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.ihr2, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.ihrinc, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.itimecode, (ftnlen)sizeof(integer))
	    ;
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___9);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.tlatdeg, (ftnlen)10);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.tlondeg, (ftnlen)10);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.tname, (ftnlen)20);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___10);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.rlatdeg, (ftnlen)10);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.rlondeg, (ftnlen)10);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.rname, (ftnlen)20);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___11);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.ipath, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.gcdkm, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.gcdnmi, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.gcdmi, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.tazr, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___12);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__11, (char *)&fields_1.freq[0], (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___13);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.noise, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.amind, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.xlufp, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.rsn, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.pmp, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.dmpx, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__4, (char *)&fields_1.fprob[0], (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___14);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.rec_dir__, (ftnlen)8);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, fields_1.rec_file__, (ftnlen)12);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.rec_bear__, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fields_1.rec_gain__, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___15);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fieldsa_1.numants, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&fieldsa_1.index_ant__, (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = fieldsa_1.numants;
    for (i__ = 1; i__ <= i__1; ++i__) {
	i__3 = s_rsfe(&io___17);
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, (char *)&fieldsa_1.minfreq[i__ - 1], (ftnlen)
		sizeof(integer));
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, (char *)&fieldsa_1.maxfreq[i__ - 1], (ftnlen)
		sizeof(integer));
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, (char *)&fieldsa_1.design_freq__[i__ - 1], (
		ftnlen)sizeof(real));
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, fieldsa_1.xmtr_dir__ + (i__ - 1 << 3), (ftnlen)8)
		;
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, fieldsa_1.xmtr_file__ + (i__ - 1) * 12, (ftnlen)
		12);
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, fieldsa_1.xmtr_model__ + (i__ - 1) * 10, (ftnlen)
		10);
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, (char *)&fieldsa_1.beam_main__[i__ - 1], (ftnlen)
		sizeof(real));
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = do_fio(&c__1, (char *)&fieldsa_1.txpower[i__ - 1], (ftnlen)
		sizeof(real));
	if (i__3 != 0) {
	    goto L900;
	}
	i__3 = e_rsfe();
	if (i__3 != 0) {
	    goto L900;
	}
/* L10: */
    }
    i__1 = s_rsfe(&io___18);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&cbotlines_1.nbotlines, (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__14, (char *)&cbotlines_1.linesbot[0], (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___19);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&ctoplines_1.ntoplines, (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__7, (char *)&ctoplines_1.linestop[0], (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___20);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__5, (char *)&field_ssn__1.flat[0], (ftnlen)sizeof(
	    doublereal));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___21);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__5, (char *)&field_ssn__1.flon[0], (ftnlen)sizeof(
	    doublereal));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___22);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__5, (char *)&field_ssn__1.utime[0], (ftnlen)sizeof(
	    integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___23);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__5, (char *)&field_ssn__1.fof2[0], (ftnlen)sizeof(
	    doublereal));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___24);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__5, (char *)&field_ssn__1.ssn_eff__[0], (ftnlen)sizeof(
	    real));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___25);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&field_ssn__1.ssn_ave__, (ftnlen)sizeof(real)
	    );
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___26);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&zmethod_1.kmeth, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = s_rsfe(&io___27);
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = do_fio(&c__1, (char *)&i999, (ftnlen)sizeof(integer));
    if (i__1 != 0) {
	goto L900;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L900;
    }
    cl__1.cerr = 0;
    cl__1.cunit = 29;
    cl__1.csta = 0;
    f_clos(&cl__1);
    if (i999 != 999) {
	goto L999;
    }
    return 0;
L900:
    cl__1.cerr = 0;
    cl__1.cunit = 29;
    cl__1.csta = 0;
    f_clos(&cl__1);
L999:
    return 1;
/*  error return */
} /* read_asc__ */

