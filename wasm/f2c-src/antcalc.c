/* ./voacapw/antcalc.f -- translated by f2c (version 20200916).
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
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    real freqdesign;
} designfreq_;

#define designfreq_1 designfreq_

struct {
    real parm[20], z6, umax, vmax, giso;
    integer modegain;
    real gainmax[6]	/* was [3][2] */, gainmaxb[30];
    char antnam[20];
} ccirparm_;

#define ccirparm_1 ccirparm_

struct {
    char antname[20];
} antnamec_;

#define antnamec_1 antnamec_

struct {
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[54600]	/* was [30][91][20] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    shortint iarray360[65520]	/* was [360][91][2] */;
} careaant_;

#define careaant_1 careaant_

/* Table of constant values */

static integer c__3 = 3;
static integer c__1 = 1;
static integer c__11 = 11;
static integer c__2 = 2;
static integer c__37 = 37;
static real c_b120 = -999.f;
static real c_b126 = 0.f;
static integer c__91 = 91;
static integer c__30 = 30;
static real c_b149 = 30.f;

/* Subroutine */ int antcalc_(char *filename, char *method, ftnlen 
	filename_len, ftnlen method_len)
{
    /* Initialized data */

    static char xmtrecv[8*2] = "TRANSMIT" "RECEIVE ";
    static real tlat = 0.f;
    static real tlon = 0.f;
    static real rlat = 0.f;
    static real rlon = 0.f;

    /* Format strings */
    static char fmt_1[] = "(10x,f5.2,a1,3(f9.2,a1),2x,a)";
    static char fmt_2[] = "(30x,f7.2,a1,f10.2,a1,2x,a)";
    static char fmt_3[] = "(10x,4i5,f10.3,1x,a21,1x,f5.1,f10.4)";
    static char fmt_118[] = "(4x,\002    \002,a8,\002=\002,a10,\002[\002,a"
	    "21,\002]\002,\002=\002,a,\002  beam=\002,f6.1)";
    static char fmt_119[] = "(2f5.0,2f7.2,2f10.5)";
    static char fmt_94[] = "(2f5.0,2f7.2,2f10.5)";
    static char fmt_96[] = "(i2,f6.2,(t10,10f7.3))";
    static char fmt_101[] = "(1x,a8,\002=\002,a10,\002[\002,a21,\002]\002"
	    ",\002=\002,a10,\002  beam=\002,f6.1,\002  az=\002,f6.1)";
    static char fmt_901[] = "(\002 In ANTCALC, could not OPEN file=\002,a)";
    static char fmt_911[] = "(\002 You cannot have an ANTENNA card after EXE"
	    "CUTE.\002,\002 The software does not allow that.\002)";

    /* System generated locals */
    address a__1[3], a__2[2];
    integer i__1[3], i__2, i__3[2], i__4;
    char ch__1[149], ch__2[139], ch__3[80];
    olist o__1;
    cllist cl__1;
    alist al__1;

    /* Builtin functions */
    integer s_wsfe(cilist *);
    /* Subroutine */ int s_cat(char *, char **, integer *, integer *, ftnlen);
    integer do_fio(integer *, char *, ftnlen), e_wsfe(void), f_open(olist *), 
	    f_rew(alist *), s_rsfe(cilist *), e_rsfe(void), s_cmp(char *, 
	    char *, ftnlen, ftnlen), s_rsfi(icilist *), e_rsfi(void), s_wsfi(
	    icilist *), e_wsfi(void), i_nint(real *), s_rdue(cilist *), 
	    do_uio(integer *, char *, ftnlen), e_rdue(void), f_clos(cllist *);
    /* Subroutine */ int s_stop(char *, ftnlen);

    /* Local variables */
    extern /* Subroutine */ int antinit2_(void);
    static real areagain[91];
    static char antfile40[40];
    static real freqarea[11];
    extern /* Subroutine */ int antmodel_(integer *, real *, char *, ftnlen);
    static real antgains[2730]	/* was [30][91] */;
    extern /* Subroutine */ int mufesgan_(integer *, integer *, real *, real *
	    , real *, real *, real *, real *, real *, real *, real *, real *, 
	    real *);
    static integer iexecute;
    extern /* Subroutine */ int mufesint_(integer *, real *, real *, real *, 
	    real *, real *, real *, real *);
    static real g;
    static integer i__, j;
    static real beam_main__, g1, g2, fe;
    static integer if__;
    static real fs, efficiency[30], eff;
    static char alf[80];
    static real and, anh, anl, aex[4];
    static integer kas, idx, itr;
    static real eff1, eff2, design_freq__;
    static char description[70];
    static real asig, zdgc, aeps, elev;
    static char path[1];
    static integer jant;
    static real freq;
    static integer indx;
    static real ztaz[2], delev, rgain, fract;
    static integer ielev, ifreq, iazim;
    extern /* Subroutine */ int dazel0_(real *, real *, real *, real *, real *
	    , real *);
    static real gains1[91], gains2[91];
    static integer ifreq2, iazim2;
    extern /* Subroutine */ int antcal_(real *, real *, real *, real *), 
	    harris_(integer *, char *, char *, integer *, char *, real *, 
	    real *, real *, real *, ftnlen, ftnlen, ftnlen), invcon_(integer *
	    , real *, real *, real *);
    static char rlatns[1], tlatns[1], rlonew[1], tlonew[1];
    extern integer lenchar_(char *, ftnlen);
    extern /* Subroutine */ int readant_(integer *, char *, char *, ftnlen, 
	    ftnlen);
    static char antfile[21], fileant[10];
    extern /* Subroutine */ int iongain_(integer *, real *, real *, real *, 
	    real *, real *, real *, real *, real *, real *, real *, real *);
    static real offazim;
    static integer minfreq;
    extern /* Subroutine */ int antsave_(integer *, integer *, real *, real *,
	     real *);
    static integer maxfreq;
    static char methodx[1];
    extern /* Subroutine */ int ioninit_(integer *, real *, real *, real *, 
	    real *, real *, real *, real *);
    static real azimuth;
    static char anttype[10];

    /* Fortran I/O blocks */
    static cilist io___12 = { 0, 6, 0, "(' Opening input file:  ',a)", 0 };
    static cilist io___14 = { 0, 21, 1, "(a)", 0 };
    static icilist io___16 = { 0, alf, 0, "(11x,11f6.3)", 80, 1 };
    static icilist io___17 = { 0, alf, 0, "(10x,11f5.2)", 80, 1 };
    static icilist io___18 = { 0, alf, 0, "(10x,10f7.3)", 80, 1 };
    static cilist io___19 = { 0, 21, 1, "(a)", 0 };
    static icilist io___20 = { 0, alf, 0, fmt_1, 80, 1 };
    static icilist io___26 = { 0, alf, 0, "(11x,11f6.3)", 80, 1 };
    static icilist io___27 = { 0, alf, 0, "(10x,11f5.2)", 80, 1 };
    static icilist io___28 = { 0, alf, 0, "(10x,10f7.3)", 80, 1 };
    static icilist io___29 = { 0, alf, 0, fmt_2, 80, 1 };
    static icilist io___30 = { 0, alf, 0, fmt_2, 80, 1 };
    static icilist io___33 = { 0, alf, 0, fmt_3, 80, 1 };
    static icilist io___43 = { 0, fileant, 0, "(4hgain,i2.2,4h.dat)", 10, 1 };
    static cilist io___50 = { 0, 6, 0, fmt_118, 0 };
    static cilist io___51 = { 0, 22, 0, "(a)", 0 };
    static cilist io___52 = { 0, 22, 0, fmt_119, 0 };
    static cilist io___59 = { 0, 13, 0, 0, 0 };
    static cilist io___61 = { 0, 14, 0, 0, 0 };
    static cilist io___65 = { 0, 14, 0, 0, 0 };
    static cilist io___80 = { 0, 13, 0, 0, 0 };
    static cilist io___81 = { 0, 13, 0, 0, 0 };
    static cilist io___85 = { 0, 14, 0, 0, 0 };
    static cilist io___88 = { 0, 22, 0, "(a)", 0 };
    static cilist io___89 = { 0, 22, 0, fmt_94, 0 };
    static cilist io___90 = { 0, 22, 0, fmt_96, 0 };
    static cilist io___91 = { 0, 6, 0, fmt_101, 0 };
    static cilist io___92 = { 0, 6, 0, fmt_901, 0 };
    static cilist io___93 = { 0, 6, 0, fmt_911, 0 };


/* **************************************************************** */
/*          Execute with: */
/*             antcalc filename method */
/*          where: */
/*                filename = propagation input data file to process */
/*                           (e.g. voacapx.dat) */
/*                method   = a = area coverage method */
/*                         = i = inverse area */
/*                         =   = point-to-point method */
/* **************************************************************** */
/* ---- converted from module voacapl_defs ---- */
/* ---- converted from module crun_directory ---- */
/* jw      common /crun_directory/ rundir */
/* jw         character rundir*50 */
/* **************************************************************** */
/* **************************************************************** */
/* **************************************************************** */
/* cc      data antgains/2730*0./ */
/* cc      data efficiency/30*0./ */
/* **************************************************************** */
    iexecute = 0;
/*                        !  as this WILL NOT work. */
/*  make sure antennas are not changed after an EXECUTE card */
    for (i__ = 1; i__ <= 30; ++i__) {
	efficiency[i__ - 1] = 0.f;
	for (j = 1; j <= 91; ++j) {
/* L400: */
	    antgains[i__ + j * 30 - 31] = 0.f;
	}
    }
/* **************************************************************** */
/* cc      if(method.eq.'A') method='a' */
    *(unsigned char *)methodx = *(unsigned char *)method;
    if (*(unsigned char *)methodx == 'I') {
	*(unsigned char *)methodx = 'A';
    }
/* **************************************************************** */
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___12);
/* Writing concatenation */
	i__1[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
		crun_directory__1.rundir;
	i__1[1] = 1, a__1[1] = "/";
	i__1[2] = 20, a__1[2] = filename;
	s_cat(ch__1, a__1, i__1, &c__3, (ftnlen)149);
	do_fio(&c__1, ch__1, lenchar_(crun_directory__1.rundir, (ftnlen)128) 
		+ 21);
	e_wsfe();
    }
