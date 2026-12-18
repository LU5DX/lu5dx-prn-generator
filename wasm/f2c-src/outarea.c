/* ./voacapw/outarea.f -- translated by f2c (version 20200916).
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
    char areach[1];
} careach_;

#define careach_1 careach_

struct {
    integer iproj;
    real plat, plon, xmin, xmax, ymin, ymax;
    integer nx, ny;
} rgrid_;

#define rgrid_1 rgrid_

struct {
    integer iquiet;
} cquiet_;

#define cquiet_1 cquiet_

struct {
    integer nhours, ihours[24];
} chours_;

#define chours_1 chours_

struct {
    integer idaily[12];
} cdaily_;

#define cdaily_1 cdaily_

struct {
    integer numants, iats[20];
    real xfqs[20], xfqe[20], designfreq[20], beammain[20], offazim[20], cond[
	    20], diel[20], array[54600]	/* was [30][91][20] */, aeff[600]	
	    /* was [30][20] */;
    char anttype[200], antname[1400], antfile[480];
} cantenna_;

#define cantenna_1 cantenna_

struct {
    real pwrkw[20], pwrdba[20];
} pantenna_;

#define pantenna_1 pantenna_

struct {
    real snxx[13];
} sncom_;

#define sncom_1 sncom_

struct {
    real gaint[13], gainr[13];
} cgains_;

#define cgains_1 cgains_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real du_nois__[13], dl_nois__[13];
} dudl_nois__;

#define dudl_nois__1 dudl_nois__

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, yminx;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real emuf[24], f1muf[24], f2muf[24], esmuf[24], allmuf[24], fot[24], xluf[
	    24], hpf[24], angmuf[24];
    integer modmuf;
    real sigl[4], sigu[4], delmuf[4], hpmuf[4], htmuf[4], fvmuf[4], afmuf[4];
    integer nhopmf[4];
    real yfot[4], yhpf[4], ymuf[4];
} mufs_;

#define mufs_1 mufs_

struct {
    char kline[156];
} outfmt_;

#define outfmt_1 outfmt_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

struct {
    real angle[13], angler[13], cprob[13], dblos[13], dblosl[13], dblosu[13], 
	    dbu[13], delay[13], dbw[13];
    integer nhp[13];
    real xnynois[13], probmp[13], reliab[13], sndb[13], snpr[13], snrlw[13], 
	    snrup[13], sprob[13], vhigh[13], rneff[13];
    char mdl[13];
} son_;

#define son_1 son_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

struct {
    integer iarea_batch__;
    char alf_label__[80];
} cprogress_;

#define cprogress_1 cprogress_

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;
static integer c__3 = 3;
static integer c__24 = 24;
static integer c__90 = 90;

