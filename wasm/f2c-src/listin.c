/* ./voacapw/listin.f -- translated by f2c (version 20200916).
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
    char listing[1], formfeed[1];
} clisting_;

#define clisting_1 clisting_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    char names[1000], inputx[85];
} namex_;

#define namex_1 namex_

/* Table of constant values */

static integer c__1 = 1;
static integer c__85 = 85;
static integer c__2 = 2;

/* # listin.f */
/* Subroutine */ int listin_(void)
{
    /* Initialized data */

    static integer ncard = 0;
    static char ioff[10] = "OFF       ";

    /* Format strings */
    static char fmt_1500[] = "(a1,\002 IONOSPHERIC COMMUNICATIONS ANALYSIS A"
	    "ND PREDICTI\002,\002ON PROGRAM\002,/,20x,\002 VOACAP   VERSION"
	    " \002,a8,//)";
    static char fmt_1502[] = "(\002 \002,7(9x,i1),/,\002 \002,7(\00212345678"
	    "90\002),\00212345\002,/)";
    static char fmt_1506[] = "(\002 THERE IS NO ROOM IN THE CARD NAME LIST F"
	    "OR THE \002,\002PROCEDURE NAME\002,/,\002THE USER MAY DEFINE NO "
	    "MORE THAN  9 \002,\002PROCEDURES\002,//)";
    static char fmt_1508[] = "(\002 ATTEMPT TO DEFINE A PROCEDURE CALLED -"
	    " \002,a10,/,\002 WHICH IS (1) A RESERVED INPUT CARD NAME (IGNORE"
	    " DEFINITION)\002,/,7x,\002OR (2) ALREADY STORED IN THE PROCEDURE"
	    " FILE (FIRST\002,\002 DEFINITION TAKES PRECEDENCE)\002,///)";
    static char fmt_1518[] = "(\002 \002,a80,\002AUXIN\002)";
    static char fmt_1522[] = "(15x,a3)";
    static char fmt_1512[] = "(\002 \002,a80,\002****NAME IDENTIFIER ERROR**"
	    "**\002)";
    static char fmt_1516[] = "(///,\002 \002,i5,\002 NAME IDENTIFIER ERROR"
	    "S\002,//,\002 CAUSED BY \002,\002(1) A SPELLING ERROR IN THE IDE"
	    "NTIFIER NAME\002,/,8x,\002OR (2) A REFERENCE TO AN UNDEFINED PRO"
	    "CEDURE\002)";

    /* System generated locals */
    address a__1[2];
    integer i__1, i__2[2];
    char ch__1[95];
    alist al__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_rew(alist *), s_rsfe(cilist *), e_rsfe(void);

    /* Local variables */
    static integer i__, lu, nch;
    static char list[1];
    static integer iflag, jcard, index;
    static char itemp[10];
#define input ((char *)&namex_1 + 1000)
    extern integer lcount_(char *, integer *, ftnlen), monitr_(integer *, 
	    integer *);

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 0, 0, fmt_1500, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_1502, 0 };
    static cilist io___12 = { 0, 0, 0, fmt_1506, 0 };
    static cilist io___13 = { 0, 0, 0, fmt_1508, 0 };
    static cilist io___16 = { 0, 0, 0, "(a)", 0 };
    static cilist io___17 = { 0, 0, 0, "(a)", 0 };
    static cilist io___18 = { 0, 0, 0, "(1x,a)", 0 };
    static cilist io___19 = { 0, 0, 0, "(a)", 0 };
    static cilist io___20 = { 0, 0, 0, "(1x,a)", 0 };
    static cilist io___21 = { 0, 0, 0, fmt_1518, 0 };
    static cilist io___22 = { 0, 0, 0, fmt_1522, 0 };
    static cilist io___23 = { 0, 0, 0, "(a)", 0 };
    static cilist io___24 = { 0, 0, 0, fmt_1518, 0 };
    static cilist io___25 = { 0, 0, 0, fmt_1512, 0 };
    static cilist io___26 = { 0, 0, 0, fmt_1518, 0 };
    static cilist io___27 = { 0, 0, 0, "(1x,a)", 0 };
    static cilist io___28 = { 0, 0, 0, fmt_1516, 0 };


/* ---- converted from module cversn ---- */
/* -------------------------------- */
/* .....THIS ROUTINE CREATES THE PROCEDURE FILE AND THEN */
/* .....CHECKS THE NAME IDENTIFIERS ON THE INPUT FILE */
/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
    *(unsigned char *)list = *(unsigned char *)clisting_1.listing;
    if (*(unsigned char *)list == ' ') {
	*(unsigned char *)list = 'Y';
    }
/*  blank    , do listing */
    if (*(unsigned char *)list == 'B') {
	*(unsigned char *)list = 'Y';
    }
