/* ./voacapw/voacapw.f -- translated by f2c (version 20200916).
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
    char rundir[128], rootdir[128], areadir[128], areainv[128];
} crun_directory__;

#define crun_directory__1 crun_directory__

struct {
    real wt[20], xt[20];
    integer nt, npl;
    real xnpl, twdiv;
} datr_;

#define datr_1 datr_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    integer ia[6], ib[6], ikim[60]	/* was [10][6] */;
    real eslcof[275]	/* was [5][55] */, esmcof[427]	/* was [7][61] */, 
	    esucof[275]	/* was [5][55] */, f2cof[988]	/* was [13][76] */, 
	    fm3cof[441]	/* was [9][49] */, ercof[198]	/* was [9][22] */;
} one_;

#define one_1 one_

struct {
    real f2d[576]	/* was [16][6][6] */, p[3712]	/* was [29][16][8] */,
	     abp[18]	/* was [2][9] */, dud[300]	/* was [5][12][5] */, 
	    fam[168]	/* was [14][12] */, sys[864]	/* was [9][16][6] */, 
	    perr[216]	/* was [9][4][6] */;
} two_;

#define two_1 two_

struct {
    real ab[318];
} two_ab__;

#define two_ab__1 two_ab__

struct {
    integer iround;
} cround_;

#define cround_1 cround_

struct {
    char areach[1];
} careach_;

#define careach_1 careach_

struct {
    char model[8];
} cmodel_;

#define cmodel_1 cmodel_

struct {
    char listing[1], formfeed[1];
} clisting_;

#define clisting_1 clisting_

struct {
    integer i_s_to_i__;
} c_s_to_i__;

#define c_s_to_i__1 c_s_to_i__

struct {
    logical iharris;
} charris_;

#define charris_1 charris_

struct {
    integer idistance, ndistance, ihr;
} cdistance_;

#define cdistance_1 cdistance_

struct {
    integer ntime;
} ctime_;

#define ctime_1 ctime_

struct {
    integer ntp, idx_tp__[911];
} cciraf_tp__;

#define cciraf_tp__1 cciraf_tp__

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

struct {
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    integer iarea_batch__;
    char alf_label__[80];
} cprogress_;

#define cprogress_1 cprogress_

struct {
    integer icancel_batch__;
} ccancel_batch__;

#define ccancel_batch__1 ccancel_batch__

struct {
    real g_magnetic_lat__, g_magnetic_lon__;
} cnorth_pole__;

#define cnorth_pole__1 cnorth_pole__

/* Table of constant values */

static real c_b2 = 2.f;
static integer c__1 = 1;
static integer c__0 = 0;
static integer c__2 = 2;
static integer c__3 = 3;
static integer c__50 = 50;
static integer c__5 = 5;
static integer c__61 = 61;
static integer c__64 = 64;
static integer c__38 = 38;
static integer c__6 = 6;
static integer c__941 = 941;
static integer c__4 = 4;
static integer c__9 = 9;

/* # voacap.f */
/*      winapp 80000,260000 */
/* cc      winapp 240000,500000 */
/* Main program */ int MAIN__(void)
{
    /* Initialized data */

    static integer iia[6] = { 1,276,703,978,1966,2407 };
    static integer iib[6] = { 5,7,5,13,9,9 };

    /* Format strings */
    static char fmt_39[] = "(\002 BATCH area file(\002,i4,\002 of \002,i4"
	    ",\002):\002,a)";
    static char fmt_51[] = "(\002 Calculating \002,a,\002 signal\002)";
    static char fmt_998[] = "(/,\002 Batch processing has been aborted.\002)";

    /* System generated locals */
    address a__1[2], a__2[3], a__3[5], a__4[6];
    integer i__1[2], i__2[3], i__3, i__4[5], i__5[6];
    real r__1;
    char ch__1[145], ch__2[130], ch__3[147], ch__4[149], ch__5[270], ch__6[
	    139], ch__7[141], ch__8[140];
    olist o__1;
    cllist cl__1;
    alist al__1;
    inlist ioin__1;

    /* Builtin functions */
    double pow_ri(real *, integer *);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen), s_wsfe(cilist *), do_fio(
	    integer *, char *, ftnlen), e_wsfe(void), i_indx(char *, char *, 
	    ftnlen, ftnlen);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_inqu(inlist *), f_open(olist *), f_rew(alist *), s_rsfe(cilist *
	    ), e_rsfe(void), f_clos(cllist *), s_wsfi(icilist *), e_wsfi(void)
	    ;
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    static char absorption_mode__[1];
    extern /* Subroutine */ int read_asc__(char *, ftnlen);
    static char areafile[141];
    static integer icircuit, i__;
    static char area_meth__[1];
    extern /* Subroutine */ int set_magnetic_pole__(void);
    static char ci[5], file_batch__[141];
    extern /* Subroutine */ int print_help__(void);
    static integer filenumctr;
    static char ich[1], alf[80];
    static integer nch;
    static char dum[1];
    static integer narea_batch__, ios;
    static char alf_fileout__[50];
    extern /* Subroutine */ int count_batch__(integer *, integer *);
    static integer nch2, nch3;
    extern /* Subroutine */ int exit_(integer *);
    static char c_arg__[143];
    extern /* Subroutine */ int batch_(integer *, char *, char *, integer *, 
	    ftnlen, ftnlen);
    extern integer iargc_(void);
    static integer idone, istat, iprocess_ctrl__, nch_in__;
    static char filein[141], append[1];
    static integer ierase;
    extern /* Subroutine */ int getarg_(integer *, char *, ftnlen);
    static integer iabort, argctr;
    static logical doesit;
    extern /* Subroutine */ int hfmufs_(char *, ftnlen);
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int unlink_(char *, integer *, ftnlen), hfmufs2_(
	    char *, ftnlen);
    static char alf_iarea_batch__[4];
    extern /* Subroutine */ int batch_s__(integer *, char *, char *, integer *
	    , ftnlen, ftnlen), antcalc_(char *, char *, ftnlen, ftnlen), 
	    areamap_(char *, char *, char *, char *, ftnlen, ftnlen, ftnlen, 
	    ftnlen);
    static char alf_narea_batch__[4];
    extern integer lenchar_(char *, ftnlen);
    static real command;
    static integer nch_run__, nch_out__;
    static char fileout[141];

    /* Fortran I/O blocks */
    static cilist io___9 = { 0, 6, 0, "('voacapl - release ',a)", 0 };
    static cilist io___11 = { 0, 6, 0, "(A, A)", 0 };
    static cilist io___12 = { 0, 6, 0, "(A, A)", 0 };
    static cilist io___17 = { 0, 21, 0, "(a)", 0 };
    static cilist io___18 = { 0, 6, 0, "(' Root Directory: ',a)", 0 };
    static cilist io___19 = { 0, 6, 0, "(' Run Directory:  ',a)", 0 };
    static cilist io___22 = { 0, 6, 0, "(' Area Inv Directory: ',a)", 0 };
    static cilist io___23 = { 0, 6, 0, "(' Area Directory: ',a)", 0 };
    static cilist io___25 = { 0, 61, 1, "(a)", 0 };
    static cilist io___26 = { 0, 6, 0, fmt_39, 0 };
    static icilist io___28 = { 0, alf_narea_batch__, 0, "(i4)", 4, 1 };
    static icilist io___30 = { 0, alf_iarea_batch__, 0, "(i4)", 4, 1 };
    static cilist io___38 = { 0, 0, 0, "(20x,a)", 0 };
    static cilist io___42 = { 1, 38, 0, "(a)", 0 };
    static cilist io___44 = { 0, 6, 0, "(' Output is being written to: ',a,/)"
	    , 0 };
    static cilist io___46 = { 0, 6, 0, "(' Output is being written to: ',a,/)"
	    , 0 };
    static cilist io___48 = { 0, 6, 0, fmt_51, 0 };
    static cilist io___49 = { 0, 6, 0, fmt_51, 0 };
    static cilist io___50 = { 0, 6, 0, "(' Area Input File: ',a)", 0 };
    static cilist io___51 = { 0, 6, 0, "(' Area Output File: ',a)", 0 };
    static cilist io___53 = { 0, 6, 0, "(' Inverse Area Input File: ',a)", 0 }
	    ;
    static cilist io___54 = { 0, 6, 0, "(' Inverse Area Output File: ',a)", 0 
	    };
    static cilist io___55 = { 0, 6, 0, "(' Opening output file: ',a)", 0 };
    static cilist io___56 = { 0, 21, 0, "(8x,a)", 0 };
    static icilist io___58 = { 0, filein, 0, "(A11, I1)", 141, 1 };
    static icilist io___59 = { 0, fileout, 0, "(A, I1)", 141, 1 };
    static icilist io___60 = { 0, filein, 0, "(A11, I2)", 141, 1 };
    static icilist io___61 = { 0, fileout, 0, "(A, I2)", 141, 1 };
    static cilist io___62 = { 0, 6, 0, "(' Error: Could not open file voaare"
	    "a.cir for BATCH AREA: ',a)", 0 };
    static cilist io___63 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___64 = { 0, 6, 0, "(' VOACAPW:920')", 0 };
    static cilist io___65 = { 0, 6, 0, "(' Error: voacapl not executed prope"
	    "rly.')", 0 };
    static cilist io___66 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___67 = { 0, 6, 0, "(' Error: Unable to open itshfbc dir"
	    "ectory at: ',a)", 0 };
    static cilist io___68 = { 0, 6, 0, "(' Run the command \"makeitshbc\" to"
	    " create a copy of the')", 0 };
    static cilist io___69 = { 0, 6, 0, "(' itshfbc directory in your home di"
	    "rectory.')", 0 };
    static cilist io___70 = { 0, 6, 0, "(' VOACAPW:941')", 0 };
    static cilist io___71 = { 0, 6, 0, "(' Error: The specified input file w"
	    "as not found: ',a)", 0 };
    static cilist io___72 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___73 = { 0, 6, 0, "(' VOACAPW:942')", 0 };
    static cilist io___74 = { 0, 6, 0, "(' Error: The specified input file w"
	    "as not found: ',a)", 0 };
    static cilist io___75 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___76 = { 0, 6, 0, "(' VOACAPW:943')", 0 };
    static cilist io___77 = { 0, 6, 0, "(' Error: The specified input file w"
	    "as not found: ',a)", 0 };
    static cilist io___78 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___79 = { 0, 6, 0, "(' VOACAPW:')", 0 };
    static cilist io___80 = { 0, 6, 0, "(' Error: The specified input file w"
	    "as not found: ',a)", 0 };
    static cilist io___81 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___82 = { 0, 6, 0, "(' VOACAPW:945')", 0 };
    static cilist io___83 = { 0, 6, 0, "(' Error opening output file : ',a)", 
	    0 };
    static cilist io___84 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___85 = { 0, 6, 0, "(' VOACAPW:946')", 0 };
    static icilist io___87 = { 0, ci, 0, "(I3)", 5, 1 };
    static cilist io___88 = { 0, 6, 0, "(' Error code (',a,')')", 0 };
    static cilist io___89 = { 0, 6, 0, "(' Error: Unable to open run directo"
	    "ry at: ',a)", 0 };
    static cilist io___90 = { 0, 6, 0, "(' VOACAPW:947')", 0 };
    static cilist io___91 = { 0, 6, 0, "(' Error opening output file : ',a)", 
	    0 };
    static cilist io___92 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___93 = { 0, 6, 0, "(' VOACAPW:948')", 0 };
    static icilist io___94 = { 0, ci, 0, "(I3)", 5, 1 };
    static cilist io___95 = { 0, 6, 0, "(' Error code (',a,')')", 0 };
    static cilist io___96 = { 0, 6, 0, "(' Error opening temporary scratch f"
	    "ile : ',a)", 0 };
    static cilist io___97 = { 0, 6, 0, "(' Refer to the man page (\"man voac"
	    "apl\") for help.')", 0 };
    static cilist io___98 = { 0, 6, 0, "(' VOACAPW:960')", 0 };
    static icilist io___99 = { 0, ci, 0, "(I3)", 5, 1 };
    static cilist io___100 = { 0, 6, 0, "(' Error code (',a,')')", 0 };
    static cilist io___101 = { 0, 6, 0, "(' Error opening file : ',a)", 0 };
    static cilist io___102 = { 0, 6, 0, "(' Refer to the man page (\"man voa"
	    "capl\") for help.')", 0 };
    static cilist io___103 = { 0, 6, 0, "(' VOACAPW:962')", 0 };
    static icilist io___104 = { 0, ci, 0, "(I3)", 5, 1 };
    static cilist io___105 = { 0, 6, 0, "(' Error code (',a,')')", 0 };
    static cilist io___106 = { 0, 6, 0, "(' Error opening file : ',a)", 0 };
    static cilist io___107 = { 0, 6, 0, "(' Refer to the man page (\"man voa"
	    "capl\") for help.')", 0 };
    static cilist io___108 = { 0, 6, 0, "(' VOACAPW:964')", 0 };
    static icilist io___109 = { 0, ci, 0, "(I3)", 5, 1 };
    static cilist io___110 = { 0, 6, 0, "(' Error code (',a,')')", 0 };
    static cilist io___111 = { 0, 61, 1, "(a)", 0 };
    static cilist io___112 = { 0, 6, 0, fmt_39, 0 };
    static icilist io___113 = { 0, alf_iarea_batch__, 0, "(i4)", 4, 1 };
    static icilist io___114 = { 0, alf_iarea_batch__, 0, "(i4)", 4, 1 };
    static cilist io___116 = { 0, 6, 0, "(1x)", 0 };
    static cilist io___118 = { 0, 6, 0, fmt_998, 0 };


