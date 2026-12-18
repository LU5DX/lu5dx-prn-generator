/* ./voacapw/harris.f -- translated by f2c (version 20200916).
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

/* Table of constant values */

static integer c__50 = 50;
static integer c__1 = 1;
static integer c__3 = 3;
static integer c__7 = 7;
static integer c__300 = 300;
static integer c__2 = 2;

/* Subroutine */ int harris_(integer *jant, char *fileant, char *mode, 
	integer *idx, char *antfile, real *fs, real *fe, real *beam_main__, 
	real *offazim, ftnlen fileant_len, ftnlen mode_len, ftnlen 
	antfile_len)
{
    /* Format strings */
    static char fmt_289[] = "(i2,28x,\002=antenna number (idx)\002/a21,9x"
	    ",\002=antenna file filename\002/f7.3,23x,\002=antenna starting f"
	    "requency (MHz)\002/f7.3,23x,\002=antenna ending frequency (MHz"
	    ")\002/f7.2,23x,\002=antenna main beam (deg)\002/f7.2,23x,\002=an"
	    "tenna off azimuth angle (deg)\002)";
    static char fmt_292[] = "(10x,f7.3,10x,f10.3)";
    static char fmt_293[] = "(9x,10f7.3)";
    static char fmt_901[] = "(\002Could not create file:\002,a)";
    static char fmt_911[] = "(\002Could not OPEN file:\002,a)";
    static char fmt_921[] = "(\002Failure in subroutine harris\002)";

    /* System generated locals */
    address a__1[3], a__2[7], a__3[2];
    integer i__1, i__2[3], i__3[7], i__4[2];
    char ch__1[141], ch__2[139], ch__3[140];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    integer s_wsfi(icilist *), do_fio(integer *, char *, ftnlen), e_wsfi(void)
	    ;
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), s_wsfe(cilist *), e_wsfe(void), f_clos(cllist *),
	     f_rew(alist *), s_rsfe(cilist *), e_rsfe(void);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static real areagain[91], eff;
    static char alf[1], dat[12];
    static integer nch;
    static char exe[12];
    static real freq;
    static integer ielev, iazim;
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int system_(char *, ftnlen);
    extern integer lenchar_(char *, ftnlen);
    static integer nch_run__;
    extern /* Subroutine */ int antsave_(integer *, integer *, real *, real *,
	     real *);
    static char program[300];

    /* Fortran I/O blocks */
    static icilist io___3 = { 0, exe, 0, "(6hanttyp,i2.2)", 12, 1 };
    static icilist io___5 = { 0, dat, 0, "(6hanttyp,i2.2,4h.dat)", 12, 1 };
    static cilist io___6 = { 0, 99, 0, fmt_289, 0 };
    static cilist io___9 = { 0, 22, 0, "(a)", 0 };
    static cilist io___11 = { 0, 22, 0, "(a)", 0 };
    static cilist io___12 = { 0, 22, 0, fmt_292, 0 };
    static cilist io___16 = { 0, 22, 0, fmt_293, 0 };
    static cilist io___19 = { 0, 6, 0, fmt_901, 0 };
    static cilist io___20 = { 0, 6, 0, fmt_911, 0 };
    static cilist io___21 = { 0, 6, 0, fmt_921, 0 };


/* ******************************************************************* */
/*     11/98 Greg Hand modifications for Harris */

/*     Given an external antenna type xx (90-99), */
/*     1. create a data file ANTTYPxx.DAT */
/*     2. execute the program ..\BIN_WIN\ANTTYPxx.EXE rundirectory mode */
/*        where: */
/*              rundirectory = C:\ITSHFBC\RUN (default installation) */
/*              mode = (blank) = point-to-point */
/*                   = a = area coverage */
/* ******************************************************************* */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
    s_wsfi(&io___3);
    do_fio(&c__1, (char *)&(*jant), (ftnlen)sizeof(integer));
    e_wsfi();
    s_wsfi(&io___5);
    do_fio(&c__1, (char *)&(*jant), (ftnlen)sizeof(integer));
    e_wsfi();

/* **********Harris modification M Packer for Area Coverage 11 May 1998 ******* */

/*        This handles the Harris Type 99 antenna files.  Call the external */
/*        routines (written in C) to prepare the */
/*        GAINxx.DAT for area coverage.  Then read in the file. */
/*        We're gonna use numbers 250-299 if necessary. */
/*           Follow the same routine necessary for AREA type 13 antenna files. */
/*           The difficulty here is that antcalc is writing the GAINxx.DAT */
/*           file on lu 22 and we want to call a routine to generate the */
/*           GAINxx.DAT file. */
/*           Prepare ANTTYPxx.DAT to communicate with ANTTYPxx.EXE: */
    o__1.oerr = 1;
    o__1.ounit = 99;
    o__1.ofnmlen = nch_run__ + 13;