/* cc      write(*,'('' OPENing file='',a)') filename */
/*      nch_run=lcount(rundir,50) */
    o__1.oerr = 1;
    o__1.ounit = 21;
    o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 21;
/* Writing concatenation */
    i__1[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
	    crun_directory__1.rundir;
    i__1[1] = 1, a__1[1] = "/";
    i__1[2] = 20, a__1[2] = filename;
    s_cat(ch__1, a__1, i__1, &c__3, (ftnlen)149);
    o__1.ofnm = ch__1;
    o__1.orl = 0;
    o__1.osta = "old";
    o__1.oacc = 0;
    o__1.ofm = 0;
    o__1.oblnk = 0;
    i__2 = f_open(&o__1);
    if (i__2 != 0) {
	goto L900;
    }
    al__1.aerr = 0;
    al__1.aunit = 21;
    f_rew(&al__1);
/*          read once to fill freqarea array */
    for (i__ = 1; i__ <= 11; ++i__) {
/* L505: */
	freqarea[i__ - 1] = 0.f;
    }
L510:
    i__2 = s_rsfe(&io___14);
    if (i__2 != 0) {
	goto L520;
    }
    i__2 = do_fio(&c__1, alf, (ftnlen)80);
    if (i__2 != 0) {
	goto L520;
    }
    i__2 = e_rsfe();
    if (i__2 != 0) {
	goto L520;
    }
/* cc      write(*,'('' alf='',a)') alf */
    if (s_cmp(alf, "AREA      ", (ftnlen)10, (ftnlen)10) == 0) {
	*(unsigned char *)methodx = 'A';
    }
/*  AREA mode */
    if (s_cmp(alf, "FREQUENCY $", (ftnlen)11, (ftnlen)11) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___16);
	do_fio(&c__11, (char *)&freqarea[0], (ftnlen)sizeof(real));
	e_rsfi();
/*  VOACAP */
    } else if (s_cmp(alf, "FREQUENCY", (ftnlen)9, (ftnlen)9) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___17);
	do_fio(&c__11, (char *)&freqarea[0], (ftnlen)sizeof(real));
	e_rsfi();