/*    +                (filein,fileout,areach) */
/* *********************************************************************** */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module cversn ---- */
/* ---- converted from module crun_directory ---- */
/* *********************************************************************** */
/* jw     include <windows.ins> */
/* *********************************************************************** */
/* Execute with: */
/*    VOACAPW.EXE [S] directory VOACAPX.DAT VOACAPX.OUT a  (P-P circuit) */
/*    VOACAPW.EXE [S] directory VOACAPG.DAT VOACAPG.OUT    (P-P graph) */
/*    VOACAPW.EXE [S] directory VOACAPD.DAT VOACAPD.OUT    (P-P distance) */
/*    VOACAPW.EXE [S] directory VOACAPT.DAT VOACAPT.OUT    (P-P time) */
/*    VOACAPW.EXE [S] directory BATCH                      (P-P batch) */
/*    VOACAPW.EXE [S] directory BATCH deckname.dat         (P-P NEW batch) */
/*    VOACAPW.EXE [S] directory BATCH deckname.dat nam.out (P-P NEW batch) */
/*    VOACAPW.EXE [S] directory AREA CALC VOAAREAW.CIR     (AREA batch) */
/*    VOACAPW.EXE [S] directory AREA method pathname       (AREA single) */
/*    VOACAPW.EXE [S] directory INV  CALC VOAAREAW.CIR     (AREA INVERSE batch) */
/*    VOACAPW.EXE [S] directory INV  method pathname       (AREA INVERSE single) */
/*    VOACAPW.EXE [S] directory CIRAF pathname             (CIRAF single) */
/* where: */
/*    [S]       = SILENT, then no messages are written to output window */
/*    directory = full pathname to the install directory (e.g. c:\ITSHFBC) */
/*    method    = (CALC/SCREEN/PRINT) */
/*    pathname  = pathname below directory\AREADATA\ of input data file */
/*                (e.g. DEFAULT\DEFAULT.VOA) */
/*    deckname  = where raw input deck is found. */
/*                cannot be named VOACAPX.DAT. */
/*    a         = append results to output file */

/* *********************************************************************** */
/* ************************************************************************ */
/*          Execute with: */
/*                  voacapw filein fileout list */
/*                       where: */
/*                             filein  = input card image data file */
/*                                     = 'batch' is special batch processing */
/*                             fileout = output file to create */
/*                             list    = n = do not list input deck */
/*                                     =   = list input deck */
/*                                     = a = area coverage mode */
/*                                           fileout is directory name */
/*                                           filein 1st record contains name */
/* *********************************************************************** */
/*  Modification by Greg Hand NTIA/ITS.S3  (303)-497-3375. */
/*  VOACAP modified for NTIA/ITS HP730 computer system beginning 7/28/92. */
/*  The D in column 1 are lines which will NOT be compiled for PCVOACAP. */
/*  PCVOACAP is compiled with MicroSoft FORTRAN. This should simplify */
/*  by not needing to maintain 2 different sources. Some other minor */
/*  differences need to be addressed ( e.g. getting filein,fileout). */
/* -------------------------------- */
/* %lc:gsp 28-DEC-1994:1st change, program voacapw   ********************* */
/* %lc    .Changes made affecting "MUF DAYS" calculation in REGMOD */
/* %lc    .Changes made in reliability calculation in RELBIL */
/* %lc */
/* %lc    comments regarding changes may be collected by stripping lines */
/* %lc    with this 'c%lc' prefix. Should be insensitive to case to be safe. */
/* %lc            George Scott Pinson */
/* %lc            Lucas Consulting */
/* %lc            2900 Valmont Rd, Suite H */
/* %lc            Boulder, Co 80301 */
/* %lc:. end change                  *************************************** */
/* *********************************************************************** */

/*  THIS is the July 1988 Version of the IONOSPHERIC COMMUNICATIONS ANALYSIS */
/*  AND PREDICTION Program (IONCAP) developed by Frank RHOADS, NRL Code 4184, */
/*  from the 85.04 version obtained from I.T.S. by, AND for, VOA.  It is an */
/*  INTEGRATED SYSTEM of SUBROUTINEs that is designed to analyse IONOSPHERIC */
/*  PARAMETERs AND PREDICT the PERFORMANCE of RADIO SYSTEMs that utilize */
/*  HIGH-FREQUENCY (HF) SKY-WAVE PROPAGATION. */

/* --------------------------------- */

/*  D     INCLUDE 'NEWCAP.DOC/LIST'      ! 3 additional PAGEs of INFO */

/* WEIGHTS AND ABSCISSCAE FOR 40 POINT GUASSIAN SET BELOW: */
/* NUMERICAL MAP COEFICENTS (SEE REDMAP): */
/* MORE COEFICENTS AND TABLES (SEE REDMAP): */
/* jw      character filein*64,fileout*64,areafile*30 */
/*      character file_batch*64 */
/* jw      integer*2 istat */
/*  =1= S/I calculations */
/*  =1=harris99.exe exists */
/*  plot vs distance */
/*  plot vs time */
/*  PROGRAM VERSION NUMBER, PROGRAM CONTROL VARIABLES */
/*      common /CVERSN/ VERSN */
/*      character VERSN*8 */
/* jw      real*8 start_time,end_time */
/*      common /crun_directory/ rundir */
/*         character rundir*50 */
/* jw      integer (kind=3) count_underflow */
/* jw      logical (kind=2) permission */
/* ******************************************************************* */
/* Integer added by JW to emulate the function of the cmnam() function */
/* using the get_command_argument() function */
/* ******************************************************************* */
/* jw added by JW to emulate the function of cmnam() */
/* jw File Number Counter used for nameing area files */

/* SET PREDEFINED CONSTANTS: */



    two_1.f2d[0] = -1.f;
    for (i__ = 1; i__ <= 6; ++i__) {
	one_1.ia[i__ - 1] = iia[i__ - 1];
/* L100: */
	one_1.ib[i__ - 1] = iib[i__ - 1];
    }
/*  DEFINE NT - POINT GAUSSIAN INTEGRATION */
    datr_1.nt = 20;
/*  USE LINEAR INTERVAL TRANSFORMATION TO (-1,1) */
    datr_1.npl = 1;
    datr_1.xnpl = (real) datr_1.npl;
    datr_1.twdiv = 1.f / (real)pow_ri(&c_b2, &datr_1.npl);
/* ****************************************************** */
    c_s_to_i__1.i_s_to_i__ = 0;
