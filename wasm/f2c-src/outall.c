/* ./voacapw/outall.f -- translated by f2c (version 20200916).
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
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sygu, sygl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

struct {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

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
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real abps[20], crel[20], fldst[20], hn[20], hp[20], prob[20], rely[20], 
	    rgain[20], sigpow[20], sn[20], spro[20], tgain[20], timed[20], 
	    tloss[20], b[20], fslos[20], grlos[20], adv[20], obf[20];
    integer nmode[20];
    real tllow[20], tlhgh[20], eff[20];
    integer nrel, nmmod;
} allmode_;

#define allmode_1 allmode_

struct {
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

/* Table of constant values */

static integer c__1 = 1;

/* ###outall.for */
/* Subroutine */ int outall_(integer *if__)
{
    /* Initialized data */

    static char nname[10*22] = " TIME DEL." " ANGLE    " " ABSORB   " " FS. "
	    "LOSS " " T. GAIN  " " ES OBSCUR" " ADD. LOSS" " GROUND L." " TRA"
	    "N.LOSS" " FIELD ST." " SIG. POW." " SNR      " " MODE PROB" " R."
	    " PWRG  " " RELIABIL " " SERV PROB" " ANT. EFF " " VIR. HITE" 
	    " R. GAIN  " " 252-FLDST" " SIG LOW  " " SIG  UP  ";
    static integer nadd = 30;
    static char f505[18] = "(   x,9h Most REL)";
    static char f512[34] = "(12x,  (3x,f4.0,a2,1x),4x,f4.0,a2)";
    static char f513[28] = "(1x,a10,  (1x,f9.2),2x,f9.2)";

    /* Format strings */
    static char fmt_505[] = "(\002 \002)";
    static char fmt_501[] = "(\002 SUMMARY  \002,i3,\002 MODES   FREQ = \002"
	    ",f5.1,\002 MHZ  UT = \002,f5.1)";
    static char fmt_511[] = "(\002 \002,\002 NOISE = \002,i6,5x,\002 S. POWE"
	    "R = \002,f6.1)";
    static char fmt_502[] = "(\002 \002,\002 SIGNAL =\002,3f7.1,\002  /\002,"
	    "3f8.1)";
    static char fmt_503[] = "(\002 \002,\002 NOISE = \002,3f7.1,\002  /\002,"
	    "3f8.1)";
    static char fmt_506[] = "(\002 \002,\002 RELIAB =\002,3f7.1)";
    static char fmt_507[] = "(\002 \002,\002 SPROB = \002,3f7.1)";

    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), e_wsfe(void), do_fio(integer *, char *, ftnlen);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfi(icilist *), e_wsfi(void);
    double r_nint(real *);

    /* Local variables */
    static integer im, is, ist, ist1;
    static real xnhp;
    static integer irem;
    static char itemp[2*20];
    static real sigpw;
    static integer nrcnse;
    static real xrcnse;
    extern /* Subroutine */ int outpar_(void), outtop_(void);

    /* Fortran I/O blocks */
    static cilist io___6 = { 0, 0, 0, fmt_505, 0 };
    static cilist io___7 = { 0, 0, 0, fmt_505, 0 };
    static cilist io___10 = { 0, 0, 0, fmt_501, 0 };
    static icilist io___16 = { 0, f505+1, 0, "(i3)", 3, 1 };
    static icilist io___17 = { 0, f512+5, 0, "(i2)", 2, 1 };
    static icilist io___18 = { 0, f513+8, 0, "(i2)", 2, 1 };
    static cilist io___19 = { 0, 0, 0, f505, 0 };
    static cilist io___20 = { 0, 0, 0, f512, 0 };
    static cilist io___21 = { 0, 0, 0, f513, 0 };
    static cilist io___22 = { 0, 0, 0, f513, 0 };
    static cilist io___23 = { 0, 0, 0, f513, 0 };
    static cilist io___24 = { 0, 0, 0, f513, 0 };
    static cilist io___25 = { 0, 0, 0, f513, 0 };
    static cilist io___26 = { 0, 0, 0, f513, 0 };
    static cilist io___27 = { 0, 0, 0, f513, 0 };
    static cilist io___28 = { 0, 0, 0, f513, 0 };
    static cilist io___29 = { 0, 0, 0, f513, 0 };
    static cilist io___30 = { 0, 0, 0, f513, 0 };
    static cilist io___31 = { 0, 0, 0, f513, 0 };
    static cilist io___32 = { 0, 0, 0, f513, 0 };
    static cilist io___33 = { 0, 0, 0, f513, 0 };
    static cilist io___34 = { 0, 0, 0, f513, 0 };
    static cilist io___35 = { 0, 0, 0, f513, 0 };
    static cilist io___36 = { 0, 0, 0, f513, 0 };
    static cilist io___37 = { 0, 0, 0, f513, 0 };
    static icilist io___38 = { 0, f512+5, 0, "(2h10)", 2, 1 };
    static icilist io___39 = { 0, f513+8, 0, "(2h10)", 2, 1 };
    static cilist io___40 = { 0, 0, 0, f512, 0 };
    static cilist io___41 = { 0, 0, 0, f513, 0 };
    static cilist io___42 = { 0, 0, 0, f513, 0 };
    static cilist io___43 = { 0, 0, 0, f513, 0 };
    static cilist io___44 = { 0, 0, 0, f513, 0 };
    static cilist io___45 = { 0, 0, 0, f513, 0 };
    static cilist io___46 = { 0, 0, 0, f513, 0 };
    static cilist io___47 = { 0, 0, 0, f513, 0 };
    static cilist io___48 = { 0, 0, 0, f513, 0 };
    static cilist io___49 = { 0, 0, 0, f513, 0 };
    static cilist io___50 = { 0, 0, 0, f513, 0 };
    static cilist io___51 = { 0, 0, 0, f513, 0 };
    static cilist io___52 = { 0, 0, 0, f513, 0 };
    static cilist io___53 = { 0, 0, 0, f513, 0 };
    static cilist io___54 = { 0, 0, 0, f513, 0 };
    static cilist io___55 = { 0, 0, 0, f513, 0 };
    static cilist io___56 = { 0, 0, 0, f513, 0 };
    static cilist io___57 = { 0, 0, 0, f513, 0 };
    static cilist io___58 = { 0, 0, 0, fmt_505, 0 };
    static cilist io___59 = { 0, 0, 0, fmt_505, 0 };
    static icilist io___61 = { 0, f505+1, 0, "(i3)", 3, 1 };
    static icilist io___62 = { 0, f512+5, 0, "(i2)", 2, 1 };
    static icilist io___63 = { 0, f513+8, 0, "(i2)", 2, 1 };
    static cilist io___64 = { 0, 0, 0, f505, 0 };
    static cilist io___65 = { 0, 0, 0, f512, 0 };
    static cilist io___66 = { 0, 0, 0, f513, 0 };
    static cilist io___67 = { 0, 0, 0, f513, 0 };
    static cilist io___68 = { 0, 0, 0, f513, 0 };
    static cilist io___69 = { 0, 0, 0, f513, 0 };
    static cilist io___70 = { 0, 0, 0, f513, 0 };
    static cilist io___71 = { 0, 0, 0, f513, 0 };
    static cilist io___72 = { 0, 0, 0, f513, 0 };
    static cilist io___73 = { 0, 0, 0, f513, 0 };
    static cilist io___74 = { 0, 0, 0, f513, 0 };
    static cilist io___75 = { 0, 0, 0, f513, 0 };
    static cilist io___76 = { 0, 0, 0, f513, 0 };
    static cilist io___77 = { 0, 0, 0, f513, 0 };
    static cilist io___78 = { 0, 0, 0, f513, 0 };
    static cilist io___79 = { 0, 0, 0, f513, 0 };
    static cilist io___80 = { 0, 0, 0, f513, 0 };
    static cilist io___81 = { 0, 0, 0, f513, 0 };
    static cilist io___82 = { 0, 0, 0, f513, 0 };
    static cilist io___84 = { 0, 0, 0, fmt_511, 0 };
    static cilist io___85 = { 0, 0, 0, fmt_502, 0 };
    static cilist io___87 = { 0, 0, 0, fmt_503, 0 };
    static cilist io___88 = { 0, 0, 0, fmt_506, 0 };
    static cilist io___89 = { 0, 0, 0, fmt_507, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS ALL MODES TABLES */

    if (ion_1.method != 25) {
	return 0;
    }
    outprt_1.jout = files_1.luo;
    if (*if__ == 1) {
	outprt_1.lines = outprt_1.linmax;
	outpar_();
    }
    outprt_1.lines += nadd;
    if (outprt_1.lines > outprt_1.linmax) {
	outtop_();
/*  output header lines */
	outprt_1.lines = outprt_1.lintop[9] + nadd;
    }
    io___6.ciunit = outprt_1.jout;
    s_wsfe(&io___6);
    e_wsfe();
    io___7.ciunit = outprt_1.jout;
    s_wsfe(&io___7);
    e_wsfe();
    xnhp = (real) son_1.nhp[*if__ - 1];
    sigpw = son_1.dbw[*if__ - 1];
    io___10.ciunit = outprt_1.jout;
    s_wsfe(&io___10);
    do_fio(&c__1, (char *)&allmode_1.nmmod, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
    e_wsfe();
    ist = allmode_1.nmmod;
    i__1 = ist;
    for (im = 1; im <= i__1; ++im) {
	is = allmode_1.nmode[im - 1];
	s_copy(itemp + (im - 1 << 1), outlab_1.laytyp + (is - 1 << 1), (
		ftnlen)2, (ftnlen)2);
/* L250: */
    }
/* cc      if(NMMOD.lt.12)then */
    if (allmode_1.nmmod < 20) {
/*  change 12/27/2008 to put output on 1 page */
	ist1 = ist * 10 + 13;
	s_wsfi(&io___16);
	do_fio(&c__1, (char *)&ist1, (ftnlen)sizeof(integer));
	e_wsfi();
	s_wsfi(&io___17);
	do_fio(&c__1, (char *)&ist, (ftnlen)sizeof(integer));
	e_wsfi();
	s_wsfi(&io___18);
	do_fio(&c__1, (char *)&ist, (ftnlen)sizeof(integer));
	e_wsfi();
	io___19.ciunit = outprt_1.jout;
	s_wsfe(&io___19);
	e_wsfe();
	io___20.ciunit = outprt_1.jout;
	s_wsfe(&io___20);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hn[im - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, itemp + (im - 1 << 1), (ftnlen)2);
	}
	do_fio(&c__1, (char *)&xnhp, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.mode + (*if__ - 1 << 1), (ftnlen)2);
	e_wsfe();
	io___21.ciunit = outprt_1.jout;
	s_wsfe(&io___21);
	do_fio(&c__1, nname, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.timed[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.delay[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___22.ciunit = outprt_1.jout;
	s_wsfe(&io___22);
	do_fio(&c__1, nname + 10, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.b[im - 1], (ftnlen)sizeof(real));
	}
	do_fio(&c__1, (char *)&son_1.angle[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___23.ciunit = outprt_1.jout;
	s_wsfe(&io___23);
	do_fio(&c__1, nname + 170, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hp[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	do_fio(&c__1, (char *)&son_1.vhigh[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___24.ciunit = outprt_1.jout;
	s_wsfe(&io___24);
	do_fio(&c__1, nname + 80, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tloss[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblos[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___25.ciunit = outprt_1.jout;
	s_wsfe(&io___25);
	do_fio(&c__1, nname + 40, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&allmode_1.tgain[allmode_1.nrel - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	io___26.ciunit = outprt_1.jout;
	s_wsfe(&io___26);
	do_fio(&c__1, nname + 180, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&allmode_1.rgain[allmode_1.nrel - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	io___27.ciunit = outprt_1.jout;
	s_wsfe(&io___27);
	do_fio(&c__1, nname + 20, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.abps[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___28.ciunit = outprt_1.jout;
	s_wsfe(&io___28);
	do_fio(&c__1, nname + 30, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fslos[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___29.ciunit = outprt_1.jout;
	s_wsfe(&io___29);
	do_fio(&c__1, nname + 90, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fldst[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dbu[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___30.ciunit = outprt_1.jout;
	s_wsfe(&io___30);
	do_fio(&c__1, nname + 100, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sigpow[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&sigpw, (ftnlen)sizeof(real));
	e_wsfe();
	io___31.ciunit = outprt_1.jout;
	s_wsfe(&io___31);
	do_fio(&c__1, nname + 110, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sn[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	do_fio(&c__1, (char *)&son_1.sndb[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___32.ciunit = outprt_1.jout;
	s_wsfe(&io___32);
	do_fio(&c__1, nname + 120, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.prob[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.cprob[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___33.ciunit = outprt_1.jout;
	s_wsfe(&io___33);
	do_fio(&c__1, nname + 130, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.crel[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.snpr[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___34.ciunit = outprt_1.jout;
	s_wsfe(&io___34);
	do_fio(&c__1, nname + 140, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rely[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.reliab[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___35.ciunit = outprt_1.jout;
	s_wsfe(&io___35);
	do_fio(&c__1, nname + 150, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.spro[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.sprob[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___36.ciunit = outprt_1.jout;
	s_wsfe(&io___36);
	do_fio(&c__1, nname + 200, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tllow[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblosl[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___37.ciunit = outprt_1.jout;
	s_wsfe(&io___37);
	do_fio(&c__1, nname + 210, (ftnlen)10);
	i__1 = ist;
	for (im = 1; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tlhgh[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblosu[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
    } else {
	s_wsfi(&io___38);
	e_wsfi();
	s_wsfi(&io___39);
	e_wsfi();
	io___40.ciunit = outprt_1.jout;
	s_wsfe(&io___40);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hn[im - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, itemp + (im - 1 << 1), (ftnlen)2);
	}
	e_wsfe();
	io___41.ciunit = outprt_1.jout;
	s_wsfe(&io___41);
	do_fio(&c__1, nname, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.timed[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___42.ciunit = outprt_1.jout;
	s_wsfe(&io___42);
	do_fio(&c__1, nname + 10, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.b[im - 1], (ftnlen)sizeof(real));
	}
	e_wsfe();
	io___43.ciunit = outprt_1.jout;
	s_wsfe(&io___43);
	do_fio(&c__1, nname + 170, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hp[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	e_wsfe();
	io___44.ciunit = outprt_1.jout;
	s_wsfe(&io___44);
	do_fio(&c__1, nname + 80, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tloss[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___45.ciunit = outprt_1.jout;
	s_wsfe(&io___45);
	do_fio(&c__1, nname + 40, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___46.ciunit = outprt_1.jout;
	s_wsfe(&io___46);
	do_fio(&c__1, nname + 180, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___47.ciunit = outprt_1.jout;
	s_wsfe(&io___47);
	do_fio(&c__1, nname + 20, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.abps[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___48.ciunit = outprt_1.jout;
	s_wsfe(&io___48);
	do_fio(&c__1, nname + 30, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fslos[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___49.ciunit = outprt_1.jout;
	s_wsfe(&io___49);
	do_fio(&c__1, nname + 90, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fldst[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___50.ciunit = outprt_1.jout;
	s_wsfe(&io___50);
	do_fio(&c__1, nname + 100, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sigpow[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___51.ciunit = outprt_1.jout;
	s_wsfe(&io___51);
	do_fio(&c__1, nname + 110, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sn[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	e_wsfe();
	io___52.ciunit = outprt_1.jout;
	s_wsfe(&io___52);
	do_fio(&c__1, nname + 120, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.prob[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___53.ciunit = outprt_1.jout;
	s_wsfe(&io___53);
	do_fio(&c__1, nname + 130, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.crel[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___54.ciunit = outprt_1.jout;
	s_wsfe(&io___54);
	do_fio(&c__1, nname + 140, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rely[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___55.ciunit = outprt_1.jout;
	s_wsfe(&io___55);
	do_fio(&c__1, nname + 150, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.spro[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___56.ciunit = outprt_1.jout;
	s_wsfe(&io___56);
	do_fio(&c__1, nname + 200, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tllow[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___57.ciunit = outprt_1.jout;
	s_wsfe(&io___57);
	do_fio(&c__1, nname + 210, (ftnlen)10);
	for (im = 1; im <= 10; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tlhgh[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	outprt_1.lines += nadd;
	if (outprt_1.lines > outprt_1.linmax) {
	    outtop_();
	    outprt_1.lines = outprt_1.lintop[9] + nadd;
	}
	io___58.ciunit = outprt_1.jout;
	s_wsfe(&io___58);
	e_wsfe();
	io___59.ciunit = outprt_1.jout;
	s_wsfe(&io___59);
	e_wsfe();
	irem = ist - 10;
	ist1 = irem * 10 + 13;
	s_wsfi(&io___61);
	do_fio(&c__1, (char *)&ist1, (ftnlen)sizeof(integer));
	e_wsfi();
	s_wsfi(&io___62);
	do_fio(&c__1, (char *)&irem, (ftnlen)sizeof(integer));
	e_wsfi();
	s_wsfi(&io___63);
	do_fio(&c__1, (char *)&irem, (ftnlen)sizeof(integer));
	e_wsfi();
	io___64.ciunit = outprt_1.jout;
	s_wsfe(&io___64);
	e_wsfe();
	io___65.ciunit = outprt_1.jout;
	s_wsfe(&io___65);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hn[im - 1], (ftnlen)sizeof(real))
		    ;
	    do_fio(&c__1, itemp + (im - 1 << 1), (ftnlen)2);
	}
	do_fio(&c__1, (char *)&xnhp, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.mode + (*if__ - 1 << 1), (ftnlen)2);
	e_wsfe();
	io___66.ciunit = outprt_1.jout;
	s_wsfe(&io___66);
	do_fio(&c__1, nname, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.timed[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.delay[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___67.ciunit = outprt_1.jout;
	s_wsfe(&io___67);
	do_fio(&c__1, nname + 10, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.b[im - 1], (ftnlen)sizeof(real));
	}
	do_fio(&c__1, (char *)&son_1.angle[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___68.ciunit = outprt_1.jout;
	s_wsfe(&io___68);
	do_fio(&c__1, nname + 170, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.hp[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	do_fio(&c__1, (char *)&son_1.vhigh[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___69.ciunit = outprt_1.jout;
	s_wsfe(&io___69);
	do_fio(&c__1, nname + 80, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tloss[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblos[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___70.ciunit = outprt_1.jout;
	s_wsfe(&io___70);
	do_fio(&c__1, nname + 40, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&allmode_1.tgain[allmode_1.nrel - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	io___71.ciunit = outprt_1.jout;
	s_wsfe(&io___71);
	do_fio(&c__1, nname + 180, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rgain[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&allmode_1.rgain[allmode_1.nrel - 1], (ftnlen)
		sizeof(real));
	e_wsfe();
	io___72.ciunit = outprt_1.jout;
	s_wsfe(&io___72);
	do_fio(&c__1, nname + 20, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.abps[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___73.ciunit = outprt_1.jout;
	s_wsfe(&io___73);
	do_fio(&c__1, nname + 30, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fslos[im - 1], (ftnlen)sizeof(
		    real));
	}
	e_wsfe();
	io___74.ciunit = outprt_1.jout;
	s_wsfe(&io___74);
	do_fio(&c__1, nname + 90, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.fldst[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dbu[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___75.ciunit = outprt_1.jout;
	s_wsfe(&io___75);
	do_fio(&c__1, nname + 100, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sigpow[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&sigpw, (ftnlen)sizeof(real));
	e_wsfe();
	io___76.ciunit = outprt_1.jout;
	s_wsfe(&io___76);
	do_fio(&c__1, nname + 110, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.sn[im - 1], (ftnlen)sizeof(real))
		    ;
	}
	do_fio(&c__1, (char *)&son_1.sndb[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___77.ciunit = outprt_1.jout;
	s_wsfe(&io___77);
	do_fio(&c__1, nname + 120, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.prob[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.cprob[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___78.ciunit = outprt_1.jout;
	s_wsfe(&io___78);
	do_fio(&c__1, nname + 130, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.crel[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.snpr[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___79.ciunit = outprt_1.jout;
	s_wsfe(&io___79);
	do_fio(&c__1, nname + 140, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.rely[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.reliab[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___80.ciunit = outprt_1.jout;
	s_wsfe(&io___80);
	do_fio(&c__1, nname + 150, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.spro[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.sprob[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___81.ciunit = outprt_1.jout;
	s_wsfe(&io___81);
	do_fio(&c__1, nname + 200, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tllow[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblosl[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
	io___82.ciunit = outprt_1.jout;
	s_wsfe(&io___82);
	do_fio(&c__1, nname + 210, (ftnlen)10);
	i__1 = ist;
	for (im = 11; im <= i__1; ++im) {
	    do_fio(&c__1, (char *)&allmode_1.tlhgh[im - 1], (ftnlen)sizeof(
		    real));
	}
	do_fio(&c__1, (char *)&son_1.dblosu[*if__ - 1], (ftnlen)sizeof(real));
	e_wsfe();
    }
    r__1 = son_1.xnynois[*if__ - 1] + son_1.rneff[*if__ - 1];
    nrcnse = (real)r_nint(&r__1);
    io___84.ciunit = outprt_1.jout;
    s_wsfe(&io___84);
    do_fio(&c__1, (char *)&nrcnse, (ftnlen)sizeof(integer));
    do_fio(&c__1, (char *)&son_1.dbw[*if__ - 1], (ftnlen)sizeof(real));
    e_wsfe();
    io___85.ciunit = outprt_1.jout;
    s_wsfe(&io___85);
    do_fio(&c__1, (char *)&sigd_1.dsl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sigd_1.asm__, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&sigd_1.dsu, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ton_1.sls, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ton_1.ads, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ton_1.sus, (ftnlen)sizeof(real));
    e_wsfe();
    xrcnse = anois_1.rcnse + son_1.rneff[*if__ - 1];
    io___87.ciunit = outprt_1.jout;
    s_wsfe(&io___87);
    do_fio(&c__1, (char *)&anois_1.du, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&xrcnse, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anois_1.dl, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anois_1.sygu, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anois_1.sigm, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&anois_1.sygl, (ftnlen)sizeof(real));
    e_wsfe();
    io___88.ciunit = outprt_1.jout;
    s_wsfe(&io___88);
    do_fio(&c__1, (char *)&don_1.d90r, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&don_1.d50r, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&don_1.d10r, (ftnlen)sizeof(real));
    e_wsfe();
    io___89.ciunit = outprt_1.jout;
    s_wsfe(&io___89);
    do_fio(&c__1, (char *)&don_1.d90s, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&don_1.d50s, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&don_1.d10s, (ftnlen)sizeof(real));
    e_wsfe();
/* L625: */
    return 0;
} /* outall_ */