/* cc         write(*,'(''freq='',11f6.2)') freqarea */
/*  ICEPAC */
    } else if (s_cmp(alf, "FREQ     ", (ftnlen)9, (ftnlen)9) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___18);
	for (i__ = 1; i__ <= 10; ++i__) {
	    do_fio(&c__1, (char *)&freqarea[i__ - 1], (ftnlen)sizeof(real));
	}
	e_rsfi();
/*  REC533 */
    }
    goto L510;
L520:
    al__1.aerr = 0;
    al__1.aunit = 21;
    f_rew(&al__1);
L10:
    i__2 = s_rsfe(&io___19);
    if (i__2 != 0) {
	goto L100;
    }
    i__2 = do_fio(&c__1, alf, (ftnlen)80);
    if (i__2 != 0) {
	goto L100;
    }
    i__2 = e_rsfe();
    if (i__2 != 0) {
	goto L100;
    }
/* cc      write(*,'('' alf='',a)') alf */
    if (s_cmp(alf, "CIRCUIT   ", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___20);
	do_fio(&c__1, (char *)&tlat, (ftnlen)sizeof(real));
	do_fio(&c__1, tlatns, (ftnlen)1);
	do_fio(&c__1, (char *)&tlon, (ftnlen)sizeof(real));
	do_fio(&c__1, tlonew, (ftnlen)1);
	do_fio(&c__1, (char *)&rlat, (ftnlen)sizeof(real));
	do_fio(&c__1, rlatns, (ftnlen)1);
	do_fio(&c__1, (char *)&rlon, (ftnlen)sizeof(real));
	do_fio(&c__1, rlonew, (ftnlen)1);
	do_fio(&c__1, path, (ftnlen)1);
	e_rsfi();
	if (*(unsigned char *)tlatns == 'S') {
	    tlat = -tlat;
	}
	if (*(unsigned char *)tlonew == 'W') {
	    tlon = -tlon;
	}
	if (*(unsigned char *)rlatns == 'S') {
	    rlat = -rlat;
	}
	if (*(unsigned char *)rlonew == 'W') {
	    rlon = -rlon;
	}
	if (*(unsigned char *)path != 'L') {
	    *(unsigned char *)path = 'S';
	}
/*  default short path */
    } else if (s_cmp(alf, "FREQUENCY $", (ftnlen)11, (ftnlen)11) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___26);
	do_fio(&c__11, (char *)&freqarea[0], (ftnlen)sizeof(real));
	e_rsfi();