/*  =1= S/I calculations */
    cprogress_1.iarea_batch__ = 0;
    ccancel_batch__1.icancel_batch__ = 0;
    s_copy(cmodel_1.model, "  VOACAP", (ftnlen)8, (ftnlen)8);
    cciraf_tp__1.ntp = 0;
/*  # of CIRAF test points to calculate */
    ctime_1.ntime = 0;
    cdistance_1.ihr = 1;
/* ****************************************************** */
/* set the argument and file number counters to 1 */
/* ****************************************************** */
    argctr = 1;
    filenumctr = 1;
    getarg_(&argctr, c_arg__, (ftnlen)143);
/* jw */
    ++argctr;
    nch = lenchar_(c_arg__, (ftnlen)143);
/* ****************************************************************** */
/* Process posix type commands that appear before then run directory */
/* ****************************************************************** */
/* If a run direcory is specified then we'll use this for all */
/* volatile data. */
/* ****************************************************************** */
    s_copy(crun_directory__1.rundir, "", (ftnlen)128, (ftnlen)0);
    s_copy(crun_directory__1.areadir, "", (ftnlen)128, (ftnlen)0);
    s_copy(crun_directory__1.areainv, "", (ftnlen)128, (ftnlen)0);
    r__1 = (real) iargc_();
    for (command = 1.f; command <= r__1; command += 1.f) {
	if (*(unsigned char *)c_arg__ != '-') {
	    goto L2090;
	}
	if (s_cmp(c_arg__, "--version", (ftnlen)9, (ftnlen)9) == 0 || s_cmp(
		c_arg__, "-v", (ftnlen)2, (ftnlen)2) == 0) {
	    s_wsfe(&io___9);
	    do_fio(&c__1, "Test            ", (ftnlen)16);
	    e_wsfe();
	    exit_(&c__0);
	} else if (s_cmp(c_arg__, "-h", (ftnlen)2, (ftnlen)2) == 0) {
	    print_help__();
	    exit_(&c__0);
	} else if (s_cmp(c_arg__, "--silent", (ftnlen)2, (ftnlen)8) == 0 || 
		s_cmp(c_arg__, "-s", (ftnlen)2, (ftnlen)2) == 0) {
	    cquiet_1.iquiet = 1;
	} else if (s_cmp(c_arg__, "--absorption-mode=", (ftnlen)18, (ftnlen)
		18) == 0) {
	    if (i_indx("WIAa", c_arg__ + 18, (ftnlen)4, (ftnlen)1) > 0) {
		*(unsigned char *)absorption_mode__ = *(unsigned char *)&
			c_arg__[18];
	    } else {
		s_wsfe(&io___11);
		do_fio(&c__1, "Invalid absorption mode: ", (ftnlen)25);
		do_fio(&c__1, c_arg__ + 18, (ftnlen)1);
		e_wsfe();
	    }
	} else if (s_cmp(c_arg__, "--run-dir=", (ftnlen)10, (ftnlen)10) == 0) 
		{
	    s_copy(crun_directory__1.rundir, c_arg__ + 10, (ftnlen)128, 
		    lenchar_(c_arg__, (ftnlen)143) - 10);
	    s_copy(crun_directory__1.areadir, c_arg__ + 10, (ftnlen)128, 
		    lenchar_(c_arg__, (ftnlen)143) - 10);
	    s_copy(crun_directory__1.areainv, c_arg__ + 10, (ftnlen)128, 
		    lenchar_(c_arg__, (ftnlen)143) - 10);
/*        else if (c_arg(1:11).eq.'--area-dir=') then */
/*            areadir = c_arg(12:lenchar(c_arg)) */
	} else {
	    s_wsfe(&io___12);
	    do_fio(&c__1, "Option not recognised: ", (ftnlen)23);
	    do_fio(&c__1, c_arg__, (ftnlen)143);
	    e_wsfe();
	}
	getarg_(&argctr, c_arg__, (ftnlen)143);
	++argctr;
    }
L2090:
/* ****************************************************** */
/*     check that the itshfbc directory exists, quit with */
/*     a message about creating one if not. */
/* ****************************************************** */
/*      nch=lenchar(c_arg) */
    ioin__1.inerr = 0;
    ioin__1.infilen = lenchar_(c_arg__, (ftnlen)143) + 2;
/* Writing concatenation */
    i__1[0] = lenchar_(c_arg__, (ftnlen)143), a__1[0] = c_arg__;
    i__1[1] = 2, a__1[1] = "/.";
    s_cat(ch__1, a__1, i__1, &c__2, (ftnlen)145);
    ioin__1.infile = ch__1;
    ioin__1.inex = &doesit;
    ioin__1.inopen = 0;
    ioin__1.innum = 0;
    ioin__1.innamed = 0;
    ioin__1.inname = 0;
    ioin__1.inacc = 0;
    ioin__1.inseq = 0;
    ioin__1.indir = 0;
    ioin__1.infmt = 0;
    ioin__1.inform = 0;
    ioin__1.inunf = 0;
    ioin__1.inrecl = 0;
    ioin__1.innrec = 0;
    ioin__1.inblank = 0;
    f_inqu(&ioin__1);
    if (! doesit) {
	goto L941;
    }
    s_copy(crun_directory__1.rootdir, c_arg__, (ftnlen)128, lenchar_(c_arg__, 
	    (ftnlen)143));
    if (lenchar_(crun_directory__1.rundir, (ftnlen)128) == 0) {
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rootdir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 3, a__2[2] = "run";
	s_cat(crun_directory__1.rundir, a__2, i__2, &c__3, (ftnlen)128);
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rootdir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 8, a__2[2] = "areadata";
	s_cat(crun_directory__1.areadir, a__2, i__2, &c__3, (ftnlen)128);
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rootdir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 8, a__2[2] = "area_inv";
	s_cat(crun_directory__1.areainv, a__2, i__2, &c__3, (ftnlen)128);
    }
    ioin__1.inerr = 0;
    ioin__1.infilen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 2;
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__1[1] = 2, a__1[1] = "/.";
    s_cat(ch__2, a__1, i__1, &c__2, (ftnlen)130);
    ioin__1.infile = ch__2;
    ioin__1.inex = &doesit;
    ioin__1.inopen = 0;
    ioin__1.innum = 0;
    ioin__1.innamed = 0;
    ioin__1.inname = 0;
    ioin__1.inacc = 0;
    ioin__1.inseq = 0;
    ioin__1.indir = 0;
    ioin__1.infmt = 0;
    ioin__1.inform = 0;
    ioin__1.inunf = 0;
    ioin__1.inrecl = 0;
    ioin__1.innrec = 0;
    ioin__1.inblank = 0;
    f_inqu(&ioin__1);
    if (! doesit) {
	goto L947;
    }
/*     set_run is no longer required now that we're using absolute file paths */
/*     TODO Look at replaceing set_run with something that performs a few sanity checks. */
/*      call set_run            !  make sure we are in ..\RUN directory */
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
/* cc      open(72,file='voacap_dmp.txt') */
/* cc      rewind(72) */
/* ****************************************************** */
    ierase = 0;
/*  do not erase */
    s_copy(alf, "ERASE debug window", (ftnlen)80, (ftnlen)18);
/* jw      open(21,file=rundir(1:nch_run-3)//'database\debug.txt',status='old',err=101) */
    o__1.oerr = 1;
    o__1.ounit = 21;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 19;
/* Writing concatenation */
    i__4[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__3[0] = 
	    crun_directory__1.rootdir;
    i__4[1] = 1, a__3[1] = "/";
    i__4[2] = 8, a__3[2] = "database";
    i__4[3] = 1, a__3[3] = "/";
    i__4[4] = 9, a__3[4] = "debug.txt";
    s_cat(ch__3, a__3, i__4, &c__5, (ftnlen)147);
    o__1.ofnm = ch__3;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__3 = f_open(&o__1);
    if (i__3 != 0) {
	goto L101;
    }
    al__1.aerr = 0;
    al__1.aunit = 21;
    f_rew(&al__1);
    s_rsfe(&io___17);
    do_fio(&c__1, alf, (ftnlen)80);
    e_rsfe();
    cl__1.cerr = 0;
    cl__1.cunit = 21;
    cl__1.csta = 0;
    f_clos(&cl__1);
L101:
    if (s_cmp(alf, "ERASE debug window", (ftnlen)18, (ftnlen)18) == 0) {
	ierase = 1;
    }
/* cc      ierase=0    !  do not erase */
/* ****************************************************** */
/*  do erase */
    cround_1.iround = 0;
/* cc      open(21,file=rundir(1:nch_run-3)// */
/* cc     +        'database\round.txt',status='old',err=102) */
/* cc      close(21) */
/* cc      iround=1  !  do round */
/* cc102   continue */
/* **************************************************************** */
/*  do not round */
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___18);
	do_fio(&c__1, crun_directory__1.rootdir, lenchar_(
		crun_directory__1.rootdir, (ftnlen)128));
	e_wsfe();
    }
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___19);
	do_fio(&c__1, crun_directory__1.rundir, lenchar_(
		crun_directory__1.rundir, (ftnlen)128));
	e_wsfe();
    }
/* **************************************************************** */
/* jw      iharris=it_exist(rundir(1:nch_run-3)//bin_win\anttyp99.exe') */
    ioin__1.inerr = 0;
    ioin__1.infilen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 21;
