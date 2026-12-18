/* ./voacapw/outtop.f -- translated by f2c (version 20200916).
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
    integer idistance, ndistance, ihr;
} cdistance_;

#define cdistance_1 cdistance_

struct {
    integer ntime;
} ctime_;

#define ctime_1 ctime_

struct {
    char model[8];
} cmodel_;

#define cmodel_1 cmodel_

struct {
    char coeff[4];
} ccoeff_;

#define ccoeff_1 ccoeff_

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
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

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

struct {
    real sun[24]	/* was [2][12] */;
    integer month;
} ssp_;

#define ssp_1 ssp_

struct {
    integer iday;
} cday_;

#define cday_1 cday_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* Table of constant values */

static integer c__1 = 1;
static integer c__2 = 2;

/* ###outtop.for */
/* Subroutine */ int outtop_(void)
{
    /* Initialized data */

    static char mform[1] = "\f";

    /* Format strings */
    static char fmt_1500[] = "(a1,5x,a4,\002 Coefficients\002,8x,a1,\002METH"
	    "OD\002,i3,1x,a8,\002 L \002,a8,\002  PAGE\002,i4,/)";
    static char fmt_1501[] = "(a1,5x,a4,\002 Coeff(Daily)\002,8x,a1,\002METH"
	    "OD\002,i3,1x,a8,\002 L \002,a8,\002  PAGE\002,i4,/)";
    static char fmt_1502[] = "(2x,a3,3x,a5,10x,\002SSN = \002,f4.0,16x,\002M"
	    "inimum Angle=\002,f6.3,\002 degrees\002)";
    static char fmt_1503[] = "(2x,a3,\002,\002,i2.2,a5,10x,\002SSN = \002,f4"
	    ".0,16x,\002Minimum Angle=\002,f6.3,\002 degrees\002)";
    static char fmt_1504[] = "(2x,4a10,2x,\002AZIMUTHS\002,2x,a6,2x,\002N. M"
	    "I.\002,6x,\002KM\002)";
    static char fmt_1506[] = "(f7.2,1x,a1,f8.2,1x,a1,\002 - \002,f5.2,1x,a1,"
	    "f8.2,1x,a1,f10.2,f8.2,f10.1,f9.1)";
    static char fmt_1520[] = "(2x,a4,i3,\002-\002,i2,1x,a10,\002[\002,a21"
	    ",\002] Az=\002,f5.1,\002 OFFaz=\002,f5.1,f8.3,\002kW\002)";
    static char fmt_1514[] = "(2x,\0023 MHz NOISE = \002,f6.1,\002 dBW     R"
	    "EQ. REL = \002,i2,\002%    REQ. SNR =\002,f5.1,\002 dB\002)";
    static char fmt_1516[] = "(2x,\002MULTIPATH POWER TOLERANCE = \002,f4.1"
	    ",\002 dB   \002,\002MULTIPATH DELAY TOLERANCE = \002,f6.3,\002 ms"
	    "\002)";

    /* System generated locals */
    integer i__1, i__2, i__3;
    real r__1, r__2, r__3, r__4;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer i_nint(real *);

    /* Local variables */
    static integer i__, knt;
    static char path[6];
    static integer meth;
    static char itop[1];
    static real gcdnmi;

    /* Fortran I/O blocks */
    static cilist io___5 = { 0, 0, 0, fmt_1500, 0 };
    static cilist io___6 = { 0, 0, 0, fmt_1501, 0 };
    static cilist io___7 = { 0, 0, 0, fmt_1502, 0 };
    static cilist io___8 = { 0, 0, 0, fmt_1503, 0 };
    static cilist io___10 = { 0, 0, 0, fmt_1504, 0 };
    static cilist io___12 = { 0, 0, 0, fmt_1506, 0 };
    static cilist io___14 = { 0, 0, 0, fmt_1520, 0 };
    static cilist io___15 = { 0, 0, 0, fmt_1520, 0 };
    static cilist io___16 = { 0, 0, 0, fmt_1514, 0 };
    static cilist io___17 = { 0, 0, 0, fmt_1516, 0 };


/* --------------------------------- */

/*     THIS ROUTINE OUTPUTS THE HEADER INFORMATION WHICH INCLUDES THE */
/*     METHOD, VERSION NUMBER OF THE PROGRAM AND PAGE NUMBER. OTHER */
/*     OUTPUT CONSISTS OF THE USER DEFINED INPUT INFORMATION AND DEPENDS */
/*     ON THE METHOD. SUBROUTINE SETOUT SETS THE LINES TO BE OUTPUT IN AN */
/*     ARRAY CALLED LINTOP(I) WHERE THE INDEX REFERS TO THE FOLLOWING */
/*     =1 OUTPUT MONTH, YEAR AND SUNSPOT NUMBER & MINIMUM TAKE-OFF ANGLE */
/*     =2 OUTPUT INFORMATION ON "LABEL" CONTROL CARD */
/*     =3 OUTPUT TRANSMITTER AND RECEIVER INFORMATION CONSISTING OF */
/*        COORDINATES, AZIMUTH AND GREAT CIRCLE DISTANCE */
/*     =4 OUTPUT TRANSMITTER ANTENNA INFORMATION & OUTPUT POWER */
/*     =5 OUTPUT RECEIVER ANTENNA INFORMATION */
/*     =6 3 MHZ MAN-MADE NOISE, REQUIRED RELIABILITY AND REQUIRED SNR */
/*     =7 OUTPUT THE MULTIPATH POWER TOLERANCE AND DELAY TIME TOLERANCE */

/* ---- converted from module cversn ---- */
/* jw      common /CVERSN/ VERSN */
/* jw         character VERSN*8 */
    if (cdistance_1.ndistance != 1) {
/*  only test if distance plot */
	if (cdistance_1.idistance != 1 || cdistance_1.ihr != 1) {
	    return 0;
	}
    }
    if (ctime_1.ntime != 0 && cdistance_1.ihr != 1) {
	return 0;
    }
    outprt_1.jout = files_1.luo;
    knt = 0;
/* .....INCREMENT PAGE NUMBER */
    ++outprt_1.lpages;
    *(unsigned char *)itop = '~';
    if (time_1.jtx != 1) {
	*(unsigned char *)itop = ' ';
    }
    meth = ion_1.method;
    if (contrl_1.mspec == 121) {
	meth = 30;
    }
    if (cday_1.iday == 0) {
	io___5.ciunit = outprt_1.jout;
	s_wsfe(&io___5);
	do_fio(&c__1, mform, (ftnlen)1);
	do_fio(&c__1, ccoeff_1.coeff, (ftnlen)4);
	do_fio(&c__1, itop, (ftnlen)1);
	do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	do_fio(&c__1, cmodel_1.model, (ftnlen)8);
	do_fio(&c__1, cversn_1.versn, (ftnlen)8);
	do_fio(&c__1, (char *)&outprt_1.lpages, (ftnlen)sizeof(integer));
	e_wsfe();
    } else {
	io___6.ciunit = outprt_1.jout;
	s_wsfe(&io___6);
	do_fio(&c__1, mform, (ftnlen)1);
	do_fio(&c__1, "URSI", (ftnlen)4);
	do_fio(&c__1, itop, (ftnlen)1);
	do_fio(&c__1, (char *)&meth, (ftnlen)sizeof(integer));
	do_fio(&c__1, cmodel_1.model, (ftnlen)8);
	do_fio(&c__1, cversn_1.versn, (ftnlen)8);
	do_fio(&c__1, (char *)&outprt_1.lpages, (ftnlen)sizeof(integer));
	e_wsfe();
    }
    if (outprt_1.lintop[0] > 0 && ssp_1.month > 0) {
	if (cday_1.iday <= 0) {
	    io___7.ciunit = outprt_1.jout;
	    s_wsfe(&io___7);
	    do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	    do_fio(&c__1, alpha_1.nyear, (ftnlen)5);
	    do_fio(&c__1, (char *)&don_1.ssn, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&don_1.amind, (ftnlen)sizeof(real));
	    e_wsfe();
	} else {
	    io___8.ciunit = outprt_1.jout;
	    s_wsfe(&io___8);
	    do_fio(&c__1, alpha_1.imon + (ssp_1.month - 1) * 3, (ftnlen)3);
	    do_fio(&c__1, (char *)&cday_1.iday, (ftnlen)sizeof(integer));
	    do_fio(&c__1, alpha_1.nyear, (ftnlen)5);
	    do_fio(&c__1, (char *)&don_1.ssn, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&don_1.amind, (ftnlen)sizeof(real));
	    e_wsfe();
	}
    }
    s_copy(path, "    ", (ftnlen)6, (ftnlen)4);
    if (ion_1.npsl != 0) {
	s_copy(path, "<Long>", (ftnlen)6, (ftnlen)6);
    }
    if (outprt_1.lintop[1] > 0) {
	io___10.ciunit = outprt_1.jout;
	s_wsfe(&io___10);
	do_fio(&c__2, alpha_1.itran, (ftnlen)10);
	do_fio(&c__2, alpha_1.ircvr, (ftnlen)10);
	do_fio(&c__1, path, (ftnlen)6);
	e_wsfe();
    }
    if (outprt_1.lintop[2] > 0) {
	gcdnmi = don_1.gcdkm * .54f;
	*(unsigned char *)alpha_1.itlat = 'N';
	*(unsigned char *)alpha_1.itlong = 'E';
	*(unsigned char *)alpha_1.irlat = 'N';
	*(unsigned char *)alpha_1.irlong = 'E';
	if (don_1.tlatd < 0.f) {
	    *(unsigned char *)alpha_1.itlat = 'S';
	}
	if (don_1.tlongd < 0.f) {
	    *(unsigned char *)alpha_1.itlong = 'W';
	}
	if (don_1.rlatd < 0.f) {
	    *(unsigned char *)alpha_1.irlat = 'S';
	}
	if (don_1.rlongd < 0.f) {
	    *(unsigned char *)alpha_1.irlong = 'W';
	}
	io___12.ciunit = outprt_1.jout;
	s_wsfe(&io___12);
	r__1 = abs(don_1.tlatd);
	do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.itlat, (ftnlen)1);
	r__2 = abs(don_1.tlongd);
	do_fio(&c__1, (char *)&r__2, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.itlong, (ftnlen)1);
	r__3 = abs(don_1.rlatd);
	do_fio(&c__1, (char *)&r__3, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.irlat, (ftnlen)1);
	r__4 = abs(don_1.rlongd);
	do_fio(&c__1, (char *)&r__4, (ftnlen)sizeof(real));
	do_fio(&c__1, alpha_1.irlong, (ftnlen)1);
	do_fio(&c__1, (char *)&don_1.btrd, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&don_1.brtd, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&gcdnmi, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&don_1.gcdkm, (ftnlen)sizeof(real));
	e_wsfe();
    }
