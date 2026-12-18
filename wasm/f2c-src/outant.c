/* ./voacapw/outant.f -- translated by f2c (version 20200916).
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
    char versn[8];
} cversn_;

#define cversn_1 cversn_

struct {
    char model[8];
} cmodel_;

#define cmodel_1 cmodel_

struct {
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[54600]	/* was [30][91][20] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

/* Table of constant values */

static integer c__1 = 1;

/* ------------------------ */
/* # outant.f */
/* Subroutine */ int outant_(void)
{
    /* Initialized data */

    static char itl[46] = "          ELEVATION ANGLE IN DEGREES          ";
    static char xmtrecv[11*2] = "TRANSMITTER" "RECEIVER   ";

    /* Format strings */
    static char fmt_500[] = "(\002\f\002,32x,\002METHOD\002,i3,1x,a8,1x,a8,2"
	    "x,\002PAGE\002,i4,/)";
    static char fmt_502[] = "(1x,a10,\002 ANTENNA PACKAGE\002,26x,\002ANTENN"
	    "A PATTERN\002,10x,a,/\002 [\002,a21,\002] \002,a70,/\002 Frequen"
	    "cy Range  \002,\002Design Freq  Bearing   Off Azim  Conduct.  Di"
	    "elect.\002)";
    static char fmt_504[] = "(1x,f5.1,\002 to \002,f5.1,2x,f10.3,2f10.1,2f10"
	    ".3)";
    static char fmt_506[] = "(4x,21(4x,i2))";
    static char fmt_508[] = "(1x,a1,1x,i2,21f6.1)";
    static char fmt_510[] = "(/,/,48x,\002FREQUENCY IN MEGAHERTZ\002)";
    static char fmt_512[] = "(/,/,48x,\002ANTENNA EFFICIENCY\002,/,\002 \002"
	    ",4x,21f6.1)";

    /* System generated locals */
    integer i__1, i__2, i__3;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, k, l, m, n, if__, nf, if1, if2, iff[21], ian, itr, 
	    itr1, itr2;

    /* Fortran I/O blocks */
    static cilist io___7 = { 0, 0, 0, fmt_500, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_502, 0 };
    static cilist io___9 = { 0, 0, 0, fmt_504, 0 };
    static cilist io___15 = { 0, 0, 0, fmt_506, 0 };
    static cilist io___20 = { 0, 0, 0, fmt_508, 0 };
    static cilist io___22 = { 0, 0, 0, fmt_506, 0 };
    static cilist io___23 = { 0, 0, 0, fmt_510, 0 };
    static cilist io___24 = { 0, 0, 0, fmt_512, 0 };
    static cilist io___25 = { 0, 0, 0, fmt_506, 0 };
    static cilist io___26 = { 0, 0, 0, fmt_510, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS THE ANTENNA PATTERNS GENERATED IN GETANT */
/*     IF METHOD IS 13,14 OR 15 AND CREATES AN ANTENNA FILE IF USER */
/*     REQUEST WAS MADE VIA AN "ANTOUT" CONTROL CARD. */

/* ---- converted from module cversn ---- */
/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
/*          METHOD=13 = Transmitter output only (ITR=1) */
/*          METHOD=14 = Receiver    output only (ITR=2) */
/*          METHOD=15 = Both Transmitter (ITR=1) & Receiver (ITR=2) output */
    itr1 = 1;
    itr2 = 2;
    if (ion_1.method == 13) {
	itr2 = 1;
    }
    if (ion_1.method == 14) {
	itr1 = 2;
    }
    i__1 = itr2;
    for (itr = itr1; itr <= i__1; ++itr) {
/* .... PRINT THE PATTERN */
	i__2 = cantenna_1.numants;
	for (ian = 1; ian <= i__2; ++ian) {
	    if (cantenna_1.iats[ian - 1] != itr) {
		goto L150;
	    }
	    ++outprt_1.lpages;
	    io___7.ciunit = files_1.luo;
	    s_wsfe(&io___7);
	    do_fio(&c__1, (char *)&ion_1.method, (ftnlen)sizeof(integer));
	    do_fio(&c__1, cmodel_1.model, (ftnlen)8);
	    do_fio(&c__1, cversn_1.versn, (ftnlen)8);
	    do_fio(&c__1, (char *)&outprt_1.lpages, (ftnlen)sizeof(integer));
	    e_wsfe();
	    io___8.ciunit = files_1.luo;
	    s_wsfe(&io___8);
	    do_fio(&c__1, cantenna_1.anttype + (ian - 1) * 10, (ftnlen)10);
	    do_fio(&c__1, xmtrecv + (itr - 1) * 11, (ftnlen)11);
	    do_fio(&c__1, cantenna_1.antfile + (ian - 1) * 24, (ftnlen)24);
	    do_fio(&c__1, cantenna_1.antname + (ian - 1) * 70, (ftnlen)70);
	    e_wsfe();
	    io___9.ciunit = files_1.luo;
	    s_wsfe(&io___9);
	    do_fio(&c__1, (char *)&cantenna_1.xfqs[ian - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&cantenna_1.xfqe[ian - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&cantenna_1.designfreq[ian - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&cantenna_1.beammain[ian - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&cantenna_1.offazim[ian - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&cantenna_1.cond[ian - 1], (ftnlen)sizeof(
		    real));
	    do_fio(&c__1, (char *)&cantenna_1.diel[ian - 1], (ftnlen)sizeof(
		    real));
	    e_wsfe();
	    if1 = cantenna_1.xfqs[ian - 1];
	    if2 = cantenna_1.xfqe[ian - 1];
	    if (if2 - if1 <= 20) {
		nf = if2 - if1 + 1;
		i__3 = nf;
		for (if__ = 1; if__ <= i__3; ++if__) {
/* L10: */
		    iff[if__ - 1] = if1 + if__ - 1;
		}
	    } else {
		nf = 21;
		for (if__ = 1; if__ <= 13; ++if__) {
/* L20: */
		    iff[if__ - 1] = if__ + 1;
		}
		for (if__ = 14; if__ <= 21; ++if__) {
/* L25: */
		    iff[if__ - 1] = (if__ - 14 << 1) + 16;
		}
	    }
	    io___15.ciunit = files_1.luo;
	    s_wsfe(&io___15);
	    i__3 = nf;
	    for (if__ = 1; if__ <= i__3; ++if__) {
		do_fio(&c__1, (char *)&iff[if__ - 1], (ftnlen)sizeof(integer))
			;
	    }
	    e_wsfe();
	    for (k = 1; k <= 91; k += 2) {
		l = 92 - k;
		m = l - 1;
		n = (k + 1) / 2;
		io___20.ciunit = files_1.luo;
		s_wsfe(&io___20);
		do_fio(&c__1, itl + (n - 1), (ftnlen)1);
		do_fio(&c__1, (char *)&m, (ftnlen)sizeof(integer));
		i__3 = nf;
		for (i__ = 1; i__ <= i__3; ++i__) {
		    do_fio(&c__1, (char *)&cantenna_1.array[iff[i__ - 1] + (l 
			    + ian * 91) * 30 - 2761], (ftnlen)sizeof(real));
		}
		e_wsfe();
/* L140: */
	    }
	    io___22.ciunit = files_1.luo;
	    s_wsfe(&io___22);
	    i__3 = nf;
	    for (if__ = 1; if__ <= i__3; ++if__) {
		do_fio(&c__1, (char *)&iff[if__ - 1], (ftnlen)sizeof(integer))
			;
	    }
	    e_wsfe();
	    io___23.ciunit = files_1.luo;
	    s_wsfe(&io___23);
	    e_wsfe();
	    io___24.ciunit = files_1.luo;
	    s_wsfe(&io___24);
	    i__3 = nf;
	    for (i__ = 1; i__ <= i__3; ++i__) {
		do_fio(&c__1, (char *)&cantenna_1.aeff[iff[i__ - 1] + ian * 
			30 - 31], (ftnlen)sizeof(real));
	    }
	    e_wsfe();
	    io___25.ciunit = files_1.luo;
	    s_wsfe(&io___25);
	    i__3 = nf;
	    for (if__ = 1; if__ <= i__3; ++if__) {
		do_fio(&c__1, (char *)&iff[if__ - 1], (ftnlen)sizeof(integer))
			;
	    }
	    e_wsfe();
	    io___26.ciunit = files_1.luo;
	    s_wsfe(&io___26);
	    e_wsfe();
L150:
	    ;
	}
/* L200: */
    }
    return 0;
} /* outant_ */