/* Writing concatenation */
    i__4[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__3[0] = 
	    crun_directory__1.rootdir;
    i__4[1] = 1, a__3[1] = "/";
    i__4[2] = 7, a__3[2] = "bin_win";
    i__4[3] = 1, a__3[3] = "/";
    i__4[4] = 12, a__3[4] = "anttyp99.exe";
    s_cat(ch__4, a__3, i__4, &c__5, (ftnlen)149);
    ioin__1.infile = ch__4;
    ioin__1.inex = &charris_1.iharris;
    ioin__1.inopen = 0;
    ioin__1.innum = 0;
    ioin__1.innamed = 0;
    ioin__1.inname = 0;
    ioin__1.inacc = 0;
    ioin__1.inseq = 0;
    ioin__1.indir = 0;
    ioin__1.infmt = 0;
    ioin__1.inform = 0;
    ioin__1.inunf = 0;
    ioin__1.inrecl = 0;
    ioin__1.innrec = 0;
    ioin__1.inblank = 0;
    f_inqu(&ioin__1);
/* **************************************************************** */
/* jw      call del_abt     !  delete the voaarea.abt & voacap.abt files */
    *(unsigned char *)clisting_1.listing = 'Y';
    *(unsigned char *)careach_1.areach = ' ';
/* jw      filein=cmnam() */
    getarg_(&argctr, filein, (ftnlen)141);
    ++argctr;
/* cc      write(*,'('' filein='',a)') filein */
/* jw */
    if (*(unsigned char *)filein == ' ') {
	s_copy(filein, "voacapx.dat", (ftnlen)141, (ftnlen)11);
    }
/* jw      call lcase(filein,20) */
    if (s_cmp(filein, "area ", (ftnlen)5, (ftnlen)5) == 0 || s_cmp(filein, 
	    "inv ", (ftnlen)4, (ftnlen)4) == 0) {
/* area coverage */
	*(unsigned char *)careach_1.areach = 'A';
	if (*(unsigned char *)filein == 'i') {
	    *(unsigned char *)careach_1.areach = 'I';
	}
/* jw This test seems redundant as we check for the file just a few */
/*    lines below */
/* jw        inquire(file=areadir(1:lenchar(areadir))//'/.', exist=doesit) */
/* jw        if (.not. doesit) goto 947 */
/* jw         area_meth=cmnam() */
/* jw         if(area_meth.eq.' ') area_meth='c' */
/*  inverse area coverage */
	getarg_(&argctr, area_meth__, (ftnlen)1);
/* jw */
	++argctr;
/* jw */
	if (lenchar_(area_meth__, (ftnlen)1) == 0) {
	    *(unsigned char *)area_meth__ = 'c';
	}
/* jw         filein=cmnam() */
/* calc */
	getarg_(&argctr, filein, (ftnlen)141);
/* jw */
	++argctr;
/*        Check the area input file exists and is readable */
/* jw */
	if (*(unsigned char *)careach_1.areach == 'I') {
	    if (cquiet_1.iquiet == 0) {
		s_wsfe(&io___22);
		do_fio(&c__1, crun_directory__1.areainv, lenchar_(
			crun_directory__1.areainv, (ftnlen)128));
		e_wsfe();
	    }
	    ioin__1.inerr = 0;
	    ioin__1.infilen = lenchar_(crun_directory__1.areainv, (ftnlen)128)
		     + 142;
/* Writing concatenation */
	    i__2[0] = lenchar_(crun_directory__1.areainv, (ftnlen)128), a__2[
		    0] = crun_directory__1.areainv;
	    i__2[1] = 1, a__2[1] = "/";
	    i__2[2] = 141, a__2[2] = filein;
	    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	    ioin__1.infile = ch__5;
	    ioin__1.inex = &doesit;
	    ioin__1.inopen = 0;
	    ioin__1.innum = 0;
	    ioin__1.innamed = 0;
	    ioin__1.inname = 0;
	    ioin__1.inacc = 0;
	    ioin__1.inseq = 0;
	    ioin__1.indir = 0;
	    ioin__1.infmt = 0;
	    ioin__1.inform = 0;
	    ioin__1.inunf = 0;
	    ioin__1.inrecl = 0;
	    ioin__1.innrec = 0;
	    ioin__1.inblank = 0;
	    f_inqu(&ioin__1);
	} else {
	    if (cquiet_1.iquiet == 0) {
		s_wsfe(&io___23);
		do_fio(&c__1, crun_directory__1.areadir, lenchar_(
			crun_directory__1.areadir, (ftnlen)128));
		e_wsfe();
	    }
	    ioin__1.inerr = 0;
	    ioin__1.infilen = lenchar_(crun_directory__1.areadir, (ftnlen)128)
		     + 142;
/* Writing concatenation */
	    i__2[0] = lenchar_(crun_directory__1.areadir, (ftnlen)128), a__2[
		    0] = crun_directory__1.areadir;
	    i__2[1] = 1, a__2[1] = "/";
	    i__2[2] = 141, a__2[2] = filein;
	    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	    ioin__1.infile = ch__5;
	    ioin__1.inex = &doesit;
	    ioin__1.inopen = 0;
	    ioin__1.innum = 0;
	    ioin__1.innamed = 0;
	    ioin__1.inname = 0;
	    ioin__1.inacc = 0;
	    ioin__1.inseq = 0;
	    ioin__1.indir = 0;
	    ioin__1.infmt = 0;
	    ioin__1.inform = 0;
	    ioin__1.inunf = 0;
	    ioin__1.inrecl = 0;
	    ioin__1.innrec = 0;
	    ioin__1.inblank = 0;
	    f_inqu(&ioin__1);
	}
	if (! doesit) {
	    goto L944;
	}
/* jw         call lcase(filein,20) */
/* cc         write(*,'('' filein='',a)') filein */
	if (s_cmp(filein, "voaareaw.cir", (ftnlen)12, (ftnlen)12) == 0) {
/* jw            call seconds_since_1980@(start_time)    !  use to calc time */
/*  batch area coverage */
	    ++cprogress_1.iarea_batch__;
/* jw            open(61,file=rundir(1:nch_run)//'\'//filein, status='old',err=920) */
	    o__1.oerr = 1;
	    o__1.ounit = 61;
	    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
		    142;
/* Writing concatenation */
	    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0]
		     = crun_directory__1.rundir;
	    i__2[1] = 1, a__2[1] = "/";
	    i__2[2] = 141, a__2[2] = filein;
	    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	    o__1.ofnm = ch__5;
	    o__1.orl = 0;
	    o__1.osta = "old";
	    o__1.oacc = 0;
	    o__1.ofm = 0;
	    o__1.oblnk = 0;
	    i__3 = f_open(&o__1);
	    if (i__3 != 0) {
		goto L920;
	    }
	    al__1.aerr = 0;
	    al__1.aunit = 61;
	    f_rew(&al__1);
	    count_batch__(&c__61, &narea_batch__);
/*  count # files to process */
	    i__3 = s_rsfe(&io___25);
	    if (i__3 != 0) {
		goto L999;
	    }
	    i__3 = do_fio(&c__1, filein, (ftnlen)141);
	    if (i__3 != 0) {
		goto L999;
	    }
	    i__3 = e_rsfe();
	    if (i__3 != 0) {
		goto L999;
	    }
	    if (cquiet_1.iquiet == 0) {
		s_wsfe(&io___26);
		do_fio(&c__1, (char *)&cprogress_1.iarea_batch__, (ftnlen)
			sizeof(integer));
		do_fio(&c__1, (char *)&narea_batch__, (ftnlen)sizeof(integer))
			;
		do_fio(&c__1, filein, (ftnlen)141);
		e_wsfe();
	    }
	    s_wsfi(&io___28);
	    do_fio(&c__1, (char *)&narea_batch__, (ftnlen)sizeof(integer));
	    e_wsfi();
	    s_wsfi(&io___30);
	    do_fio(&c__1, (char *)&cprogress_1.iarea_batch__, (ftnlen)sizeof(
		    integer));
	    e_wsfi();
	}
	s_copy(fileout, "voaareax", (ftnlen)141, (ftnlen)8);
/* cc         write(*,'(''before areamap, filein='',a)') filein */
	areamap_(careach_1.areach, filein, fileout, area_meth__, (ftnlen)1, (
		ftnlen)141, (ftnlen)141, (ftnlen)1);
	s_copy(filein, "voaareax.da1", (ftnlen)141, (ftnlen)12);
/* Writing concatenation */
	i__1[0] = lenchar_(crun_directory__1.areadir, (ftnlen)128), a__1[0] = 
		crun_directory__1.areadir;
	i__1[1] = 1, a__1[1] = "/";
	s_cat(fileout, a__1, i__1, &c__2, (ftnlen)141);
	if (*(unsigned char *)careach_1.areach == 'I') {
/* Writing concatenation */
	    i__1[0] = lenchar_(crun_directory__1.areainv, (ftnlen)128), a__1[
		    0] = crun_directory__1.areainv;
	    i__1[1] = 1, a__1[1] = "/";
	    s_cat(fileout, a__1, i__1, &c__2, (ftnlen)141);
	}
/* .....End of area processing */
    } else if (s_cmp(filein, "batch ", (ftnlen)6, (ftnlen)6) == 0) {
/*  Batch point-to-point */
	*(unsigned char *)careach_1.areach = 'B';
/* jw         file_batch=cmnam()       !  is this "new" Special batch? */
	getarg_(&argctr, file_batch__, (ftnlen)141);
/*  is this "new" Special batch? */
	++argctr;
/* jw */
	if (*(unsigned char *)file_batch__ != ' ') {
	    *(unsigned char *)careach_1.areach = 'S';
	}
/*  YES!!! */
	s_copy(filein, "voacapx.dat", (ftnlen)141, (ftnlen)11);
/* jw         fileout=cmnam() */
	getarg_(&argctr, fileout, (ftnlen)141);
/* jw */
	++argctr;
/* jw */
	if (*(unsigned char *)fileout == ' ') {
	    s_copy(fileout, "voacapb.out", (ftnlen)141, (ftnlen)11);
	}
	nch_out__ = lcount_(fileout, &c__64, (ftnlen)141);
/* jw         call erase@(rundir(1:nch_run)//'\'//fileout(1:nch_out),istat)   !  delete any previous file */
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = lenchar_(fileout, (ftnlen)141), a__2[2] = fileout;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	unlink_(ch__5, &istat, lenchar_(crun_directory__1.rundir, (ftnlen)128)
		 + 1 + lenchar_(fileout, (ftnlen)141));
/* cc         write(*,'('' after erase, istat='',i5)') istat */
/* jw         if(istat.ne.0 .and. iquiet.eq.0) then */
/* jw            call dos_error_message@(istat,message) */
/* TODO insert an error message here. */
/* cc            write(*,'('' istat='',i5,1h=,a)') istat,message */
/* cc            write(*,'('' file='',a)') rundir(1:nch_run)// */
/* cc     +                                '\'//fileout(1:nch_out) */
/* jw         end if */
/* .....end of batch processing */
    } else {
/* jw         fileout=cmnam() */
	getarg_(&argctr, fileout, (ftnlen)141);
/* jw */
	++argctr;
	if (*(unsigned char *)fileout == ' ') {
	    s_copy(fileout, "voacapx.out", (ftnlen)141, (ftnlen)11);
	}
/* jw         call lcase(fileout,20) */
    }