/*  VOACAP */
    } else if (s_cmp(alf, "FREQUENCY", (ftnlen)9, (ftnlen)9) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___27);
	do_fio(&c__11, (char *)&freqarea[0], (ftnlen)sizeof(real));
	e_rsfi();
/*  ICEPAC */
    } else if (s_cmp(alf, "FREQ     ", (ftnlen)9, (ftnlen)9) == 0) {
/* read frequency for area coverage */
	s_rsfi(&io___28);
	for (i__ = 1; i__ <= 10; ++i__) {
	    do_fio(&c__1, (char *)&freqarea[i__ - 1], (ftnlen)sizeof(real));
	}
	e_rsfi();
/*  REC533 */
    } else if (s_cmp(alf, "TRANS     ", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___29);
	do_fio(&c__1, (char *)&tlat, (ftnlen)sizeof(real));
	do_fio(&c__1, tlatns, (ftnlen)1);
	do_fio(&c__1, (char *)&tlon, (ftnlen)sizeof(real));
	do_fio(&c__1, tlonew, (ftnlen)1);
	e_rsfi();
	if (*(unsigned char *)tlatns == 'S') {
	    tlat = -tlat;
	}
	if (*(unsigned char *)tlonew == 'W') {
	    tlon = -tlon;
	}
    } else if (s_cmp(alf, "EXECUTE   ", (ftnlen)10, (ftnlen)10) == 0) {
	iexecute = 1;
/*  flag to make sure no ANTENNA cards after EXECUTE */
    } else if (s_cmp(alf, "RECVR     ", (ftnlen)10, (ftnlen)10) == 0) {
	s_rsfi(&io___30);
	do_fio(&c__1, (char *)&rlat, (ftnlen)sizeof(real));
	do_fio(&c__1, rlatns, (ftnlen)1);
	do_fio(&c__1, (char *)&rlon, (ftnlen)sizeof(real));
	do_fio(&c__1, rlonew, (ftnlen)1);
	do_fio(&c__1, path, (ftnlen)1);
	e_rsfi();
	if (*(unsigned char *)rlatns == 'S') {
	    rlat = -rlat;
	}
	if (*(unsigned char *)rlonew == 'W') {
	    rlon = -rlon;
	}
	if (*(unsigned char *)path != 'L') {
	    *(unsigned char *)path = 'S';
	}
/*  default short path */
    } else if (s_cmp(alf, "ANTENNA   ", (ftnlen)10, (ftnlen)10) == 0) {
	if (iexecute != 0) {
	    goto L910;
	}
/*  cannot have ANTENNA card after EXECUTE */
	dazel0_(&tlat, &tlon, &rlat, &rlon, ztaz, &zdgc);
/*  calc azimuth T-R */
	dazel0_(&rlat, &rlon, &tlat, &tlon, &ztaz[1], &zdgc);
/*  calc azimuth R-T */
	if (*(unsigned char *)path == 'L') {
/*  other way around earth */
	    ztaz[0] += 180.f;
	    if (ztaz[0] >= 360.f) {
		ztaz[0] += -360.f;
	    }
	    ztaz[1] += 180.f;
	    if (ztaz[1] >= 360.f) {
		ztaz[1] += -360.f;
	    }
	}
	s_rsfi(&io___33);
	do_fio(&c__1, (char *)&itr, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&idx, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&minfreq, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&maxfreq, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&design_freq__, (ftnlen)sizeof(real));
	do_fio(&c__1, antfile, (ftnlen)21);
	do_fio(&c__1, (char *)&beam_main__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&rgain, (ftnlen)sizeof(real));
	e_rsfi();
	if (itr == 2 && rgain != 0.f) {
	    design_freq__ = rgain;
	}
/* fix isotrope gain */
	s_wsfi(&io___43);
	do_fio(&c__1, (char *)&idx, (ftnlen)sizeof(integer));
	e_wsfi();
	o__1.oerr = 0;
	o__1.ounit = 22;
	o__1.ofnmlen = lenchar_(crun_directory__1.rundir, (ftnlen)128) + 11;
/* Writing concatenation */
	i__1[0] = lenchar_(crun_directory__1.rundir, (ftnlen)128), a__1[0] = 
		crun_directory__1.rundir;
	i__1[1] = 1, a__1[1] = "/";
	i__1[2] = 10, a__1[2] = fileant;
	s_cat(ch__2, a__1, i__1, &c__3, (ftnlen)139);
	o__1.ofnm = ch__2;
	o__1.orl = 0;
	o__1.osta = 0;
	o__1.oacc = 0;
	o__1.ofm = "formatted";
	o__1.oblnk = 0;
	f_open(&o__1);
	al__1.aerr = 0;
	al__1.aunit = 22;
	f_rew(&al__1);
	fs = (real) minfreq;
	fe = (real) maxfreq;
	if (freqarea[1] != 0.f) {
	    goto L200;
	}
/*  point-to-point */
	if (*(unsigned char *)methodx != 'A') {
	    goto L200;
	}
/* ***************************************************************** */
/*          Area coverage  antenna calculations */
/*          1 Freq, 360 azimuths, 91 elevation angles */
/* ***************************************************************** */
/*  point-to-point */
/* Writing concatenation */
	i__3[0] = 21, a__2[0] = antfile;
	i__3[1] = 19, a__2[1] = "                   ";
	s_cat(antfile40, a__2, i__3, &c__2, (ftnlen)40);
	readant_(&c__37, antfile40, description, (ftnlen)40, (ftnlen)70);
	jant = i_nint(&ccirparm_1.parm[1]);
/*  antenna type */
	designfreq_1.freqdesign = design_freq__;
	if (jant == 0) {
	    ccirparm_1.parm[0] = designfreq_1.freqdesign;
	}
/*  set isotrope gain */
	antmodel_(&jant, &designfreq_1.freqdesign, anttype, (ftnlen)10);
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___50);
	    do_fio(&c__1, xmtrecv + (itr - 1 << 3), (ftnlen)8);
	    do_fio(&c__1, anttype, (ftnlen)10);
	    do_fio(&c__1, antfile, (ftnlen)21);
	    do_fio(&c__1, description, (ftnlen)15);
	    do_fio(&c__1, (char *)&beam_main__, (ftnlen)sizeof(real));
	    e_wsfe();
	}
	s_wsfe(&io___51);
