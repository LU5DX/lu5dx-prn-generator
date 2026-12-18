/* ./voacapw/batch_s.f -- translated by f2c (version 20200916).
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
    integer ncards;
    char cards[4000];
} card_deck__;

#define card_deck__1 card_deck__

struct {
    integer nantennas;
    char antennas[1760];
} cantenna_deck__;

#define cantenna_deck__1 cantenna_deck__

/* Table of constant values */

static integer c__1 = 1;
static integer c__4 = 4;

/* Subroutine */ int batch_s__(integer *lu, char *model, char *filein, 
	integer *icircuit, ftnlen model_len, ftnlen filein_len)
{
    /* Format strings */
    static char fmt_221[] = "(\002EXECUTE\002,/,\002QUIT\002)";
    static char fmt_997[] = "(\002 Batch processing for \002,a,\002 is compl"
	    "ete.\002,/\002 You may close this output window now.\002)";

    /* System generated locals */
    address a__1[4];
    integer i__1, i__2[4];
    char ch__1[140];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    integer s_rsfe(cilist *), do_fio(integer *, char *, ftnlen), e_rsfe(void),
	     s_cmp(char *, char *, ftnlen, ftnlen);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), f_clos(cllist *);

    /* Local variables */
    static integer i__;
    static char alf[80];
    static integer nch, new__;
    extern integer lenchar_(char *, ftnlen);

    /* Fortran I/O blocks */
    static cilist io___2 = { 0, 0, 1, "(a)", 0 };
    static cilist io___4 = { 0, 6, 0, "(' Batch input deck contains too many"
	    " cards')", 0 };
    static cilist io___5 = { 0, 0, 1, "(a)", 0 };
    static cilist io___8 = { 0, 31, 0, "(a)", 0 };
    static cilist io___9 = { 0, 31, 0, "(a)", 0 };
    static cilist io___10 = { 0, 31, 0, fmt_221, 0 };
    static cilist io___11 = { 0, 6, 0, "(' Processing #',i5)", 0 };
    static cilist io___12 = { 0, 6, 0, "(i5,' Batch circuits processed')", 0 }
	    ;
    static cilist io___13 = { 0, 6, 0, fmt_997, 0 };


/* Point-to-Point BATCH */
/* ************************************************************************** */
/*          New special BATCH method that takes a standard IONCAP input */
/*          deck and runs each circuit separately. */
/* ************************************************************************** */
/*          lu = file unit open of IONCAP full input deck */
/*          model = VOACAP or ICEPAC */
/*          filein = file to create the input data on */
/*          icircuit = circuit number to be processed */
/*          * = alternate return when done or if error occurs */
/* ************************************************************************** */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
    new__ = 0;
    ++(*icircuit);
    if (*icircuit != 1) {
	goto L100;
    }
/*          read up to the 1st execute card */
/*  process up to the next execute card */
    card_deck__1.ncards = 0;
    cantenna_deck__1.nantennas = 0;
L10:
    io___2.ciunit = *lu;
    i__1 = s_rsfe(&io___2);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, alf, (ftnlen)80);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L998;
    }
    if (*(unsigned char *)alf == ' ') {
	goto L10;
    }
/*  skip blank cards */
    if (s_cmp(alf, "ANTENNA   ", (ftnlen)10, (ftnlen)10) != 0) {
	goto L20;
    }
    ++cantenna_deck__1.nantennas;
    s_copy(cantenna_deck__1.antennas + (cantenna_deck__1.nantennas - 1) * 80, 
	    alf, (ftnlen)80, (ftnlen)80);
    goto L10;
L20:
    if (s_cmp(alf, "EXECUTE", (ftnlen)10, (ftnlen)7) == 0) {
	goto L200;
    }
/*  process the deck */
    ++card_deck__1.ncards;
    s_copy(card_deck__1.cards + (card_deck__1.ncards - 1) * 80, alf, (ftnlen)
	    80, (ftnlen)80);
    if (card_deck__1.ncards < 49) {
	goto L10;
    }
    s_wsfe(&io___4);
    e_wsfe();
    goto L998;