/* jw      append=cmnam()       !  should we append to output file */
    getarg_(&argctr, append, (ftnlen)1);
/* jw */
    ++argctr;
/* jw */
    if (*(unsigned char *)append == 'A') {
	*(unsigned char *)append = 'a';
    }
    *(unsigned char *)clisting_1.listing = *(unsigned char *)careach_1.areach;
    if (*(unsigned char *)clisting_1.listing == 'n') {
	*(unsigned char *)clisting_1.listing = 'N';
    }
    if (*(unsigned char *)clisting_1.listing == 'a') {
	*(unsigned char *)clisting_1.listing = 'A';
    }
    if (*(unsigned char *)filein == ' ' || *(unsigned char *)fileout == ' ') {
	s_stop("Execute with: voacapw filein fileout", (ftnlen)36);
    }
    iabort = 0;
/* jw      call del_abt      !  delete the voacap.abt & voaarea.abt files */
/* ****************************************************** */

/* .....REWIND INPUT LOGICAL UNITS BEFORE EXECUTION: */

/*                THIS IS THE USER-GENERATED INPUT FILE */
L40:
/* cc      write(*,'(''after 40, area='',a)') areach */
    if (*(unsigned char *)careach_1.areach == 'A' || *(unsigned char *)
	    careach_1.areach == 'I') {
/*  get real file name of output */
	o__1.oerr = 1;
	o__1.ounit = files_1.lu5;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 142;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 141, a__2[2] = filein;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	o__1.ofnm = ch__5;
	o__1.orl = 0;
	o__1.osta = "OLD";
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	ios = f_open(&o__1);
	if (ios != 0) {
	    goto L942;
	}
	al__1.aerr = 0;
	al__1.aunit = files_1.lu5;
	f_rew(&al__1);
	io___38.ciunit = files_1.lu5;
	s_rsfe(&io___38);
	do_fio(&c__1, areafile, (ftnlen)141);
	e_rsfe();
	cl__1.cerr = 0;
	cl__1.cunit = files_1.lu5;
	cl__1.csta = 0;
	f_clos(&cl__1);
	nch = lenchar_(fileout, (ftnlen)141);
	nch2 = lenchar_(areafile, (ftnlen)141);
	nch3 = lenchar_(filein, (ftnlen)141);
	i__3 = nch2 - 3;
/* Writing concatenation */
	i__1[0] = 2, a__1[0] = "vg";
	i__1[1] = 1, a__1[1] = filein + (nch3 - 1);
	s_cat(areafile + i__3, a__1, i__1, &c__2, nch2 - i__3);
	i__3 = nch;
	s_copy(fileout + i__3, areafile, nch + nch2 - i__3, nch2);
    } else if (*(unsigned char *)clisting_1.listing == 'B') {
/*  Initialize batch processing */
	switch (read_asc__("VOACAP", (ftnlen)6)) {
	    case 1:  goto L999;
	}
/* read pt-to-pt common from VOACAPW.ASC */
	o__1.oerr = 1;
	o__1.ounit = 38;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 11;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 10, a__2[2] = "voacap.cir";
	s_cat(ch__6, a__2, i__2, &c__3, (ftnlen)139);
	o__1.ofnm = ch__6;
	o__1.orl = 0;
	o__1.osta = "old";
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	i__3 = f_open(&o__1);
	if (i__3 != 0) {
	    goto L999;
	}
	al__1.aerr = 0;
	al__1.aunit = 38;
	f_rew(&al__1);
	i__3 = s_rsfe(&io___42);
	if (i__3 != 0) {
	    goto L999;
	}
	i__3 = do_fio(&c__1, dum, (ftnlen)1);
	if (i__3 != 0) {
	    goto L999;
	}
	i__3 = e_rsfe();
	if (i__3 != 0) {
	    goto L999;
	}
/*  skip 1st record */
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___44);
	    do_fio(&c__1, fileout, lenchar_(fileout, (ftnlen)141));
	    e_wsfe();
	}
	icircuit = 0;
	switch (batch_(&c__38, "VOACAP", filein, &icircuit, (ftnlen)6, (
		ftnlen)141)) {
	    case 1:  goto L999;
	}
    } else if (*(unsigned char *)clisting_1.listing == 'S') {
/*         nch_batch=lcount(file_batch,64) */
/*  New SPECIAL batch */
	o__1.oerr = 1;
	o__1.ounit = 38;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 1 + 
		lenchar_(file_batch__, (ftnlen)141);
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = lenchar_(file_batch__, (ftnlen)141), a__2[2] = file_batch__;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	o__1.ofnm = ch__5;
	o__1.orl = 0;
	o__1.osta = "old";
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	i__3 = f_open(&o__1);
	if (i__3 != 0) {
	    goto L999;
	}
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___46);
	    do_fio(&c__1, fileout, nch_out__);
	    e_wsfe();
	}
	icircuit = 0;
	switch (batch_s__(&c__38, "VOACAP", filein, &icircuit, (ftnlen)6, (
		ftnlen)141)) {
	    case 1:  goto L999;
	}
    }
/* *********************************************************** */
/* cc50    inquire(file=filein,exist=doesit)   !  if file does not exist, quit */
L50:
    nch_in__ = lcount_(filein, &c__64, (ftnlen)141);
/* jw      doesit=fexists@( */
/* jw     +     rundir(1:nch_run)//'\'//filein(1:nch_in), */
/* jw     +     error_code)   !  if file does not exist, quit */
/* cc      write(*,'(''opening file='',a)') filein */
    ioin__1.inerr = 0;
    ioin__1.infilen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 1 + 
	    lenchar_(filein, (ftnlen)141);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = lenchar_(filein, (ftnlen)141), a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    ioin__1.infile = ch__5;
    ioin__1.inex = &doesit;
    ioin__1.inopen = 0;
    ioin__1.innum = 0;
    ioin__1.innamed = 0;
    ioin__1.inname = 0;
    ioin__1.inacc = 0;
    ioin__1.inseq = 0;
    ioin__1.indir = 0;
    ioin__1.infmt = 0;
    ioin__1.inform = 0;
    ioin__1.inunf = 0;
    ioin__1.inrecl = 0;
    ioin__1.innrec = 0;
    ioin__1.inblank = 0;
    f_inqu(&ioin__1);
    if (! doesit) {
	goto L950;
    }
    if (cquiet_1.iquiet == 0) {
	if (s_cmp(filein, "voacapw", (ftnlen)7, (ftnlen)7) == 0) {
	    s_wsfe(&io___48);
	    do_fio(&c__1, "WANTED  ", (ftnlen)8);
	    e_wsfe();
	}
	if (s_cmp(filein, "voacapu", (ftnlen)7, (ftnlen)7) == 0) {
	    s_wsfe(&io___49);
	    do_fio(&c__1, "UNWANTED", (ftnlen)8);
	    e_wsfe();
	}
    }
    antcalc_(filein, clisting_1.listing, (ftnlen)141, (ftnlen)1);
/* *********************************************************** */
    if (cquiet_1.iquiet == 0) {
	if (*(unsigned char *)clisting_1.listing == 'A') {
	    s_wsfe(&io___50);
	    do_fio(&c__1, filein, lenchar_(filein, (ftnlen)141));
	    e_wsfe();
	    s_wsfe(&io___51);
	    do_fio(&c__1, fileout, lenchar_(fileout, (ftnlen)141));
	    e_wsfe();
	    if (cprogress_1.iarea_batch__ != 0) {
		s_copy(alf_fileout__, fileout, (ftnlen)50, (ftnlen)141);
	    }
	} else if (*(unsigned char *)clisting_1.listing == 'I') {
	    s_wsfe(&io___53);
	    do_fio(&c__1, filein, lenchar_(filein, (ftnlen)141));
	    e_wsfe();
	    s_wsfe(&io___54);
	    do_fio(&c__1, fileout, lenchar_(fileout, (ftnlen)141));
	    e_wsfe();
	}
    }
/* *********************************************************** */
/* cc      write(*,'(''listing, areach='',a,1h:,a)') listing,areach */
/* cc      write(*,'(''opening file='',a)') filein */
    o__1.oerr = 1;
    o__1.ounit = files_1.lu5;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 142;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 141, a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    o__1.ofnm = ch__5;
    o__1.orl = 0;
    o__1.osta = "OLD";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    ios = f_open(&o__1);
    if (ios != 0) {
	goto L944;
    }
    al__1.aerr = 0;
    al__1.aunit = files_1.lu5;
    f_rew(&al__1);
    cdistance_1.ndistance = 1;
    if (s_cmp(fileout, "VOACAPD.OUT", (ftnlen)11, (ftnlen)11) == 0 || s_cmp(
	    fileout, "voacapd.out", (ftnlen)11, (ftnlen)11) == 0) {
	cdistance_1.ndistance = 51;
    }
/*  plot vs distance */
    ctime_1.ntime = 0;
    if (s_cmp(fileout, "VOACAPT.OUT", (ftnlen)11, (ftnlen)11) == 0 || s_cmp(
	    fileout, "voacapt.out", (ftnlen)11, (ftnlen)11) == 0) {
	ctime_1.ntime = 1;
    }