/* Writing concatenation */
	i__3[0] = 10, a__2[0] = anttype;
	i__3[1] = 70, a__2[1] = description;
	s_cat(ch__3, a__2, i__3, &c__2, (ftnlen)80);
	do_fio(&c__1, ch__3, (ftnlen)80);
	e_wsfe();
	s_wsfe(&io___52);
	do_fio(&c__1, (char *)&fs, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&fe, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&beam_main__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&c_b120, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccirparm_1.parm[3], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccirparm_1.parm[2], (ftnlen)sizeof(real));
	e_wsfe();
	ccirparm_1.parm[4] = freqarea[0];
	if (jant <= 12) {
/*  CCIR antenna */
	    antinit2_();
	    eff = 0.f;
	    if (jant == 11) {
		eff = ccirparm_1.parm[2];
	    }
/*  efficiency */
	    if (jant == 7 && beam_main__ < -1.f) {
/* NON-terminated Rhombic */
		for (iazim = 0; iazim <= 359; ++iazim) {
/* jw               call yieldit       !  yield for windows operations */
		    azimuth = (real) iazim;
		    if (iazim >= 91 && iazim <= 180) {
			azimuth = (real) (180 - iazim);
		    } else if (iazim >= 181 && iazim <= 269) {
			azimuth = (real) (180 - iazim + 360);
		    }
		    for (ielev = 0; ielev <= 90; ++ielev) {
			delev = (real) ielev;
/* L120: */
			antcal_(&c_b126, &azimuth, &delev, &areagain[ielev]);
		    }
		    antsave_(&idx, &iazim, freqarea, &eff, areagain);
/* L125: */
		}
	    } else {
		for (iazim = 0; iazim <= 359; ++iazim) {
/* jw               call yieldit       !  yield for windows operations */
		    azimuth = (real) iazim;
		    for (ielev = 0; ielev <= 90; ++ielev) {
			delev = (real) ielev;
/* L130: */
			antcal_(&c_b126, &azimuth, &delev, &areagain[ielev]);
		    }
		    antsave_(&idx, &iazim, freqarea, &eff, areagain);
/* L135: */
		}
	    }
	} else if (jant == 13) {
/*  360 gain table */
	    eff = ccirparm_1.parm[2];
/*  efficiency */
	    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw            call yieldit       !  yield for windows operations */
		io___59.cirec = iazim + 1;
		s_rdue(&io___59);
		do_uio(&c__91, (char *)&areagain[0], (ftnlen)sizeof(real));
		e_rdue();
		for (ielev = 1; ielev <= 91; ++ielev) {
/* L140: */
		    areagain[ielev - 1] += ccirparm_1.parm[0];
		}
/*  additional gain */
/* L150: */
		antsave_(&idx, &iazim, freqarea, &eff, areagain);
	    }
	} else if (jant == 14) {
/*  Point-to-Point gain table */
	    ifreq = freqarea[0];
	    io___61.cirec = ifreq;
	    s_rdue(&io___61);
	    do_uio(&c__1, (char *)&eff1, (ftnlen)sizeof(real));
	    do_uio(&c__91, (char *)&gains1[0], (ftnlen)sizeof(real));
	    e_rdue();
	    ifreq2 = ifreq + 1;
	    if (ifreq2 > 30) {
		ifreq2 = 30;
	    }
	    io___65.cirec = ifreq2;
	    s_rdue(&io___65);
	    do_uio(&c__1, (char *)&eff2, (ftnlen)sizeof(real));
	    do_uio(&c__91, (char *)&gains2[0], (ftnlen)sizeof(real));
	    e_rdue();
	    fract = freqarea[0] - ifreq;
	    eff = eff1 + (eff2 - eff1) * fract;
	    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw            call yieldit       !  yield for windows operations */
		for (ielev = 1; ielev <= 91; ++ielev) {
/* L155: */
		    areagain[ielev - 1] = ccirparm_1.parm[0] + gains1[ielev - 
			    1] + (gains2[ielev - 1] - gains1[ielev - 1]) * 
			    fract;
		}
/* L160: */
		antsave_(&idx, &iazim, freqarea, &eff, areagain);
	    }
	} else if (jant >= 21 && jant <= 30) {
/*  IONCAP antenna */
	    indx = jant - 20;
	    ioninit_(&indx, ccirparm_1.parm, &asig, &aeps, &and, &anl, &anh, 
		    aex);
	    azimuth = 0.f;
	    delev = .1047198f;
/*  get eff at 6 degrees */
	    iongain_(&indx, &azimuth, &asig, &aeps, &and, &anl, &anh, aex, &
		    delev, freqarea, areagain, &eff);
	    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw            call yieldit       !  yield for windows operations */
		azimuth = (real) iazim;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev * .0174533f;
/* L180: */
		    iongain_(&indx, &azimuth, &asig, &aeps, &and, &anl, &anh, 
			    aex, &delev, freqarea, &areagain[ielev], &eff);
		}