/* ***************************************************************** */
    if (outprt_1.lintop[3] > 0) {
	i__1 = cantenna_1.numants;
	for (i__ = 1; i__ <= i__1; ++i__) {
/*  TRANSMITTER (with power) */
	    if (cantenna_1.iats[i__ - 1] != 1) {
		goto L50;
	    }
	    io___14.ciunit = files_1.luo;
	    s_wsfe(&io___14);
	    do_fio(&c__1, "XMTR", (ftnlen)4);
	    i__2 = i_nint(&cantenna_1.xfqs[i__ - 1]);
	    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	    i__3 = i_nint(&cantenna_1.xfqe[i__ - 1]);
	    do_fio(&c__1, (char *)&i__3, (ftnlen)sizeof(integer));
	    do_fio(&c__1, cantenna_1.anttype + (i__ - 1) * 10, (ftnlen)10);
	    do_fio(&c__1, cantenna_1.antfile + (i__ - 1) * 24, (ftnlen)21);
	    do_fio(&c__1, (char *)&cantenna_1.beammain[i__ - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&cantenna_1.offazim[i__ - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&pantenna_1.pwrkw[i__ - 1], (ftnlen)sizeof(
		    real));
	    e_wsfe();
	    ++knt;
L50:
	    ;
	}
    }
    if (outprt_1.lintop[4] > 0) {
	i__1 = cantenna_1.numants;
	for (i__ = 1; i__ <= i__1; ++i__) {
/*  RECEIVER (no power) */
	    if (cantenna_1.iats[i__ - 1] != 2) {
		goto L55;
	    }
	    io___15.ciunit = files_1.luo;
	    s_wsfe(&io___15);
	    do_fio(&c__1, "RCVR", (ftnlen)4);
	    i__2 = i_nint(&cantenna_1.xfqs[i__ - 1]);
	    do_fio(&c__1, (char *)&i__2, (ftnlen)sizeof(integer));
	    i__3 = i_nint(&cantenna_1.xfqe[i__ - 1]);
	    do_fio(&c__1, (char *)&i__3, (ftnlen)sizeof(integer));
	    do_fio(&c__1, cantenna_1.anttype + (i__ - 1) * 10, (ftnlen)10);
	    do_fio(&c__1, cantenna_1.antfile + (i__ - 1) * 24, (ftnlen)21);
	    do_fio(&c__1, (char *)&cantenna_1.beammain[i__ - 1], (ftnlen)
		    sizeof(real));
	    do_fio(&c__1, (char *)&cantenna_1.offazim[i__ - 1], (ftnlen)
		    sizeof(real));
	    e_wsfe();
	    ++knt;
L55:
	    ;
	}
    }
/* ***************************************************************** */
/* L161: */
    if (outprt_1.lintop[5] > 0) {
	io___16.ciunit = outprt_1.jout;
	s_wsfe(&io___16);
	r__1 = -ton_1.znoise;
	do_fio(&c__1, (char *)&r__1, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&ion_1.lufp, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&don_1.rsn, (ftnlen)sizeof(real));
	e_wsfe();
    }
    if (outprt_1.lintop[6] > 0) {
	io___17.ciunit = outprt_1.jout;
	s_wsfe(&io___17);
	do_fio(&c__1, (char *)&don_1.pmp, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&don_1.dmp, (ftnlen)sizeof(real));
	e_wsfe();
    }
    outprt_1.lines = outprt_1.lintop[14] + knt;
    return 0;
} /* outtop_ */