/*  plot vs time */
    if (*(unsigned char *)careach_1.areach == 'B' || *(unsigned char *)
	    careach_1.areach == 'S') {
/*  batch, use APPEND */
	o__1.oerr = 0;
	o__1.ounit = files_1.lu6;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 142;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 141, a__2[2] = fileout;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	o__1.ofnm = ch__5;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = "APPEND";
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	s_copy(clisting_1.formfeed, "\\n\\f", (ftnlen)1, (ftnlen)4);
/* TODO I think we no longer need the first '..' as paths are now fully defined */
/* The following branch used to include (fileout(1:2).eq.'..').or. */
    } else if (*(unsigned char *)clisting_1.listing == 'A' || *(unsigned char 
	    *)clisting_1.listing == 'I') {
/*         write(*, '(A)') " *On branch 1" */
/* area inv_area */
	o__1.oerr = 1;
	o__1.ounit = files_1.lu6;
	o__1.ofnmlen = 141;
	o__1.ofnm = fileout;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	ios = f_open(&o__1);
	if (ios != 0) {
	    goto L946;
	}
	*(unsigned char *)clisting_1.formfeed = ' ';
    } else if (*(unsigned char *)append == 'a') {
/*         write(*, '(A)') " *On branch 2" */
	o__1.oerr = 0;
	o__1.ounit = files_1.lu6;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 142;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 141, a__2[2] = fileout;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	o__1.ofnm = ch__5;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = "APPEND";
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	s_copy(clisting_1.formfeed, "\\n\\f", (ftnlen)1, (ftnlen)4);
    } else {
/*         write(*, '(A)') " *On branch 3" */
/* p2p, distance */
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___55);
/* Writing concatenation */
	    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0]
		     = crun_directory__1.rundir;
	    i__2[1] = 1, a__2[1] = "/";
	    i__2[2] = lenchar_(fileout, (ftnlen)141), a__2[2] = fileout;
	    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	    do_fio(&c__1, ch__5, lenchar_(crun_directory__1.rundir, (ftnlen)
		    128) + 1 + lenchar_(fileout, (ftnlen)141));
	    e_wsfe();
	}
	o__1.oerr = 1;
	o__1.ounit = files_1.lu6;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 142;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 141, a__2[2] = fileout;
	s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
	o__1.ofnm = ch__5;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	ios = f_open(&o__1);
	if (ios != 0) {
	    goto L948;
	}
	*(unsigned char *)clisting_1.formfeed = ' ';
    }
/* cc      write(*,'('' opening LU15/scratch'')') */
/* ccc      open(LU15,status='scratch') */
    o__1.oerr = 1;
    o__1.ounit = files_1.lu15;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 13;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu15_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    o__1.ofnm = ch__7;
    o__1.orl = 0;
    o__1.osta = 0;
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    ios = f_open(&o__1);
    if (ios != 0) {
	goto L960;
    }
/* cc      write(*,'('' opening LU35/scratch'')') */
/* ccc      open(LU35,status='scratch') */
    o__1.oerr = 1;
    o__1.ounit = files_1.lu35;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 13;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu35_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    o__1.ofnm = ch__7;
    o__1.orl = 0;
    o__1.osta = 0;
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    ios = f_open(&o__1);
    if (ios != 0) {
	goto L962;
    }
    al__1.aerr = 0;
    al__1.aunit = files_1.lu15;
    f_rew(&al__1);
    al__1.aerr = 0;
    al__1.aunit = files_1.lu35;
    f_rew(&al__1);
/* *********************************************************** */
    if (cdistance_1.ndistance > 1) {
/* Do the distance calcs. */
	o__1.oerr = 0;
	o__1.ounit = 48;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 12;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapd.idx";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	o__1.ofnm = ch__8;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 48;
	f_rew(&al__1);
/* jw         call erase@(rundir(1:nch_run)//'\VOACAPD.DST',istat) */
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapd.dst";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	unlink_(ch__8, &istat, lenchar_(crun_directory__1.rundir, (ftnlen)128)
		 + 12);
	o__1.oerr = 0;
	o__1.ounit = 49;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 12;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapd.dst";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	o__1.ofnm = ch__8;
	o__1.orl = 108;
	o__1.osta = 0;
	o__1.oacc = "direct";
	o__1.ofm = "unformatted";
	o__1.oblnk = 0;
	f_open(&o__1);
    }
    if (ctime_1.ntime != 0) {
	o__1.oerr = 0;
	o__1.ounit = 48;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 12;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapt.idx";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	o__1.ofnm = ch__8;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = 0;
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 48;
	f_rew(&al__1);
/* jw         call erase@(rundir(1:nch_run)//'\VOACAPT.DST',istat) */
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapt.dst";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	unlink_(ch__8, &istat, lenchar_(crun_directory__1.rundir, (ftnlen)128)
		 + 12);
	o__1.oerr = 0;
	o__1.ounit = 49;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 12;
/* Writing concatenation */
	i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
		crun_directory__1.rundir;
	i__2[1] = 1, a__2[1] = "/";
	i__2[2] = 11, a__2[2] = "voacapt.dst";
	s_cat(ch__8, a__2, i__2, &c__3, (ftnlen)140);
	o__1.ofnm = ch__8;
	o__1.orl = 96;
	o__1.osta = 0;
	o__1.oacc = "direct";
	o__1.ofm = "unformatted";
	o__1.oblnk = 0;
	f_open(&o__1);
    }
/* *********************************************************** */
/* VERSN */
/* *********************************************************** */
    o__1.oerr = 1;
    o__1.ounit = 21;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 21;