/*  for Batch, do listing */
    if (*(unsigned char *)list == 'Y') {
	io___5.ciunit = files_1.luo;
	s_wsfe(&io___5);
	do_fio(&c__1, clisting_1.formfeed, (ftnlen)1);
	do_fio(&c__1, cversn_1.versn, (ftnlen)8);
	e_wsfe();
    }
    if (*(unsigned char *)list == 'Y') {
	io___6.ciunit = files_1.luo;
	s_wsfe(&io___6);
	for (i__ = 1; i__ <= 7; ++i__) {
	    do_fio(&c__1, (char *)&i__, (ftnlen)sizeof(integer));
	}
	e_wsfe();
    }
    metset_1.itrun = 1;
/* .....CREATE THE PROCEDURE FILE FROM THE STANDARD AND AUXILLARY INPUT */
    lu = files_1.lui;
L100:
    contrl_1.icard = monitr_(&lu, &contrl_1.maxnam);
/* .....QUIT CARD ENCOUNTERED ON INPUT - BRANCH TO EXAMINE NAME IDENTIFIER */
    if (contrl_1.icard == 26) {
	goto L300;
    }
/* .....AUXIN CARD ENCOUNTERED ON INPUT FILE - INTERCHANGE LOGICAL UNITS */
    if (contrl_1.icard != 17) {
	goto L140;
    }
    if (lu - files_1.lui != 0) {
	goto L120;
    } else {
	goto L130;
    }
L120:
    lu = files_1.lui;
    goto L100;
L130:
    lu = files_1.lu15;
    goto L100;
/* .....PROCEDURE CARD ENCOUNTERED ON INPUT FILE */
L140:
    if (contrl_1.icard - 23 != 0) {
	goto L100;
    } else {
	goto L150;
    }
L150:
    s_copy(itemp, input + 10, (ftnlen)10, (ftnlen)10);
    iflag = 0;
    ++contrl_1.nuproc;
    index = contrl_1.numnam + contrl_1.nuproc;
/* .....THERE IS NO ROOM IN THE NAME LIST FOR THE PROCEDURE NAME */
/* .....ONLY 9 USER DEFINED INPUT PROCEDURES ARE ALLOWED */
    if (index - contrl_1.maxnam <= 0) {
	goto L170;
    } else {
	goto L160;
    }
L160:
    io___12.ciunit = files_1.luo;
    s_wsfe(&io___12);
    e_wsfe();
    metset_1.itrun = 0;
    goto L300;
/* .....IGNORE THE PROCEDURE DEFINITION IF THE PROCEDURE NAME IS THE SAME */
/* .....AS A RESERVED INPUT CARD NAME. USE THE FIRST DEFINITION OF THE */
/* .....PROCEDURE IF A PROCEDURE WITH THE SAME NAME IS ALREADY DEFINED. */
L170:
    i__1 = index;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (s_cmp(namex_1.names + (i__ - 1) * 10, itemp, (ftnlen)10, (ftnlen)
		10) != 0) {
	    goto L190;
	}
	iflag = 1;
	io___13.ciunit = files_1.luo;
	s_wsfe(&io___13);
	do_fio(&c__1, itemp, (ftnlen)10);
	e_wsfe();
L190:
	;
    }
    if (iflag <= 0) {
	goto L250;
    } else {
	goto L200;
    }
/* .....IGNORE THE PROCEDURE DEFINITION */
L200:
    --contrl_1.nuproc;
L210:
    jcard = monitr_(&lu, &contrl_1.maxnam);
    if (jcard - 24 != 0) {
	goto L210;
    } else {
	goto L100;
    }
/* .....STORE THE PROCEDURE NAME IN THE NAME LIST AND WRITE THE PROCEDURE */
L250:
    s_copy(namex_1.names + (index - 1) * 10, itemp, (ftnlen)10, (ftnlen)10);
    nch = lcount_(namex_1.inputx, &c__85, (ftnlen)85);
    if (nch < 11) {
	nch = 11;
    }
    io___16.ciunit = files_1.lu35;
    s_wsfe(&io___16);
/* Writing concatenation */
    i__2[0] = 10, a__1[0] = itemp;
    i__2[1] = nch - 10, a__1[1] = namex_1.inputx + 10;
    s_cat(ch__1, a__1, i__2, &c__2, (ftnlen)95);
    do_fio(&c__1, ch__1, nch);
    e_wsfe();
L260:
    jcard = monitr_(&lu, &contrl_1.maxnam);
    nch = lcount_(namex_1.inputx, &c__85, (ftnlen)85);
    io___17.ciunit = files_1.lu35;
    s_wsfe(&io___17);
    do_fio(&c__1, namex_1.inputx, nch);
    e_wsfe();
    if (jcard - 24 != 0) {
	goto L260;
    } else {
	goto L100;
    }