/* L190: */
		antsave_(&idx, &iazim, freqarea, &eff, areagain);
	    }
	} else if (jant >= 31 && jant <= 47) {
/*  HFMUFES antenna */
	    indx = jant - 30;
	    mufesint_(&indx, ccirparm_1.parm, &asig, &aeps, &and, &anl, &anh, 
		    aex);
	    azimuth = 0.f;
	    delev = .1047198f;
/*  get eff at 6 degrees */
	    mufesgan_(&indx, &c__1, &azimuth, &asig, &aeps, &and, &anl, &anh, 
		    aex, &delev, freqarea, areagain, &eff);
	    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw            call yieldit       !  yield for windows operations */
		azimuth = (real) iazim;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev * .0174533f;
/* L195: */
		    mufesgan_(&indx, &c__2, &azimuth, &asig, &aeps, &and, &
			    anl, &anh, aex, &delev, freqarea, &areagain[ielev]
			    , &eff);
		}
/* L199: */
		antsave_(&idx, &iazim, freqarea, &eff, areagain);
	    }
	} else if (jant == 48) {
/*  NOSC antenna models */
	    eff = 0.f;
	    for (iazim = 0; iazim <= 359; ++iazim) {
/* jw            call yieldit       !  yield for windows operations */
		azimuth = (real) iazim;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev;
/* L205: */
		    invcon_(&c__30, freqarea, &delev, &areagain[ielev]);
		}
/* L210: */
		antsave_(&idx, &iazim, freqarea, &eff, areagain);
	    }
	} else if (jant >= 90) {
/*  Harris modifications (Area coverage) */
	    cl__1.cerr = 0;
	    cl__1.cunit = 22;
	    cl__1.csta = 0;
	    f_clos(&cl__1);
	    harris_(&jant, fileant, "a", &idx, antfile, freqarea, &c_b149, &
		    beam_main__, &c_b120, (ftnlen)10, (ftnlen)1, (ftnlen)21);
	    goto L301;
	}
	goto L300;
/* ***************************************************************** */
/*          Point-to-point antenna calculations */
/*          Freqs 2-30, 1 azimuth, 91 elevation angles */
/* ***************************************************************** */
L200:
	for (if__ = 1; if__ <= 30; ++if__) {
	    efficiency[if__ - 1] = 0.f;
	    for (ielev = 0; ielev <= 90; ++ielev) {
/* L15: */
		antgains[if__ + (ielev + 1) * 30 - 31] = 0.f;
	    }
	}
/* Writing concatenation */
	i__3[0] = 21, a__2[0] = antfile;
	i__3[1] = 19, a__2[1] = "                   ";
	s_cat(antfile40, a__2, i__3, &c__2, (ftnlen)40);
	readant_(&c__37, antfile40, description, (ftnlen)40, (ftnlen)70);
	jant = i_nint(&ccirparm_1.parm[1]);
/*  antenna type */
	designfreq_1.freqdesign = design_freq__;
	if (jant == 0) {
	    ccirparm_1.parm[0] = designfreq_1.freqdesign;
	}
/*  set isotrope gain */
	antmodel_(&jant, &designfreq_1.freqdesign, anttype, (ftnlen)10);
	if (jant <= 12) {
/*  CCIR antenna */
	    i__2 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* jw            call yieldit       !  yield for windows operations */
		freq = (real) ifreq;
		ccirparm_1.parm[4] = freq;
		antinit2_();
/* cc            call setmaxgain(freq) */
		if (jant == 11) {
		    efficiency[ifreq - 1] = ccirparm_1.parm[2];
		}
/*  efficiency */
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev;
/* L20: */
		    antcal_(&beam_main__, &ztaz[itr - 1], &delev, &antgains[
			    ifreq + (ielev + 1) * 30 - 31]);
		}
	    }
	} else if (jant == 13) {
/*  Area gain table */
	    i__2 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* L21: */
		efficiency[ifreq - 1] = ccirparm_1.parm[2];
	    }