/* Writing concatenation */
    i__5[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__4[0] = 
	    crun_directory__1.rootdir;
    i__5[1] = 1, a__4[1] = "/";
    i__5[2] = 8, a__4[2] = "database";
    i__5[3] = 1, a__4[3] = "/";
    i__5[4] = 8, a__4[4] = "version.";
    i__5[5] = 3, a__4[5] = "w32";
    s_cat(ch__4, a__4, i__5, &c__6, (ftnlen)149);
    o__1.ofnm = ch__4;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    ios = f_open(&o__1);
    if (ios != 0) {
	goto L964;
    }
    al__1.aerr = 0;
    al__1.aunit = 21;
    f_rew(&al__1);
    s_rsfe(&io___56);
    do_fio(&c__1, cversn_1.versn, (ftnlen)8);
    e_rsfe();
/* .....Modify the VERSN string if we have a user defined mode. */
    if (lenchar_(absorption_mode__, (ftnlen)1) > 0) {
	*(unsigned char *)&cversn_1.versn[7] = *(unsigned char *)
		absorption_mode__;
    }
    cl__1.cerr = 0;
    cl__1.cunit = 21;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* cc      write(*,'('' version='',a)') VERSN */
/* **************************************************************** */
    set_magnetic_pole__();
/* **************************************************************** */
/*  get the location of the geomagnetic north pole */
    iabort = 1;
    if (cdistance_1.ndistance > 1 || ctime_1.ntime != 0) {
	switch (hfmufs2_(fileout, (ftnlen)141)) {
	    case 1:  goto L950;
	}
/*  distance or time calculations */
    } else {
	switch (hfmufs_(fileout, (ftnlen)141)) {
	    case 1:  goto L950;
	}
/*  normal */
    }
    iabort = 0;
/*  was not aborted */
    if (c_s_to_i__1.i_s_to_i__ != 0) {
	cl__1.cerr = 0;
	cl__1.cunit = 18;
	cl__1.csta = 0;
	f_clos(&cl__1);
    }
/*  close special S/I output file */
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu15;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu35;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu5;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu6;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* ********************************************************************* */
/*          do we need to PLOT the results? */
/* ********************************************************************* */
/* jw      if((listing.eq.'A' .or. listing.eq.'I') .and. */
/* jw     +    (area_meth.eq.'p'.or.area_meth.eq.'s'))then */
/* jw         if(iquiet.eq.0) write(*,'('' Plotting:'',a)') fileout */
/* jw         nchf=lcount(fileout,64) */
/* jw         PROGRAM=rundir(1:nch_run-3)// */
/* jw     +             'bin_win\worldwin.exe '// */
/* jw     +       rundir(1:nch_run)//' '//fileout(4:11)//' '// */
/* jw     +       fileout(13:nchf)//' '// */
/* jw     +              area_meth */
/* jw         nch=lcount(PROGRAM,300) */
/* jw         call gh_exec(PROGRAM,nch,1)   !  execute and wait for WORLDWIN.EXE */
/* jw      end if */
/* ************************************************************** */
/* The following section has been modified from the original to */
/* permit longer file extensions to be used (e.g. 'da12') */
/* ************************************************************** */
    if (*(unsigned char *)clisting_1.listing == 'A' || *(unsigned char *)
	    clisting_1.listing == 'I') {
/* area coverage, are there more files to process */
	*(unsigned char *)ich = *(unsigned char *)&filein[nch3 - 1];
	++filenumctr;
	if (filenumctr == 26) {
	    goto L950;
	} else {
/*  process next file in order */
	    if (filenumctr <= 9) {
		s_wsfi(&io___58);
		do_fio(&c__1, "voaareax.da", (ftnlen)11);
		do_fio(&c__1, (char *)&filenumctr, (ftnlen)sizeof(integer));
		e_wsfi();
		s_wsfi(&io___59);
		do_fio(&c__1, fileout, i_indx(fileout, ".vg", (ftnlen)141, (
			ftnlen)3) + 2);
		do_fio(&c__1, (char *)&filenumctr, (ftnlen)sizeof(integer));
		e_wsfi();
	    } else {
		s_wsfi(&io___60);
		do_fio(&c__1, "voaareax.da", (ftnlen)11);
		do_fio(&c__1, (char *)&filenumctr, (ftnlen)sizeof(integer));
		e_wsfi();
		s_wsfi(&io___61);
		do_fio(&c__1, fileout, i_indx(fileout, ".vg", (ftnlen)141, (
			ftnlen)3) + 2);
		do_fio(&c__1, (char *)&filenumctr, (ftnlen)sizeof(integer));
		e_wsfi();
	    }
	    s_copy(filein, filein, (ftnlen)141, lenchar_(filein, (ftnlen)141))
		    ;
	    s_copy(fileout, fileout, (ftnlen)141, lenchar_(fileout, (ftnlen)
		    141));
	    goto L50;
/*  calculate another area file */
	}
    } else if (*(unsigned char *)clisting_1.listing == 'B') {
/* Batch point-to-point, next circuit */
	switch (batch_(&c__38, "VOACAP", filein, &icircuit, (ftnlen)6, (
		ftnlen)141)) {
	    case 1:  goto L999;
	}
	goto L50;
/*  process next batch circuit */
    } else if (*(unsigned char *)clisting_1.listing == 'S') {
/* New Batch point-to-point, next circuit */
	switch (batch_s__(&c__38, "VOACAP", filein, &icircuit, (ftnlen)6, (
		ftnlen)141)) {
	    case 1:  goto L999;
	}
	goto L50;
/*  process next batch circuit */
    } else {
    }
/* *********************************************************************** */
    if (s_cmp(filein, "voacapwx.dat", (ftnlen)12, (ftnlen)12) == 0 || s_cmp(
	    filein, "voacapwg.dat", (ftnlen)12, (ftnlen)12) == 0) {
/*  need to process UNWANTED */
	*(unsigned char *)&filein[6] = 'u';
	*(unsigned char *)&fileout[6] = 'u';
	goto L50;
    }
/* *********************************************************************** */
    goto L950;
/* *********************************************************************** */
/* *****voaarea.cir batch area coverage file not found */
L920:
    s_wsfe(&io___62);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 141, a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    do_fio(&c__1, ch__5, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    142);
    e_wsfe();
    s_wsfe(&io___63);
    e_wsfe();
    s_wsfe(&io___64);
    e_wsfe();
    exit_(&c__1);
/* *****This error is no longer called */
/* Exit if we can't find the right file. */
/* L940: */
    s_wsfe(&io___65);
    e_wsfe();
    s_wsfe(&io___66);
    do_fio(&c__1, (char *)&c__941, (ftnlen)sizeof(integer));
    e_wsfe();
    exit_(&c__1);
/* *****itshfbc directory not found */
L941:
    s_wsfe(&io___67);
    do_fio(&c__1, crun_directory__1.rootdir, lenchar_(
	    crun_directory__1.rootdir, (ftnlen)128));
    e_wsfe();
    s_wsfe(&io___68);
    e_wsfe();
    s_wsfe(&io___69);
    e_wsfe();
    s_wsfe(&io___70);
    e_wsfe();
    exit_(&c__1);
/* *****P2P prediction input file not found */
/* Exit if we can't find the right file. */
L942:
    s_wsfe(&io___71);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 141, a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    do_fio(&c__1, ch__5, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    142);
    e_wsfe();
    s_wsfe(&io___72);
    e_wsfe();
    s_wsfe(&io___73);
    e_wsfe();
/*      call exit(1) ! Exit if we can't find the right file. */
    goto L950;
/* *****Area prediction input file not found */
/* L943: */
    s_wsfe(&io___74);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 141, a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    do_fio(&c__1, ch__5, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    142);
    e_wsfe();
    s_wsfe(&io___75);
    e_wsfe();
    s_wsfe(&io___76);
    e_wsfe();
    exit_(&c__1);
/* *****Missing or unreadable area data input file */
/* Exit if we can't find the right file. */
L944:
    s_wsfe(&io___77);
    do_fio(&c__1, filein, (ftnlen)141);
    e_wsfe();
    s_wsfe(&io___78);
    e_wsfe();
    s_wsfe(&io___79);
    e_wsfe();
    exit_(&c__1);
/* *****Missing or unreadable area data input file */
/* Exit if we can't find the right file. */
/* L945: */
    s_wsfe(&io___80);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 141, a__2[2] = filein;
    s_cat(ch__5, a__2, i__2, &c__3, (ftnlen)270);
    do_fio(&c__1, ch__5, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    142);
    e_wsfe();
    s_wsfe(&io___81);
    e_wsfe();
    s_wsfe(&io___82);
    e_wsfe();
    exit_(&c__1);
/* *****Error opening output file */
/* Exit if we can't find the right file. */
L946:
    s_wsfe(&io___83);
    do_fio(&c__1, fileout, (ftnlen)141);
    e_wsfe();
    s_wsfe(&io___84);
    e_wsfe();
    s_wsfe(&io___85);
    e_wsfe();
    s_wsfi(&io___87);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
    e_wsfi();
    nch = lenchar_(ci, (ftnlen)5);
    s_copy(ci, ci + (nch - 1), (ftnlen)5, 5 - (nch - 1));
    s_wsfe(&io___88);
    do_fio(&c__1, ci, lenchar_(ci, (ftnlen)5));
    e_wsfe();
    exit_(&c__1);
/* *****itshfbc directory not found */
/* Exit if we can't find the right file. */
L947:
    s_wsfe(&io___89);
    do_fio(&c__1, crun_directory__1.rundir, lenchar_(crun_directory__1.rundir,
	     (ftnlen)128));
    e_wsfe();
    s_wsfe(&io___90);
    e_wsfe();
    exit_(&c__1);
/* *****Error opening output file */
/* Exit if we can't find the run directory. */
L948:
    s_wsfe(&io___91);
    do_fio(&c__1, fileout, (ftnlen)141);
    e_wsfe();
    s_wsfe(&io___92);
    e_wsfe();
    s_wsfe(&io___93);
    e_wsfe();
    s_wsfi(&io___94);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
    e_wsfi();
    nch = lenchar_(ci, (ftnlen)5);
    s_copy(ci, ci + (nch - 1), (ftnlen)5, 5 - (nch - 1));
    s_wsfe(&io___95);
    do_fio(&c__1, ci, lenchar_(ci, (ftnlen)5));
    e_wsfe();
    exit_(&c__1);
/* ****Error opening the scratch file */
/* Exit if we can't find the right file. */
L960:
    s_wsfe(&io___96);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu15_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    do_fio(&c__1, ch__7, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 13)
	    ;
    e_wsfe();
    s_wsfe(&io___97);
    e_wsfe();
    s_wsfe(&io___98);
    e_wsfe();
    s_wsfi(&io___99);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
    e_wsfi();
    nch = lenchar_(ci, (ftnlen)5);
    s_copy(ci, ci + (nch - 1), (ftnlen)5, 5 - (nch - 1));
    s_wsfe(&io___100);
    do_fio(&c__1, ci, lenchar_(ci, (ftnlen)5));
    e_wsfe();
    exit_(&c__1);
/* ****Error opening the scratch file */
/* Exit if we can't find the right file. */
L962:
    s_wsfe(&io___101);
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu35_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    do_fio(&c__1, ch__7, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 13)
	    ;
    e_wsfe();
    s_wsfe(&io___102);
    e_wsfe();
    s_wsfe(&io___103);
    e_wsfe();
    s_wsfi(&io___104);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
    e_wsfi();
    nch = lenchar_(ci, (ftnlen)5);
    s_copy(ci, ci + (nch - 1), (ftnlen)5, 5 - (nch - 1));
    s_wsfe(&io___105);
    do_fio(&c__1, ci, lenchar_(ci, (ftnlen)5));
    e_wsfe();
    exit_(&c__1);
/* ****Error opening the vesion file */
/* Exit if we can't find the right file. */
L964:
    s_wsfe(&io___106);
/* Writing concatenation */
    i__5[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__4[0] = 
	    crun_directory__1.rootdir;
    i__5[1] = 1, a__4[1] = "/";
    i__5[2] = 8, a__4[2] = "database";
    i__5[3] = 1, a__4[3] = "/";
    i__5[4] = 8, a__4[4] = "version.";
    i__5[5] = 3, a__4[5] = "w32";
    s_cat(ch__4, a__4, i__5, &c__6, (ftnlen)149);
    do_fio(&c__1, ch__4, lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 
	    21);
    e_wsfe();
    s_wsfe(&io___107);
    e_wsfe();
    s_wsfe(&io___108);
    e_wsfe();
    s_wsfi(&io___109);
    do_fio(&c__1, (char *)&ios, (ftnlen)sizeof(integer));
    e_wsfi();
    nch = lenchar_(ci, (ftnlen)5);
    s_copy(ci, ci + (nch - 1), (ftnlen)5, 5 - (nch - 1));
    s_wsfe(&io___110);
    do_fio(&c__1, ci, lenchar_(ci, (ftnlen)5));
    e_wsfe();
    exit_(&c__1);
/* ****************************************************************** */
/* Exit if we can't find the right file. */
L950:
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu15;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu35;
    cl__1.csta = 0;
    f_clos(&cl__1);
    if (ccancel_batch__1.icancel_batch__ != 0) {
	goto L999;
    }
    if (iabort != 0) {
	goto L999;
    }
    if (cprogress_1.iarea_batch__ == 0) {
	goto L999;
    }
/*  not area coverage batch run */
    i__3 = s_rsfe(&io___111);
    if (i__3 != 0) {
	goto L999;
    }
    i__3 = do_fio(&c__1, filein, (ftnlen)141);
    if (i__3 != 0) {
	goto L999;
    }
    i__3 = e_rsfe();
    if (i__3 != 0) {
	goto L999;
    }
    ++cprogress_1.iarea_batch__;
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___112);
	do_fio(&c__1, (char *)&cprogress_1.iarea_batch__, (ftnlen)sizeof(
		integer));
	do_fio(&c__1, (char *)&narea_batch__, (ftnlen)sizeof(integer));
	do_fio(&c__1, filein, (ftnlen)141);
	e_wsfe();
    }
    s_wsfi(&io___113);
    do_fio(&c__1, (char *)&cprogress_1.iarea_batch__, (ftnlen)sizeof(integer))
	    ;
    e_wsfi();
    s_wsfi(&io___114);
    do_fio(&c__1, (char *)&cprogress_1.iarea_batch__, (ftnlen)sizeof(integer))
	    ;
    e_wsfi();
    s_copy(fileout, "voaareax", (ftnlen)141, (ftnlen)8);
/* cc         write(*,'(''BEFORE areamap, filein='',a)') filein */
/* cc         write(*,'(''areach='',a)') areach */
    areamap_(careach_1.areach, filein, fileout, area_meth__, (ftnlen)1, (
	    ftnlen)141, (ftnlen)141, (ftnlen)1);