/*          read new cards and replace */
L100:
    io___5.ciunit = *lu;
    i__1 = s_rsfe(&io___5);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = do_fio(&c__1, alf, (ftnlen)80);
    if (i__1 != 0) {
	goto L998;
    }
    i__1 = e_rsfe();
    if (i__1 != 0) {
	goto L998;
    }
    if (s_cmp(alf, "EXECUTE   ", (ftnlen)10, (ftnlen)10) == 0) {
	goto L200;
    }
/*  EXECUTE */
    if (s_cmp(alf, "QUIT      ", (ftnlen)10, (ftnlen)10) == 0) {
	goto L998;
    }
/*  QUIT */
    if (*(unsigned char *)alf == ' ') {
	goto L100;
    }
/*  skip blank cards */
    if (s_cmp(alf, "ANTENNA   ", (ftnlen)10, (ftnlen)10) == 0) {
/*  ANTENNA card match test */
	if (new__ == 0) {
	    cantenna_deck__1.nantennas = 0;
	    new__ = 1;
	}
	++cantenna_deck__1.nantennas;
	s_copy(cantenna_deck__1.antennas + (cantenna_deck__1.nantennas - 1) * 
		80, alf, (ftnlen)80, (ftnlen)80);
	goto L100;
    }
    i__1 = card_deck__1.ncards;
    for (i__ = 1; i__ <= i__1; ++i__) {
	if (s_cmp(card_deck__1.cards + (i__ - 1) * 80, alf, (ftnlen)10, (
		ftnlen)10) == 0) {
	    goto L150;
	}
/*  Match */
/* L110: */
    }
    goto L100;
/*  match not found */
L150:
    s_copy(card_deck__1.cards + (i__ - 1) * 80, alf, (ftnlen)80, (ftnlen)80);
/*  substitute new card */
    goto L100;
/* ************************************************************** */
/*          save deck and process */
/* 200   nch_run=lenchar(rundir) */
L200:
    o__1.oerr = 0;
    o__1.ounit = 31;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 12;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 6, a__1[2] = model;
    i__2[3] = 5, a__1[3] = "x.dat";
    s_cat(ch__1, a__1, i__2, &c__4, (ftnlen)140);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = 0;
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    f_open(&o__1);
    al__1.aerr = 0;
    al__1.aunit = 31;
    f_rew(&al__1);
    i__1 = card_deck__1.ncards;
    for (i__ = 1; i__ <= i__1; ++i__) {
	nch = lenchar_(card_deck__1.cards + (i__ - 1) * 80, (ftnlen)80);
/* L210: */
	s_wsfe(&io___8);
	do_fio(&c__1, card_deck__1.cards + (i__ - 1) * 80, nch);
	e_wsfe();
    }
    i__1 = cantenna_deck__1.nantennas;
    for (i__ = 1; i__ <= i__1; ++i__) {
	nch = lenchar_(cantenna_deck__1.antennas + (i__ - 1) * 80, (ftnlen)80)
		;
/* L220: */
	s_wsfe(&io___9);
	do_fio(&c__1, cantenna_deck__1.antennas + (i__ - 1) * 80, nch);
	e_wsfe();
    }
    s_wsfe(&io___10);
    e_wsfe();
    cl__1.cerr = 0;
    cl__1.cunit = 31;
    cl__1.csta = 0;
    f_clos(&cl__1);
    s_wsfe(&io___11);
    do_fio(&c__1, (char *)&(*icircuit), (ftnlen)sizeof(integer));
    e_wsfe();
    return 0;
/* ******************************************************** */
L998:
    s_wsfe(&io___12);
    i__1 = *icircuit - 1;
    do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
    e_wsfe();
    s_wsfe(&io___13);
    do_fio(&c__1, model, (ftnlen)6);
    e_wsfe();
    cl__1.cerr = 0;
    cl__1.cunit = *lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
/*          file does not exist or end of file encountered */
    return 1;
} /* batch_s__ */