/*  efficiency */
	    offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	    if (offazim < 0.f) {
		offazim += 360.f;
	    }
	    iazim = offazim;
	    iazim2 = iazim + 1;
	    if (iazim2 == 360) {
		iazim2 = 0;
	    }
	    io___80.cirec = iazim + 1;
	    s_rdue(&io___80);
	    do_uio(&c__91, (char *)&gains1[0], (ftnlen)sizeof(real));
	    e_rdue();
	    io___81.cirec = iazim2 + 1;
	    s_rdue(&io___81);
	    do_uio(&c__91, (char *)&gains2[0], (ftnlen)sizeof(real));
	    e_rdue();
	    fract = offazim - (real) iazim;
	    for (ielev = 0; ielev <= 90; ++ielev) {
		g1 = gains1[ielev];
		g2 = gains2[ielev];
		g = g1 + (g2 - g1) * fract + ccirparm_1.parm[0];
		i__2 = maxfreq;
		for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* L22: */
		    antgains[ifreq + (ielev + 1) * 30 - 31] = g;
		}
	    }
	} else if (jant == 14) {
/*  Point-to-Point gain table */
	    i__2 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* jw            call yieldit       !  yield for windows operations */
		io___85.cirec = ifreq;
		s_rdue(&io___85);
		do_uio(&c__1, (char *)&efficiency[ifreq - 1], (ftnlen)sizeof(
			real));
		for (ielev = 0; ielev <= 90; ++ielev) {
		    do_uio(&c__1, (char *)&antgains[ifreq + (ielev + 1) * 30 
			    - 31], (ftnlen)sizeof(real));
		}
		e_rdue();
		for (ielev = 0; ielev <= 90; ++ielev) {
/* L25: */
		    antgains[ifreq + (ielev + 1) * 30 - 31] += 
			    ccirparm_1.parm[0];
		}
	    }
	} else if (jant >= 21 && jant <= 30) {
/*  IONCAP antenna */
	    indx = jant - 20;
	    ioninit_(&indx, ccirparm_1.parm, &asig, &aeps, &and, &anl, &anh, 
		    aex);
	    offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	    if (offazim < 0.f) {
		offazim += 360.f;
	    }
	    i__2 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* jw            call yieldit       !  yield for windows operations */
		freq = (real) ifreq;
		ccirparm_1.parm[4] = freq;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev * .01745329f;
/*  elevation angle in radians */
/* L30: */
		    iongain_(&indx, &offazim, &asig, &aeps, &and, &anl, &anh, 
			    aex, &delev, &freq, &antgains[ifreq + (ielev + 1) 
			    * 30 - 31], &efficiency[ifreq - 1]);
		}
	    }
	} else if (jant >= 31 && jant <= 47) {
/*  HFMUFES antenna */
	    indx = jant - 30;
	    mufesint_(&indx, ccirparm_1.parm, &asig, &aeps, &and, &anl, &anh, 
		    aex);
	    offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	    if (offazim < 0.f) {
		offazim += 360.f;
	    }
	    i__2 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__2; ++ifreq) {
/* jw            call yieldit       !  yield for windows operations */
		freq = (real) ifreq;
		ccirparm_1.parm[4] = freq;
		kas = 0;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    delev = (real) ielev * .01745329f;
/*  elevation angle in radians */
/* L40: */
		    i__4 = kas + ielev;
		    mufesgan_(&indx, &i__4, &offazim, &asig, &aeps, &and, &
			    anl, &anh, aex, &delev, &freq, &antgains[ifreq + (
			    ielev + 1) * 30 - 31], &efficiency[ifreq - 1]);
		}
	    }
	} else if (jant == 48) {
/*  NOSC antenna models */
	    offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	    if (offazim < 0.f) {
		offazim += 360.f;
	    }
	    i__4 = maxfreq;
	    for (ifreq = minfreq; ifreq <= i__4; ++ifreq) {
/* jw            call yieldit       !  yield for windows operations */
		freq = (real) ifreq;
		for (ielev = 0; ielev <= 90; ++ielev) {
		    elev = (real) ielev;
/*  elevation angle in degrees */
/* L45: */
		    invcon_(&c__30, &freq, &elev, &antgains[ifreq + (ielev + 
			    1) * 30 - 31]);
		}
	    }
	} else if (jant >= 90) {
/*  Harris modifications (point-to-point) */
	    offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	    if (offazim < 0.f) {
		offazim += 360.f;
	    }
	    cl__1.cerr = 0;
	    cl__1.cunit = 22;
	    cl__1.csta = 0;
	    f_clos(&cl__1);
	    harris_(&jant, fileant, " ", &idx, antfile, &fs, &fe, &
		    beam_main__, &offazim, (ftnlen)10, (ftnlen)1, (ftnlen)21);
	    goto L301;
	}
	offazim = ztaz[itr - 1] - beam_main__;