/* .....CHECK THE NAME IDENTIFIER OF THE INPUT CARD IMAGES */
L300:
    lu = files_1.lui;
    al__1.aerr = 0;
    al__1.aunit = files_1.lu5;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = files_1.lu15;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = files_1.lu35;
    f_rew(&al__1);
L305:
    contrl_1.icard = monitr_(&lu, &contrl_1.maxnam);
/* .....CHECK FOR "EDP" CONTROL CARD AND SKIP ELECTRON DENSITY PROFILES */
    if (contrl_1.icard != 16) {
	goto L311;
    }
    if (lu == files_1.lu15) {
	goto L309;
    }
    nch = lcount_(input, &c__85, (ftnlen)85);
    io___18.ciunit = files_1.luo;
    s_wsfe(&io___18);
    do_fio(&c__1, input, nch);
    e_wsfe();
/* cc      READ(INPUT,1522) ITEMP */
    s_copy(itemp, input + 15, (ftnlen)10, (ftnlen)70);
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)10) == 0) {
	goto L305;
    }
    for (i__ = 1; i__ <= 8; ++i__) {
	io___19.ciunit = lu;
	s_rsfe(&io___19);
	do_fio(&c__1, input, (ftnlen)85);
	e_rsfe();
	nch = lcount_(input, &c__85, (ftnlen)85);
	io___20.ciunit = files_1.luo;
	s_wsfe(&io___20);
	do_fio(&c__1, input, nch);
	e_wsfe();
/* L308: */
    }
    goto L305;
L309:
    io___21.ciunit = files_1.luo;
    s_wsfe(&io___21);
    do_fio(&c__1, input, (ftnlen)80);
    e_wsfe();
    io___22.ciunit = files_1.luo;
    s_rsfe(&io___22);
    do_fio(&c__1, itemp, (ftnlen)10);
    e_rsfe();
    if (s_cmp(itemp, ioff, (ftnlen)10, (ftnlen)10) == 0) {
	goto L305;
    }
    for (i__ = 1; i__ <= 8; ++i__) {
	io___23.ciunit = lu;
	s_rsfe(&io___23);
	do_fio(&c__1, input, (ftnlen)85);
	e_rsfe();
	io___24.ciunit = files_1.luo;
	s_wsfe(&io___24);
	do_fio(&c__1, input, (ftnlen)80);
	e_wsfe();
/* L310: */
    }
    goto L305;
L311:
    if (contrl_1.icard <= contrl_1.maxnam) {
	goto L315;
    }
/* .....E R R O R - NAME IDENTIFIER ISN'T IN THE NAME LIST */
    io___25.ciunit = files_1.luo;
    s_wsfe(&io___25);
    do_fio(&c__1, input, (ftnlen)85);
    e_wsfe();
    ++ncard;
    goto L305;
L315:
    if (lu == files_1.lu15) {
	io___26.ciunit = files_1.luo;
	s_wsfe(&io___26);
	do_fio(&c__1, input, (ftnlen)80);
	e_wsfe();
    } else {
	nch = lcount_(input, &c__85, (ftnlen)85);
/*          do not put this comment in the output file here */
	if (s_cmp(input, "COMMENT   GROUP", (ftnlen)15, (ftnlen)15) != 0) {
	    if (*(unsigned char *)list == 'Y') {
		io___27.ciunit = files_1.luo;
		s_wsfe(&io___27);
		do_fio(&c__1, input, nch);
		e_wsfe();
	    }
	}
    }
/* .....QUIT CARD ENCOUNTERED ON INPUT FILE - BRANCH TO SUMMARY */
    if (contrl_1.icard == 26) {
	goto L400;
    }
/* .....AUXIN CARD ENCOUNTERED ON INPUT FILE - INTERCHANGE LOGICAL UNITS */
    if (contrl_1.icard != 17) {
	goto L305;
    }
    if (lu == files_1.lui) {
	goto L370;
    }
    lu = files_1.lui;
    goto L305;
L370:
    lu = files_1.lu15;
    goto L305;
/* .....SUMMARY OF NAME IDENTIFIER ERRORS */
L400:
    al__1.aerr = 0;
    al__1.aunit = files_1.lui;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = files_1.lu15;
    f_rew(&al__1);
    if (ncard > 0) {
	io___28.ciunit = files_1.luo;
	s_wsfe(&io___28);
	do_fio(&c__1, (char *)&ncard, (ftnlen)sizeof(integer));
	e_wsfe();
	metset_1.itrun = 0;
    }
    return 0;
/* .....FORMAT SPECIFICATIONS */
} /* listin_ */

#undef input