/* # outarea.f */
/* Subroutine */ int outarea_(integer *ix, integer *iy)
{
    /* Initialized data */

    static real snr88 = 88.f;
    static real snr91 = 91.f;

    /* Format strings */
    static char fmt_101[] = "(\002VOACAPL Version\002,1x,a8)";
    static char fmt_102[] = "(2a10,\002[\002,a10,\002] \002,a,1x,a,i3.2,\002"
	    "ut\002,f7.3,\002MHz \002,2a3,i4,\002ssn\002,a)";
    static char fmt_202[] = "(2a10,\002[\002,a10,\002] \002,a,1x,a,i3.2,\002"
	    "ut\002,i3,\002Freqs \002,2a3,i4,\002ssn\002,a)";
    static char fmt_103[] = "(2i3,\002  Latitude Longitude\002,\002   MUF  M"
	    "ODE ANGLE DELAY VHITE MUFda  LOSS\002,\002   DBU  SDBW  NDBW   S"
	    "NR RPWRG   REL MPROB\002,\002 SPROB TGAIN RGAIN SNRxx    DU    D"
	    "L SIGLW SIGUP PWRCT\002,\002ANGLER\002)";
    static char fmt_104[] = "(2i3,\002  Latitude Longitude\002,\002   MUF   "
	    "DBU  SDBW   SNR   REL SPROB SNRxx\002)";

    /* System generated locals */
    integer i__1, i__2;
    real r__1, r__2;
    static char equiv_0[144];

    /* Builtin functions */
    integer s_wsfi(icilist *), do_fio(integer *, char *, ftnlen), e_wsfi(void)
	    , s_wsfe(cilist *), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_cmp(char *, char *, ftnlen, ftnlen), s_rsfi(icilist *), e_rsfi(
	    void), i_nint(real *);

    /* Local variables */
    static integer mainbeam, i__;
    static real power_cut__;
    static integer nch, itr, ncha;
    static char slew[4];
#define alfs (equiv_0)
    static char path[5];
    static real snr50, angr;
    static integer nchp;
#define label (equiv_0)
    static char daily[3];
    static real xlatd;
    extern /* Subroutine */ int txpwr_(real *, char *, integer *, ftnlen);
    static integer islew;
    static char alfpwr[10];
    static real snr_lw__, snr_up__;
    extern /* Subroutine */ int pwrcut_(real *, real *, real *, real *, real *
	    , real *);
    static real xlongd;
    extern integer lcount_(char *, integer *, ftnlen);
    extern /* Subroutine */ int squeez_(char *, integer *, ftnlen), 
	    progress_label__(char *, ftnlen);
    extern real xlimit6_(real *, integer *);
    static char antbear[12];

    /* Fortran I/O blocks */
    static icilist io___5 = { 0, alfs, 0, "(f6.2)", 6, 1 };
    static icilist io___6 = { 0, alfs+6, 0, "(2x,i2,a2)", 6, 1 };
    static icilist io___7 = { 0, alfs+6, 0, "(2x,a2,a2)", 6, 1 };
    static icilist io___13 = { 0, alfs+12, 0, "(f6.2)", 6, 1 };
    static icilist io___14 = { 0, alfs+18, 0, "(f6.2)", 6, 1 };
    static icilist io___15 = { 0, alfs+24, 0, "(f6.1)", 6, 1 };
    static icilist io___16 = { 0, alfs+30, 0, "(f6.3)", 6, 1 };
    static icilist io___17 = { 0, alfs+36, 0, "(f6.1)", 6, 1 };
    static icilist io___18 = { 0, alfs+42, 0, "(f6.1)", 6, 1 };
    static icilist io___19 = { 0, alfs+48, 0, "(f6.1)", 6, 1 };
    static icilist io___20 = { 0, alfs+54, 0, "(f6.1)", 6, 1 };
    static icilist io___21 = { 0, alfs+60, 0, "(f6.1)", 6, 1 };
    static icilist io___22 = { 0, alfs+66, 0, "(f6.1)", 6, 1 };
    static icilist io___23 = { 0, alfs+72, 0, "(f6.3)", 6, 1 };
    static icilist io___24 = { 0, alfs+78, 0, "(f6.3)", 6, 1 };
    static icilist io___25 = { 0, alfs+84, 0, "(f6.3)", 6, 1 };
    static icilist io___26 = { 0, alfs+90, 0, "(f6.2)", 6, 1 };
    static icilist io___27 = { 0, alfs+96, 0, "(f6.2)", 6, 1 };
    static icilist io___28 = { 0, alfs+102, 0, "(f6.1)", 6, 1 };
    static icilist io___29 = { 0, alfs+108, 0, "(f6.2)", 6, 1 };
    static icilist io___30 = { 0, alfs+114, 0, "(f6.2)", 6, 1 };
    static icilist io___31 = { 0, alfs+120, 0, "(f6.2)", 6, 1 };
    static icilist io___32 = { 0, alfs+126, 0, "(f6.2)", 6, 1 };
    static icilist io___33 = { 0, alfs+132, 0, "(f6.3)", 6, 1 };
    static icilist io___35 = { 0, alfs+138, 0, "(f6.2)", 6, 1 };
    static cilist io___38 = { 0, 0, 0, "(2i3,2f10.4,24a6)", 0 };
    static cilist io___39 = { 0, 0, 0, "(2i3,2f10.4,23a6)", 0 };
    static cilist io___40 = { 0, 0, 0, fmt_101, 0 };
    static icilist io___46 = { 0, daily, 0, "(1h.,i2.2)", 3, 1 };
    static icilist io___50 = { 1, slew, 0, "(2x,i2)", 4, 1 };
    static icilist io___51 = { 1, slew, 0, "(2x,i2)", 4, 1 };
    static icilist io___53 = { 0, antbear, 0, "(i3,3hdeg)", 12, 1 };
    static icilist io___55 = { 0, antbear, 0, "(1h(,i3,1h,,i3,4h)deg)", 12, 1 
	    };
    static icilist io___56 = { 0, label, 0, fmt_102, 90, 1 };
    static icilist io___57 = { 0, label, 0, fmt_202, 90, 1 };
    static cilist io___59 = { 0, 6, 0, "(1x,a)", 0 };
    static cilist io___60 = { 0, 0, 0, "(a)", 0 };
    static cilist io___61 = { 0, 0, 0, fmt_103, 0 };
    static cilist io___62 = { 0, 0, 0, fmt_104, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS all variables for area coverage contour plotting */

/* ---- converted from module cversn ---- */
/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
    if (*ix < 0) {
	goto L100;
    }
/*  output header */
    s_wsfi(&io___5);
    do_fio(&c__1, (char *)&frq_1.frel[11], (ftnlen)sizeof(real));
    e_wsfi();
/*  MUF */
    if (contrl_1.jlong < 0) {
	s_wsfi(&io___6);
	do_fio(&c__1, (char *)&son_1.nhp[0], (ftnlen)sizeof(integer));
	do_fio(&c__1, alpha_1.mode, (ftnlen)2);
	e_wsfi();
/*  MODE */
    } else {
	s_wsfi(&io___7);
	do_fio(&c__1, alpha_1.mode, (ftnlen)2);
	do_fio(&c__1, alpha_1.moder, (ftnlen)2);
	e_wsfi();
/*  T_MODE,R_MODE */
    }
    i__1 = ton_1.nf;
    for (i__ = 2; i__ <= i__1; ++i__) {
	if (son_1.dbu[i__ - 1] > son_1.dbu[0]) {
	    son_1.dbu[0] = son_1.dbu[i__ - 1];
	}
	if (son_1.dbw[i__ - 1] > son_1.dbw[0]) {
	    son_1.dbw[0] = son_1.dbw[i__ - 1];
	}
	if (son_1.sndb[i__ - 1] > son_1.sndb[0]) {
	    son_1.sndb[0] = son_1.sndb[i__ - 1];
	}
	if (son_1.reliab[i__ - 1] > son_1.reliab[0]) {
	    son_1.reliab[0] = son_1.reliab[i__ - 1];
	}
	if (son_1.sprob[i__ - 1] > son_1.sprob[0]) {
	    son_1.sprob[0] = son_1.sprob[i__ - 1];
	}
	if (sncom_1.snxx[i__ - 1] > sncom_1.snxx[0]) {
	    sncom_1.snxx[0] = sncom_1.snxx[i__ - 1];
	}
/* L50: */
    }
/*          calculate the George Lane % Power Cut */
    snr_lw__ = son_1.snrlw[0];
    snr_up__ = son_1.snrup[0];
    snr50 = son_1.sndb[0];
    pwrcut_(&snr50, &snr_lw__, &snr_up__, &snr88, &snr91, &power_cut__);
    s_wsfi(&io___13);
    r__1 = (real)xlimit6_(son_1.angle, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  ANGLE */
    s_wsfi(&io___14);
    r__1 = (real)xlimit6_(son_1.delay, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  DELAY */
    s_wsfi(&io___15);
    r__1 = (real)xlimit6_(son_1.vhigh, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  V HITE */
    s_wsfi(&io___16);
    r__1 = (real)xlimit6_(son_1.cprob, &c__3);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  MUF days */
    s_wsfi(&io___17);
    r__1 = (real)xlimit6_(son_1.dblos, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  LOSS */
    s_wsfi(&io___18);
    r__1 = (real)xlimit6_(son_1.dbu, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  DBU */
    s_wsfi(&io___19);
    r__1 = (real)xlimit6_(son_1.dbw, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  S DBW */
    s_wsfi(&io___20);
    r__2 = son_1.xnynois[0] + son_1.rneff[0];
    r__1 = (real)xlimit6_(&r__2, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  N DBW */
    s_wsfi(&io___21);
    r__1 = (real)xlimit6_(son_1.sndb, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  SNR median */
    s_wsfi(&io___22);
    r__1 = (real)xlimit6_(son_1.snpr, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  RPWRG */
    s_wsfi(&io___23);
    r__1 = (real)xlimit6_(son_1.reliab, &c__3);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  REL */
    s_wsfi(&io___24);
    r__1 = (real)xlimit6_(son_1.probmp, &c__3);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  MPROB */
    s_wsfi(&io___25);
    r__1 = (real)xlimit6_(son_1.sprob, &c__3);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  S PRB */
    s_wsfi(&io___26);
    r__1 = (real)xlimit6_(cgains_1.gaint, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  TGAIN */
    s_wsfi(&io___27);
    r__1 = (real)xlimit6_(cgains_1.gainr, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  RGAIN */
    s_wsfi(&io___28);
    r__1 = (real)xlimit6_(sncom_1.snxx, &c__1);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/* cc      write(alfs(19),'(f6.1)') xlimit6(dbw(1)+30.,1)         !  DBM */
/*  SNRxx */
    s_wsfi(&io___29);
    r__1 = (real)xlimit6_(dudl_nois__1.du_nois__, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  DU NOISE */
    s_wsfi(&io___30);
    r__1 = (real)xlimit6_(dudl_nois__1.dl_nois__, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  DL NOISE */
    s_wsfi(&io___31);
    r__1 = (real)xlimit6_(son_1.dblosl, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  SIG LW */
    s_wsfi(&io___32);
    r__1 = (real)xlimit6_(son_1.dblosu, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  SIG UP */
    s_wsfi(&io___33);
    r__1 = (real)xlimit6_(&power_cut__, &c__3);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  PWRCT */
    angr = son_1.angler[0];
    if (angr <= 0.f) {
	angr = son_1.angle[0];
    }
    s_wsfi(&io___35);
    r__1 = (real)xlimit6_(&angr, &c__2);
    do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
    e_wsfi();
/*  ANGLER */
    if (*(unsigned char *)careach_1.areach == 'A') {
/*  normal Area Coverage */
	xlatd = don_1.rlatd;
	xlongd = don_1.rlongd;
    } else {
/*  inverse Area Coverage */
	xlatd = don_1.tlatd;
	xlongd = don_1.tlongd;
    }
    if (rgrid_1.iproj != 7) {
/*  Lat/Lon projection, see if Longitude needs adjustment */
	if (rgrid_1.xmin < 0.f) {
	    if (*ix == 1 || xlongd > 180.f) {
		xlongd += -360.f;
	    }
	}
    }
    if (xlongd < -359.f) {
	xlongd = 0.f;
    }
/*  probably North or south pole caused problem */
    if (ton_1.nf == 1) {
	io___38.ciunit = files_1.luo;
	s_wsfe(&io___38);
	do_fio(&c__1, (char *)&(*ix), (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&(*iy), (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&xlatd, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&xlongd, (ftnlen)sizeof(real));
	do_fio(&c__24, alfs, (ftnlen)6);
	e_wsfe();
    } else {
	io___39.ciunit = files_1.luo;
	s_wsfe(&io___39);
	do_fio(&c__1, (char *)&(*ix), (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&(*iy), (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&xlatd, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&xlongd, (ftnlen)sizeof(real));
	do_fio(&c__1, alfs, (ftnlen)6);
	do_fio(&c__1, alfs + 42, (ftnlen)6);
	do_fio(&c__1, alfs + 48, (ftnlen)6);
	do_fio(&c__1, alfs + 60, (ftnlen)6);
	do_fio(&c__1, alfs + 72, (ftnlen)6);
	do_fio(&c__1, alfs + 84, (ftnlen)6);
	do_fio(&c__1, alfs + 102, (ftnlen)6);
	e_wsfe();
    }
    return 0;
L100:
    io___40.ciunit = files_1.luo;
    s_wsfe(&io___40);
    do_fio(&c__1, cversn_1.versn, (ftnlen)8);
    e_wsfe();
/* jw 101   format('VOACAP Version',1x,a8) */
    s_copy(path, "     ", (ftnlen)5, (ftnlen)5);
    if (ion_1.npsl != 0) {
	s_copy(path, "/Long", (ftnlen)5, (ftnlen)5);
    }
/*  using long path */
    itr = 1;
    txpwr_(&pantenna_1.pwrkw[itr - 1], alfpwr, &nchp, (ftnlen)10);
    s_copy(daily, "   ", (ftnlen)3, (ftnlen)3);
    if (cdaily_1.idaily[0] != 0) {
	s_wsfi(&io___46);
	do_fio(&c__1, (char *)&cdaily_1.idaily[0], (ftnlen)sizeof(integer));
	e_wsfi();
    }
/* ********************************************************** */
/*         get slew angle for HFCC antennas */
    islew = 0;
    ncha = lcount_(cantenna_1.antfile + (itr - 1) * 24, &c__24, (ftnlen)24);
    i__1 = ncha - 4;
    s_copy(slew, cantenna_1.antfile + ((itr - 1) * 24 + i__1), (ftnlen)4, 
	    ncha - i__1);
    if (s_cmp(slew, ".m", (ftnlen)2, (ftnlen)2) == 0) {
/*  -slew angle */
	i__1 = s_rsfi(&io___50);
	if (i__1 != 0) {
	    goto L110;
	}
	i__1 = do_fio(&c__1, (char *)&islew, (ftnlen)sizeof(integer));
	if (i__1 != 0) {
	    goto L110;
	}
	i__1 = e_rsfi();
	if (i__1 != 0) {
	    goto L110;
	}
	islew = -islew;
    } else if (s_cmp(slew, ".p", (ftnlen)2, (ftnlen)2) == 0) {
/*  +slew angle */
	i__1 = s_rsfi(&io___51);
	if (i__1 != 0) {
	    goto L110;
	}
	i__1 = do_fio(&c__1, (char *)&islew, (ftnlen)sizeof(integer));
	if (i__1 != 0) {
	    goto L110;
	}
	i__1 = e_rsfi();
	if (i__1 != 0) {
	    goto L110;
	}
    }
L110:
    if (islew == 0) {
	s_wsfi(&io___53);
	i__1 = i_nint(&cantenna_1.beammain[itr - 1]);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	e_wsfi();
    } else {
	mainbeam = i_nint(&cantenna_1.beammain[itr - 1]) + islew;
/*  add slew back in */
	if ((real) mainbeam < 0.f) {
	    mainbeam += 360;
	}
	s_wsfi(&io___55);
	do_fio(&c__1, (char *)&mainbeam, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&islew, (ftnlen)sizeof(integer));
	e_wsfi();
    }
/* ********************************************************** */
    if (ton_1.nf == 1) {
	s_wsfi(&io___56);
	do_fio(&c__2, alpha_1.itran, (ftnlen)10);
	do_fio(&c__1, cantenna_1.antname + (itr - 1) * 70, (ftnlen)10);
	do_fio(&c__1, alfpwr, nchp);
	do_fio(&c__1, antbear, (ftnlen)12);
	do_fio(&c__1, (char *)&chours_1.ihours[0], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&frq_1.frel[0], (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.imon + (contrl_1.months[0] - 1) * 3, (ftnlen)3);
	do_fio(&c__1, daily, (ftnlen)3);
	i__1 = i_nint(contrl_1.sunsp);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, path, (ftnlen)5);
	e_wsfi();
    } else {
	s_wsfi(&io___57);
	do_fio(&c__2, alpha_1.itran, (ftnlen)10);
	do_fio(&c__1, cantenna_1.antname + (itr - 1) * 70, (ftnlen)10);
	do_fio(&c__1, alfpwr, nchp);
	do_fio(&c__1, antbear, (ftnlen)12);
	do_fio(&c__1, (char *)&chours_1.ihours[0], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ton_1.nf, (ftnlen)sizeof(integer));
	do_fio(&c__1, alpha_1.imon + (contrl_1.months[0] - 1) * 3, (ftnlen)3);
	do_fio(&c__1, daily, (ftnlen)3);
	i__1 = i_nint(contrl_1.sunsp);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	do_fio(&c__1, path, (ftnlen)5);
	e_wsfi();
    }
    squeez_(label, &c__90, (ftnlen)90);
/*  squeeze blanks out */
    nch = lcount_(label, &c__90, (ftnlen)90);
    if (cquiet_1.iquiet == 0) {
	s_wsfe(&io___59);
	do_fio(&c__1, label, nch);
	e_wsfe();
    }
    progress_label__(label, (ftnlen)90);
    io___60.ciunit = files_1.luo;
    s_wsfe(&io___60);
    do_fio(&c__1, label, nch);
    e_wsfe();
    if (ton_1.nf == 1) {
	io___61.ciunit = files_1.luo;
	s_wsfe(&io___61);
	i__1 = -(*ix);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	i__2 = -(*iy);
	do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	e_wsfe();
    } else {
	io___62.ciunit = files_1.luo;
	s_wsfe(&io___62);
	i__1 = -(*ix);
	do_fio(&c__1, (char *)&i__1, (ftnlen)sizeof(integer));
	i__2 = -(*iy);
	do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	e_wsfe();
    }
    return 0;
} /* outarea_ */

#undef label
#undef alfs


/* --------------------------------- */
/* Subroutine */ int progress_label__(char *label, ftnlen label_len)
{
    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

/* jw      include <windows.ins> */
    if (cprogress_1.iarea_batch__ == 0) {
	return 0;
    }
    s_copy(cprogress_1.alf_label__, label, (ftnlen)80, label_len);
/* jw      call window_update@(alf_label) */
    return 0;
} /* progress_label__ */