/*  off azimuth */
	if (offazim < 0.f) {
	    offazim += 360.f;
	}
	s_wsfe(&io___88);
/* Writing concatenation */
	i__3[0] = 10, a__2[0] = anttype;
	i__3[1] = 70, a__2[1] = description;
	s_cat(ch__3, a__2, i__3, &c__2, (ftnlen)80);
	do_fio(&c__1, ch__3, (ftnlen)80);
	e_wsfe();
	s_wsfe(&io___89);
	do_fio(&c__1, (char *)&fs, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&fe, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&beam_main__, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&offazim, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccirparm_1.parm[3], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ccirparm_1.parm[2], (ftnlen)sizeof(real));
	e_wsfe();
	for (ifreq = 1; ifreq <= 30; ++ifreq) {
	    for (j = 1; j <= 91; ++j) {
/*  make sure format does not make ********** */
		if (antgains[ifreq + j * 30 - 31] < -99.99f) {
		    antgains[ifreq + j * 30 - 31] = -99.99f;
		}
	    }
/* L95: */
	    s_wsfe(&io___90);
	    do_fio(&c__1, (char *)&ifreq, (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&efficiency[ifreq - 1], (ftnlen)sizeof(real)
		    );
	    for (j = 1; j <= 91; ++j) {
		do_fio(&c__1, (char *)&antgains[ifreq + j * 30 - 31], (ftnlen)
			sizeof(real));
	    }
	    e_wsfe();
	}
	if (cquiet_1.iquiet == 0) {
	    s_wsfe(&io___91);
	    do_fio(&c__1, xmtrecv + (itr - 1 << 3), (ftnlen)8);
	    do_fio(&c__1, anttype, (ftnlen)10);
	    do_fio(&c__1, antfile, (ftnlen)21);
	    do_fio(&c__1, description, (ftnlen)10);
	    do_fio(&c__1, (char *)&beam_main__, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&ztaz[itr - 1], (ftnlen)sizeof(real));
	    e_wsfe();
	}
/* cc         write(*,102) (antgains(10,j),j=1,91) */
/* cc102      format(10x,10f6.1) */
/* *************************************************************** */
L300:
	cl__1.cerr = 0;
	cl__1.cunit = 22;
	cl__1.csta = 0;
	f_clos(&cl__1);
L301:
	;
    }
    goto L10;
L100:
    cl__1.cerr = 0;
    cl__1.cunit = 21;
    cl__1.csta = 0;
    f_clos(&cl__1);
    goto L999;
/* **************************************************************** */
L900:
    s_wsfe(&io___92);
    do_fio(&c__1, filename, (ftnlen)20);
    e_wsfe();
    goto L999;
L910:
    s_wsfe(&io___93);
    e_wsfe();
    s_stop("Input deck error -- ANTENNA card after EXECUTE.", (ftnlen)47);
L999:
/* cc      call antprint */
    return 0;
} /* antcalc_ */

/* --------------------------------------------------------------------- * */
/* Subroutine */ int antsave_(integer *iantr, integer *iazim, real *freq, 
	real *eff, real *areagain)
{
    /* System generated locals */
    real r__1;

    /* Builtin functions */
    integer i_nint(real *);

    /* Local variables */
    static real gain;
    static integer ielev;

/*        save into /cantenna/ array to save DECRED the effort */
/*        for area coverage, we can remove the write & read since antcalc */
/*        is back inside the propagation program. */
/* cc      equivalence (array,iarray360)        !  for area coverage */
    /* Parameter adjustments */
    --areagain;

    /* Function Body */
    cantenna_1.aeff[*iantr * 30 - 30] = *eff;
    for (ielev = 1; ielev <= 91; ++ielev) {
	gain = areagain[ielev];
	if (gain > 300.f) {
	    gain = 300.f;
	}
	if (gain < -300.f) {
	    gain = -300.f;
	}
/* L10: */
	r__1 = gain * 100.f;
	careaant_1.iarray360[*iazim + 1 + (ielev + *iantr * 91) * 360 - 33121]
		 = (shortint) i_nint(&r__1);
    }
/* cc            if(iazim.eq.0) write(22,14) freq,eff */
/* cc14          format(10x,f7.3,'MHz eff=',f10.3) */
/* cc            write(22,121) iazim,areagain */
/* cc121         format(i5,(t10,10f7.3)) */
    return 0;
} /* antsave_ */

/* --------------------------------------------------------------------- * */
/* Subroutine */ int antprint_(void)
{
/*        save into /cantenna/ array to save DECRED the effort */
/*        for area coverage, we can remove the write & read since antcalc */
/*        is back inside the propagation program. */
/* ccccc      equivalence (array,iarray360)        !  for area coverage */
/* cc      write(72,1) (iarray360(1,i,1),i=1,10) */
/* cc1     format('iarray360=',10i7) */
    return 0;
} /* antprint_ */