/* Writing concatenation */
    i__2[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 12, a__1[2] = dat;
    s_cat(ch__1, a__1, i__2, &c__3, (ftnlen)141);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = 0;
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L900;
    }
    s_wsfe(&io___6);
    do_fio(&c__1, (char *)&(*idx), (ftnlen)sizeof(integer));
    do_fio(&c__1, antfile, (ftnlen)21);
    do_fio(&c__1, (char *)&(*fs), (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&(*fe), (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&(*beam_main__), (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&(*offazim), (ftnlen)sizeof(real));
    e_wsfe();
    cl__1.cerr = 0;
    cl__1.cunit = 99;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* ********************************************************************** */
/*          Make sure ANTTYPxx.EXE exists before executing it. */
/* ********************************************************************** */
/* jw      iexe_exist=it_exist(rundir(1:nch_run-3)//'bin_win\'//exe) */
/* Writing concatenation */
    i__3[0] = 12, a__2[0] = exe;
    i__3[1] = 1, a__2[1] = " ";
    i__3[2] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[2] = 
	    crun_directory__1.rundir;
    i__3[3] = 1, a__2[3] = " ";
    i__3[4] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[4] = 
	    crun_directory__1.rootdir;
    i__3[5] = 1, a__2[5] = " ";
    i__3[6] = 1, a__2[6] = mode;
    s_cat(program, a__2, i__3, &c__7, (ftnlen)300);
    nch = lcount_(program, &c__300, (ftnlen)300);
/* jw      call gh_exec(PROGRAM,nch,1)   !  execute and wait for ANTTYPxx.EXE */
    system_(program, (ftnlen)300);
    if (*(unsigned char *)mode == ' ') {
	return 0;
    }
/*           Open GAINxx.DAT file */
/*  point-to-point is done */
    o__1.oerr = 1;
    o__1.ounit = 22;
    o__1.ofnmlen = nch_run__ + 11;
/* Writing concatenation */
    i__2[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 10, a__1[2] = fileant;
    s_cat(ch__2, a__1, i__2, &c__3, (ftnlen)139);
    o__1.ofnm = ch__2;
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
    al__1.aunit = 22;
    f_rew(&al__1);
    s_rsfe(&io___9);
    do_fio(&c__1, alf, (ftnlen)1);
    e_rsfe();
    s_rsfe(&io___11);
    do_fio(&c__1, alf, (ftnlen)1);
    e_rsfe();
    s_rsfe(&io___12);
    do_fio(&c__1, (char *)&freq, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&eff, (ftnlen)sizeof(real));
    e_rsfe();
/*           Read the rest of the file which contains antenna gain info */
    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw         call yieldit */
	s_rsfe(&io___16);
	for (ielev = 1; ielev <= 91; ++ielev) {
	    do_fio(&c__1, (char *)&areagain[ielev - 1], (ftnlen)sizeof(real));
	}
	e_rsfe();
	antsave_(idx, &iazim, &freq, &eff, areagain);
    }
/*           We are done.  Close up, take your ball, and go home. */
    cl__1.cerr = 0;
    cl__1.cunit = 22;
    cl__1.csta = 0;
    f_clos(&cl__1);
    return 0;
/* *****End Harris mod      ************************************************* */
L900:
    s_wsfe(&io___19);
/* Writing concatenation */
    i__4[0] = nch_run__, a__3[0] = crun_directory__1.rundir;
    i__4[1] = 12, a__3[1] = dat;
    s_cat(ch__3, a__3, i__4, &c__2, (ftnlen)140);
    do_fio(&c__1, ch__3, nch_run__ + 12);
    e_wsfe();
    goto L920;
L910:
    s_wsfe(&io___20);
/* Writing concatenation */
    i__2[0] = nch_run__, a__1[0] = crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 10, a__1[2] = fileant;
    s_cat(ch__2, a__1, i__2, &c__3, (ftnlen)139);
    do_fio(&c__1, ch__2, nch_run__ + 11);
    e_wsfe();
L920:
    s_wsfe(&io___21);
    e_wsfe();
    s_stop("Fatal error in subroutine harris", (ftnlen)32);
    return 0;
} /* harris_ */