/* cc         areach=area */
    s_copy(filein, "voaareax.da1", (ftnlen)141, (ftnlen)12);
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.areadir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.areadir;
    i__1[1] = 1, a__1[1] = "/";
    s_cat(fileout, a__1, i__1, &c__2, (ftnlen)141);
    if (*(unsigned char *)careach_1.areach == 'I') {
/* Writing concatenation */
	i__1[0] = lenchar_(crun_directory__1.areainv, (ftnlen)128), a__1[0] = 
		crun_directory__1.areainv;
	i__1[1] = 1, a__1[1] = "/";
	s_cat(fileout, a__1, i__1, &c__2, (ftnlen)141);
    }
    goto L40;
/*  begin next area calculation */
L999:
    if (cprogress_1.iarea_batch__ != 0) {
/*  batch area finish */
	idone = cprogress_1.iarea_batch__;
/*  number of files done */
	if (iabort != 0 || ccancel_batch__1.icancel_batch__ != 0) {
	    if (cquiet_1.iquiet == 0) {
		s_wsfe(&io___116);
		e_wsfe();
	    }
	    --idone;
/*  current one was not done */
	}
	iprocess_ctrl__ = 0;
/* jw         call window_update@(iprocess_ctrl)    !  remove process message */
/* jw         call seconds_since_1980@(end_time)    !  use to calc time */
/* jw         elapsed=end_time-start_time */
/* jw         if(iquiet.eq.0) write(*,997) idone,elapsed/60. */
/* L997: */
    }
    if (*(unsigned char *)clisting_1.listing != 'B' && 
	    cprogress_1.iarea_batch__ == 0) {
/* jw         if(ierase.ne.0) call destroy_window(window_handle) */
/* don't destroy BATCH output */
    } else {
	if (iabort != 0) {
	    s_wsfe(&io___118);
	    e_wsfe();
	}
    }
/* ****************************************************************** */
/*         close and delete temporary files */
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu15;
    cl__1.csta = 0;
    f_clos(&cl__1);
    cl__1.cerr = 0;
    cl__1.cunit = files_1.lu35;
    cl__1.csta = 0;
    f_clos(&cl__1);
/* jw      call erase@(rundir(1:nch_run)//'\'//'LU15_VOA.TMP',istat) */
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu15_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    unlink_(ch__7, &istat, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    13);
/* jw      call erase@(rundir(1:nch_run)//'\'//'LU35_VOA.TMP',istat) */
/* jw */
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__2[1] = "/";
    i__2[2] = 12, a__2[2] = "lu35_voa.tmp";
    s_cat(ch__7, a__2, i__2, &c__3, (ftnlen)141);
    unlink_(ch__7, &istat, lenchar_(crun_directory__1.rundir, (ftnlen)128) + 
	    13);
/* jw      call underflow_count@(count_underflow)  !  see if any underflows occured */
/* cc      write(*,'(''underflow='',i8)') count_underflow */
/* jw */
    return 0;
} /* MAIN__ */


/* -------------------------------------------------------------- */
/* ###set_magnetic_pole.for */
/* Subroutine */ int set_magnetic_pole__(void)
{
    /* Initialized data */

    static integer lu = 21;

    /* System generated locals */
    address a__1[3], a__2[4];
    integer i__1, i__2[3], i__3[4];
    char ch__1[143], ch__2[151];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer f_open(olist *), f_rew(alist *), s_rsle(cilist *), do_lio(integer 
	    *, integer *, char *, ftnlen), e_rsle(void), f_clos(cllist *);

    /* Local variables */
    static real glat, glon;
    extern integer lcount_(char *, integer *, ftnlen), lenchar_(char *, 
	    ftnlen);
    static integer nch_run__;

    /* Fortran I/O blocks */
    static cilist io___121 = { 1, 0, 0, 0, 0 };
    static cilist io___124 = { 1, 0, 0, 0, 0 };


/*         This sets the location of the geomagnetic north pole */
/*         The default is (78.5N, 69.0W) = (78.5, -69.0) */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/*      common /crun_directory/ rundir */
/*         character rundir*50 */
/*  magnetic north pole */
    nch_run__ = lcount_(crun_directory__1.rundir, &c__50, (ftnlen)128);
/* *********************************************************** */
/*          read the user values from ..\run\north_pole.txt */
    o__1.oerr = 1;
    o__1.ounit = lu;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 15;
/* Writing concatenation */
    i__2[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__2[1] = 1, a__1[1] = "/";
    i__2[2] = 14, a__1[2] = "north_pole.txt";
    s_cat(ch__1, a__1, i__2, &c__3, (ftnlen)143);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L200;
    }
    al__1.aerr = 0;
    al__1.aunit = lu;
    f_rew(&al__1);
    io___121.ciunit = lu;
    i__1 = s_rsle(&io___121);
    if (i__1 != 0) {
	goto L150;
    }
    i__1 = do_lio(&c__4, &c__1, (char *)&glat, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L150;
    }
    i__1 = do_lio(&c__4, &c__1, (char *)&glon, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L150;
    }
    i__1 = e_rsle();
    if (i__1 != 0) {
	goto L150;
    }
    cl__1.cerr = 0;
    cl__1.cunit = lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
    if (glat < 60.f || glat > 90.f) {
	goto L200;
    }
/*  bad values of latitude */
    if (glon < -180.f || glon > 180.f) {
	goto L200;
    }
/*  bad values of longitude */
    goto L500;
/* *********************************************************** */
/*  use these values */
L150:
    cl__1.cerr = 0;
    cl__1.cunit = lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
/*          if user values do not exist, */
/*          read the default values from ..\database\north_pole.txt */
L200:
    o__1.oerr = 1;
    o__1.ounit = lu;
    o__1.ofnmlen = lenchar_(crun_directory__1.rootdir, (ftnlen)128) + 23;
/* Writing concatenation */
    i__3[0] = lenchar_(crun_directory__1.rootdir, (ftnlen)128), a__2[0] = 
	    crun_directory__1.rootdir;
    i__3[1] = 8, a__2[1] = "database";
    i__3[2] = 1, a__2[2] = "/";
    i__3[3] = 14, a__2[3] = "north_pole.txt";
    s_cat(ch__2, a__2, i__3, &c__4, (ftnlen)151);
    o__1.ofnm = ch__2;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__1 = f_open(&o__1);
    if (i__1 != 0) {
	goto L300;
    }
    al__1.aerr = 0;
    al__1.aunit = lu;
    f_rew(&al__1);
    io___124.ciunit = lu;
    i__1 = s_rsle(&io___124);
    if (i__1 != 0) {
	goto L250;
    }
    i__1 = do_lio(&c__4, &c__1, (char *)&glat, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L250;
    }
    i__1 = do_lio(&c__4, &c__1, (char *)&glon, (ftnlen)sizeof(real));
    if (i__1 != 0) {
	goto L250;
    }
    i__1 = e_rsle();
    if (i__1 != 0) {
	goto L250;
    }
    cl__1.cerr = 0;
    cl__1.cunit = lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
    if (glat < 60.f || glat > 90.f) {
	goto L300;
    }
/*  bad values of latitude */
    if (glon < -180.f || glon > 180.f) {
	goto L300;
    }
/*  bad values of longitude */
    goto L500;
/* *********************************************************** */
/*  use these values */
L250:
    cl__1.cerr = 0;
    cl__1.cunit = lu;
    cl__1.csta = 0;
    f_clos(&cl__1);
L300:
    glat = 78.5f;
/*  set default values if data files do not exist */
    glon = -69.f;
L500:
    cnorth_pole__1.g_magnetic_lat__ = glat;
    cnorth_pole__1.g_magnetic_lon__ = glon;
/* cc      open(lu,file=rundir(1:nch_run)//'\pole.txt') */
/* cc      write(lu,1) g_magnetic_lat,g_magnetic_lon */
/* cc1     format('Magnetic North =',2f10.3) */
/* cc      close(lu) */
    return 0;
} /* set_magnetic_pole__ */

/* ---------------------------------------------------------------------- */
/* ---------------------------------------------------------------------- */
/* Subroutine */ int print_help__(void)
{
    /* Builtin functions */
    integer s_wsle(cilist *), do_lio(integer *, integer *, char *, ftnlen), 
	    e_wsle(void);

    /* Fortran I/O blocks */
    static cilist io___125 = { 0, 6, 0, 0, 0 };
    static cilist io___126 = { 0, 6, 0, 0, 0 };
    static cilist io___127 = { 0, 6, 0, 0, 0 };
    static cilist io___128 = { 0, 6, 0, 0, 0 };
    static cilist io___129 = { 0, 6, 0, 0, 0 };
    static cilist io___130 = { 0, 6, 0, 0, 0 };
    static cilist io___131 = { 0, 6, 0, 0, 0 };


    s_wsle(&io___125);
    do_lio(&c__9, &c__1, " Usage:", (ftnlen)7);
    e_wsle();
    s_wsle(&io___126);
    do_lio(&c__9, &c__1, " voacapl [-s] voacap_directory [inputfile]", (
	    ftnlen)42);
    e_wsle();
    s_wsle(&io___127);
    do_lio(&c__9, &c__1, " voacapl [-s] voacap_directory [inputfile outputfi"
	    "le]", (ftnlen)53);
    e_wsle();
    s_wsle(&io___128);
    do_lio(&c__9, &c__1, " voacapl [-s] voacap_directory area calc [areafile]"
	    , (ftnlen)51);
    e_wsle();
    s_wsle(&io___129);
    do_lio(&c__9, &c__1, " voacapl [-s] voacap_directory batch", (ftnlen)36);
    e_wsle();
    s_wsle(&io___130);
    do_lio(&c__9, &c__1, " voacapl -v (prints the version number)", (ftnlen)
	    39);
    e_wsle();
    s_wsle(&io___131);
    do_lio(&c__9, &c__1, " voacapl -h (prints this help message)", (ftnlen)38)
	    ;
    e_wsle();
    return 0;
} /* print_help__ */

/* Main program alias */ int voacapw_ () { MAIN__ (); return 0; }
