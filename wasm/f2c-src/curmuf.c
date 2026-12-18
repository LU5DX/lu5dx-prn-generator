/* ./voacapw/curmuf.f -- translated by f2c (version 20200916).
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
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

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
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real clat[5], clong[5], glat[5], rd[5], fi[15]	/* was [3][5] */, yi[
	    15]	/* was [3][5] */, hi[15]	/* was [3][5] */, hprim[150]	
	    /* was [30][5] */, htrue[150]	/* was [30][5] */, fvert[150]	
	    /* was [30][5] */;
    integer km, kfx;
    real afac[150]	/* was [30][5] */, htr[150]	/* was [50][3] */, 
	    fnsq[150]	/* was [50][3] */;
} ron_;

#define ron_1 ron_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

/* Table of constant values */

static integer c__3 = 3;
static integer c__1 = 1;

/* ###curmuf.for */
/* Subroutine */ int curmuf_(void)
{
    extern /* Subroutine */ int curmuf_alex__(void), curmuf_orig__(void);

/* *********************************************** */
/*          Alex Shovkoplyas made some changes to: */
/*             curmuf */
/*             seltxr */
/*             settxr */
/*             sigdis */
/*          Normally if the version (..\database\version.w32) */
/*             is yy.mmddW then the original version is used. */
/*                yy.mmddA then Alex's version is used. */
/*                yy.mmdda then Alex's version is used with IONCAP absorption. */
/* *********************************************** */
/* ---- converted from module cversn ---- */
/* jw      common /CVERSN/ VERSN */
/* jw      character VERSN*8 */
    if (*(unsigned char *)&cversn_1.versn[7] == 'A' || *(unsigned char *)&
	    cversn_1.versn[7] == 'a') {
	curmuf_alex__();
/*  use Alex's modified version */
    } else {
	curmuf_orig__();
/*  use original version */
    }
    return 0;
} /* curmuf_ */

/* -------------------------------- */
/* Subroutine */ int curmuf_orig__(void)
{
    /* Initialized data */

    static real fqdel = .1f;
    static integer nfq = 4;
    static real ae = .5f;
    static real a1 = .5f;
    static real a2 = .5f;
    static real dzf = 2e3f;
    static real bex = 9.5f;

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal), exp(doublereal), cos(doublereal), asin(
	    doublereal), sin(doublereal), atan(doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static real a;
    static integer k, kr, kt, ks;
    static real hp2, hp1, ht1, ht2, fx1, fx2, xt1, xt2, del, hpe, fxe, hte, 
	    phe, xte, psi;
    extern real pen_(integer *, integer *, real *);
    static real xhp, sph, sig, hop, esd;
    static integer ksx;
    static real xes, del1, del2, fob1, fob2, hpx1, hpx2, hpy2, hpy1, cdel, 
	    dele, beta, dels, tdel, cpsi, sphe, tanp, secp, spsi, xfsq, freq, 
	    zdif, sigb, sigz;
    static integer ntry;
    static real xmut;
    extern /* Subroutine */ int f2dis_(real *, real *, real *, real *, real *,
	     real *);
    extern real bendy_(integer *, integer *, real *);
    extern /* Subroutine */ int gethp_(real *, real *, real *);
    static integer nhops;
    static real tdelx, secpx, fzero, xhops, dummy1, dummy2, dummy3;
    extern /* Subroutine */ int lecden_(integer *);

    /* Fortran I/O blocks */
    static cilist io___45 = { 0, 99, 0, "(A,I2,3(A,F8.2))", 0 };
    static cilist io___56 = { 0, 99, 0, "(A,I2,3(A,F8.2))", 0 };


/* -------------------------------- */

/*     THIS ROUTINE CALCULATES MUF FOR ALL LAYERS AND CIRCUIT MUF (NO ES) */
/*     MUF FACTORS ARE COMPUTED USING COMPLETE ELECTRON DENSITY PROFILES */

    kt = 1;
    if ((i__1 = ron_1.kfx - 2) < 0) {
	goto L100;
    } else if (i__1 == 0) {
	goto L105;
    } else {
	goto L110;
    }
/*     RECEIVER SITE SAMPLE AREA */
L100:
    kr = 1;
    goto L115;
L105:
    kr = 2;
    goto L115;
L110:
    kr = 3;
L115:
/*  SELECT CONTROLING SAMPLE AREA. */
    if ((i__1 = kr - 2) < 0) {
	goto L125;
    } else if (i__1 == 0) {
	goto L120;
    } else {
	goto L130;
    }
L120:
    if (ron_1.fi[kt * 3 - 3] - ron_1.fi[kr * 3 - 3] <= 0.f) {
	goto L125;
    } else {
	goto L135;
    }
L125:
    ks = kt;
    goto L140;
/*    THE 0.01 MUST AGREE WITH SELMOD */
L130:
    if ((r__1 = ron_1.fi[kt * 3 - 1] - ron_1.fi[kr * 3 - 1], abs(r__1)) - 
	    .01f <= 0.f) {
	goto L120;
    } else {
	goto L132;
    }
L132:
    if ((r__1 = ron_1.fi[kt * 3 - 1] - ron_1.fi[kr * 3 - 1]) < 0.f) {
	goto L125;
    } else if (r__1 == 0) {
	goto L120;
    } else {
	goto L135;
    }
L135:
    ks = kr;
L140:
/*  CALCULATE ELECTRON DENSITY PROFILE. */
    lecden_(&ks);
/*  TANGENT FREQUENCIES */
    xte = 1.f / (real)sqrt((real)(ae * ron_1.yi[ks * 3 - 3] / ron_1.hi[ks * 3 
	    - 3] + 1.f));
    fxe = xte * ron_1.fi[ks * 3 - 3];
    fx1 = 0.f;
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L150;
    } else {
	goto L145;
    }
L145:
    xt1 = 1.f / (real)sqrt((real)(a1 * ron_1.yi[ks * 3 - 2] / ron_1.hi[ks * 3 
	    - 2] + 1.f));
    fx1 = xt1 * ron_1.fi[ks * 3 - 2];
L150:
    xt2 = 1.f / (real)sqrt((real)(a2 * ron_1.yi[ks * 3 - 1] / ron_1.hi[ks * 3 
	    - 1] + 1.f));
    fx2 = xt2 * ron_1.fi[ks * 3 - 1];
/* FORCE F2MUF TO APPROACH MUF(0) */
    if (don_1.gcdkm - dzf >= 0.f) {
	goto L147;
    } else {
	goto L146;
    }
L146:
    a = 1.f / xt2 - 1.f;
    beta = a * (real)exp((real)(-bex * don_1.gcdkm / dzf)) + 1.f;
    fx2 = beta * fx2;
    xt2 *= beta;
L147:

/*  ELAYER MUF */

/*  CALCULATE TRUE AND VIRTUAL HEIGHT */
    if (mfac_1.iedp >= 0) {
	goto L160;
    } else {
	goto L155;
    }
L155:
    gethp_(&fxe, &hpe, &hte);
    goto L165;
/* .....EQUIVALENT RESULT TO CALL OF SUBROUTINE GETHP FOR E LAYER */
/* .....PARAMETERS OF 110 AND 20 */
L160:
    hte = 104.25f;
    hpe = 125.3f;
L165:
    dele = max(0.f,don_1.amind);
    del = dele * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hpe)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    psi = don_1.gcdkm / (con_1.rz * 2.f);
    xhops = (real) (nhops + 1);
    psi /= xhops;
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
    tanp = spsi / (1.f - cpsi + hpe / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + hte);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    mufs_1.emuf[time_1.it - 1] = fxe * secp;
    dele = del * con_1.r2d;
/* .....DISTRIBUTION FOR E LAYER MUF */
/* Computing MAX */
    r__1 = .01f, r__2 = mufs_1.emuf[time_1.it - 1] * .1f;
    mufs_1.sigl[0] = max(r__1,r__2);
    mufs_1.sigu[0] = mufs_1.sigl[0];
/* .....DELMUF(1) IS THE ANGLE FOR THE E LAYER */
/* .....HPMUF(1) IS THE VIRTUAL HEIGHT FOR THE E LAYER */
/* .....HTMUF(1) IS THE TRUE HEIGHT FOR THE E LAYER */
/* .....FVMUF(1) IS THE EQUIVALENT VERTICAL FREQUENCY FOR THE E LAYER */
/* .....AFMUF(1) IS THE DEVIATIVE LOSS FACTOR FOR THE E LAYER */
/* .....NHOPMF(1) IS THE NUMBER OF HOPS FOR THE E LAYER */
/* .....YFOT(1) IS THE LOWER DECILE FOR THE E LAYER */
/* .....YHPF(1) IS THE UPPER DECILE FOR THE E LAYER */
/* .....YMUF(1) IS THE MEDIAN FOR THE E LAYER */
/* .....NOTE THAT THE SAME VARIABLES WITH INCREASING SUBSCRIPTS DENOTE THE */
/* .....E LAYER (SUBSCRIPT=1), F1 LAYER (SUBSCRIPT=2), F2 LAYER */
/* .....(SUBSCRIPT=3), AND ES SPORADIC E LAYER (SUBSCRIPT=4) */
    mufs_1.delmuf[0] = dele;
    mufs_1.hpmuf[0] = hpe;
    mufs_1.htmuf[0] = hte;
    mufs_1.fvmuf[0] = fxe;
    mufs_1.afmuf[0] = 0.f;
    mufs_1.nhopmf[0] = xhops;
    mufs_1.yfot[0] = mufs_1.emuf[time_1.it - 1] - mufs_1.sigl[0] * 1.28f;
    mufs_1.yhpf[0] = mufs_1.emuf[time_1.it - 1] + mufs_1.sigu[0] * 1.28f;
    mufs_1.ymuf[0] = mufs_1.emuf[time_1.it - 1];

/* F2  LAYER MUF */

/* CALCULATE TRUE AND VIRTUAL HEIGHTS */
    if (mfac_1.iedp >= 0) {
	goto L175;
    } else {
	goto L170;
    }
L170:
    gethp_(&fx2, &hp2, &ht2);
    goto L180;
/* .....PARABOLIC E AND F2 LAYERS */
L175:
    ht2 = ron_1.hi[ks * 3 - 1] - ron_1.yi[ks * 3 - 1] + ron_1.yi[ks * 3 - 1] *
	     (1.f - (real)sqrt((real)(1.f - xt2 * xt2)));
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L176;
    } else {
	goto L170;
    }
L176:
    hp2 = ron_1.hi[ks * 3 - 1] - ron_1.yi[ks * 3 - 1] + (real)bendy_(&c__3, &
	    ks, &fx2) + ((real)pen_(&c__1, &ks, &fx2) - ron_1.yi[ks * 3 - 3] *
	     2.f);
L180:
    del2 = max(0.f,don_1.amind);
    del = del2 * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hp2)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    xhops = (real) (nhops + 1);
    psi = don_1.gcdkm / (con_1.rz * 2.f * xhops);
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
/*  DEL2 IS TOO SMALL. */
    tanp = spsi / (1.f - cpsi + hp2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht2);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob1 = fx2 * secp;
    ntry = 0;
    fob2 = fob1;
    xhp = (hp2 - ht2) / con_1.rz;
/* -------------fjr-------------------------begin iteration for F2MUF, HPX2 */
/* -------------fjr----------allows 4 tries to obtain epsilon of 0.1 */
L190:
    fob1 = fob2;
/* .....CORRECTION TO MARTYN"S THEOREM */
    xmut = sphe * sphe;
    xfsq = fob1 * fob1 / (ron_1.fi[ks * 3 - 1] * ron_1.fi[ks * 3 - 1]);
    sph = xfsq * xmut * xhp * (ht2 + (con_1.rz + ht2) * 2.f * xhp);
/* .....SPH=amin1(SPH,60.) */
/*  CORRECTED VIRTUAL HEIGHT. */
    hpx2 = hp2 + sph;
    tanp = spsi / (1.f - cpsi + hpx2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht2);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob2 = fx2 * secp;
    hpx1 = hpx2;
    ++ntry;
    if ((inform_1.info & 8) > 0) {
	s_wsfe(&io___45);
	do_fio(&c__1, " \"CURMUF\"  F2-LAYER  NTRY=", (ftnlen)26);
	do_fio(&c__1, (char *)&ntry, (ftnlen)sizeof(integer));
	do_fio(&c__1, "  HP=", (ftnlen)5);
	do_fio(&c__1, (char *)&hp2, (ftnlen)sizeof(real));
	do_fio(&c__1, "  MARTYN CORR=", (ftnlen)14);
	do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	do_fio(&c__1, "  FOB=", (ftnlen)6);
	do_fio(&c__1, (char *)&fob2, (ftnlen)sizeof(real));
	e_wsfe();
    }
/* .....CORRECTION TO HPX2 IS SUFFICIENT */
    if ((r__1 = fob2 - fob1, abs(r__1)) - fqdel <= 0.f) {
	goto L200;
    } else {
	goto L195;
    }
L195:
    if (nfq - ntry >= 0) {
	goto L190;
    } else {
	goto L200;
    }
/* -------------------------fjr---------------end iteration for F2MUF, HPX2 */
L200:
    mufs_1.f2muf[time_1.it - 1] = fob2;
    del2 = del * con_1.r2d;
/* .....MULTIPLY BY ANY VALUE LESS THAN ONE */
    freq = mufs_1.f2muf[time_1.it - 1] * .9f;
/* .....OBTAIN THE F2 MUF DISTRIBUTION FROM THE F2 M(3000) TABLES */
    dummy1 = mufs_1.f2muf[time_1.it - 1];
    dummy2 = ron_1.clat[ks - 1];
    dummy3 = geog_1.clck[ks - 1];
    f2dis_(&dummy1, &don_1.ssn, &dummy2, &freq, &dummy3, &sig);
    mufs_1.sigl[2] = max(.01f,sig);
    freq = mufs_1.f2muf[time_1.it - 1] * 1.1f;
    dummy1 = mufs_1.f2muf[time_1.it - 1];
    dummy2 = ron_1.clat[ks - 1];
    dummy3 = geog_1.clck[ks - 1];
    f2dis_(&dummy1, &don_1.ssn, &dummy2, &freq, &dummy3, &sig);
    mufs_1.sigu[2] = max(.01f,sig);
    mufs_1.delmuf[2] = del2;
    mufs_1.hpmuf[2] = hpx2;
    mufs_1.htmuf[2] = ht2;
    mufs_1.fvmuf[2] = fx2;
    mufs_1.afmuf[2] = 0.f;
    mufs_1.nhopmf[2] = xhops;
    mufs_1.yfot[2] = mufs_1.f2muf[time_1.it - 1] - mufs_1.sigl[2] * 1.28f;
    mufs_1.ymuf[2] = mufs_1.f2muf[time_1.it - 1];
    mufs_1.yhpf[2] = mufs_1.f2muf[time_1.it - 1] + mufs_1.sigu[2] * 1.28f;
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L210;
    } else {
	goto L215;
    }
/* .....SET F1 TO E WHEN THERE IS NO F1 PRESENT */
L210:
    mufs_1.f1muf[time_1.it - 1] = mufs_1.emuf[time_1.it - 1];
    mufs_1.sigl[1] = mufs_1.sigl[0];
    mufs_1.sigu[1] = mufs_1.sigu[0];
    mufs_1.delmuf[1] = mufs_1.delmuf[0];
    mufs_1.hpmuf[1] = mufs_1.hpmuf[0];
    mufs_1.htmuf[1] = mufs_1.htmuf[0];
    mufs_1.fvmuf[1] = mufs_1.fvmuf[0];
    mufs_1.afmuf[1] = mufs_1.afmuf[0];
    mufs_1.nhopmf[1] = mufs_1.nhopmf[0];
    mufs_1.yfot[1] = mufs_1.yfot[0];
    mufs_1.ymuf[1] = mufs_1.ymuf[0];
    mufs_1.yhpf[1] = mufs_1.yhpf[0];
    goto L240;

/*  F1 LAYER MUF */

L215:
    gethp_(&fx1, &hp1, &ht1);
    del1 = max(0.f,don_1.amind);
    del = del1 * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hp1)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    psi = don_1.gcdkm / (con_1.rz * 2.f);
    xhops = (real) (nhops + 1);
    psi /= xhops;
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
    tanp = spsi / (1.f - cpsi + hp1 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht1);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob1 = fx1 * secp;
    ntry = 0;
    fob2 = fob1;
    xhp = (hp1 - ht1) / con_1.rz;
/* -------------fjr-------------------------begin iteration for F1MUF, HPF1 */
/* -------------fjr----------allows 4 tries to obtain epsilon of 0.1 */
L225:
    fob1 = fob2;
    xfsq = fob1 * fob1 / (ron_1.fi[ks * 3 - 2] * ron_1.fi[ks * 3 - 2]);
    xmut = sphe * sphe;
    sph = xfsq * xmut * xhp * (ht1 + (con_1.rz + ht1) * 2.f * xhp);
/* .....SPH=amin1(SPH,60.) */
    hpy2 = hp1 + sph;
    tanp = spsi / (1.f - cpsi + hpy2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht1);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob2 = fx1 * secp;
    ++ntry;
    hpy1 = hpy2;
    if ((inform_1.info & 8) > 0) {
	s_wsfe(&io___56);
	do_fio(&c__1, " \"CURMUF\"  F1-LAYER  NTRY=", (ftnlen)26);
	do_fio(&c__1, (char *)&ntry, (ftnlen)sizeof(integer));
	do_fio(&c__1, "  HP=", (ftnlen)5);
	do_fio(&c__1, (char *)&hp1, (ftnlen)sizeof(real));
	do_fio(&c__1, "  MARTYN CORR=", (ftnlen)14);
	do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	do_fio(&c__1, "  FOB=", (ftnlen)6);
	do_fio(&c__1, (char *)&fob2, (ftnlen)sizeof(real));
	e_wsfe();
    }
    if ((r__1 = fob2 - fob1, abs(r__1)) - fqdel <= 0.f) {
	goto L235;
    } else {
	goto L230;
    }
L230:
    if (nfq - ntry >= 0) {
	goto L225;
    } else {
	goto L235;
    }
/* -------------------------fjr---------------end iteration for F1MUF, HPF1 */
L235:
    mufs_1.f1muf[time_1.it - 1] = fob2;
    del1 = del * con_1.r2d;
/* Computing MAX */
    r__1 = .01f, r__2 = mufs_1.f1muf[time_1.it - 1] * .1f;
    mufs_1.sigl[1] = max(r__1,r__2);
    mufs_1.sigu[1] = mufs_1.sigl[1];
    mufs_1.delmuf[1] = del1;
    mufs_1.hpmuf[1] = hpy2;
    mufs_1.htmuf[1] = ht1;
    mufs_1.fvmuf[1] = fx1;
    mufs_1.afmuf[1] = 0.f;
    mufs_1.nhopmf[1] = xhops;
    mufs_1.yfot[1] = mufs_1.f1muf[time_1.it - 1] - mufs_1.sigl[1] * 1.28f;
    mufs_1.ymuf[1] = mufs_1.f1muf[time_1.it - 1];
    mufs_1.yhpf[1] = mufs_1.f1muf[time_1.it - 1] + mufs_1.sigu[1] * 1.28f;
L240:

/*  SPORADIC E MUF, PROB. OF REFLECTION = 0.5. */

    dels = max(0.f,don_1.amind);
    mufs_1.esmuf[time_1.it - 1] = 1e3f;
    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
	if (es_1.fs[k * 3 - 2] <= 0.f) {
	    goto L270;
	} else {
	    goto L260;
	}
L260:
	del = dels * con_1.d2r;
	phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + 
		es_1.hs[k - 1])));
	nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
	hop = (real) (nhops + 1);
	psi = don_1.gcd * .5f / hop;
	tdel = ((real)cos(psi) - con_1.rz / (con_1.rz + es_1.hs[k - 1])) / (
		real)sin(psi);
	cdel = 1.f / (real)sqrt((real)(tdel * tdel + 1.f));
	sphe = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
	esd = es_1.fs[k * 3 - 2] * secp;
	if (mufs_1.esmuf[time_1.it - 1] - esd <= 0.f) {
	    goto L270;
	} else {
	    goto L265;
	}
L265:
	mufs_1.esmuf[time_1.it - 1] = esd;
	ksx = k;
	tdelx = tdel;
	secpx = secp;
L270:
	;
    }
    if (mufs_1.esmuf[time_1.it - 1] - 1e3f >= 0.f) {
	goto L271;
    } else {
	goto L272;
    }
L271:
    mufs_1.delmuf[3] = 0.f;
    mufs_1.hpmuf[3] = 0.f;
    mufs_1.htmuf[3] = 0.f;
    mufs_1.fvmuf[3] = 0.f;
    mufs_1.afmuf[3] = 0.f;
    mufs_1.nhopmf[3] = 0.f;
    mufs_1.yfot[3] = 0.f;
    mufs_1.ymuf[3] = 0.f;
    mufs_1.yhpf[3] = 0.f;
    mufs_1.sigl[3] = 0.f;
    mufs_1.sigu[3] = 0.f;
    mufs_1.esmuf[time_1.it - 1] = 0.f;
    goto L274;
L272:
    mufs_1.delmuf[3] = (real)atan(tdelx) * con_1.r2d;
    mufs_1.hpmuf[3] = es_1.hs[ksx - 1];
    mufs_1.htmuf[3] = mufs_1.hpmuf[3];
    mufs_1.fvmuf[3] = es_1.fs[ksx * 3 - 2];
    mufs_1.afmuf[3] = 0.f;
    mufs_1.nhopmf[3] = hop;
    mufs_1.ymuf[3] = mufs_1.esmuf[time_1.it - 1];
/* .....FS IS ES OR E CRITICAL FREQUENCY */
    xes = ron_1.fi[ks * 3 - 3] - es_1.fs[ksx * 3 - 3];
    zdif = .1f;
    fzero = .1f;
/* .....UPPER STANDARD DEVIATION (LOWER FROM MAPS) */
    mufs_1.sigu[3] = (es_1.fs[ksx * 3 - 1] - es_1.fs[ksx * 3 - 2]) / 1.28f;
    sigb = (es_1.fs[ksx * 3 - 2] - es_1.fs[ksx * 3 - 3]) / 1.28f;
    sigz = (es_1.fs[ksx * 3 - 2] - fzero) / 3.1f;
/* .....MAXIMUM LOWER - WANT PROB .GT. .001 FOR F .GT. FZERO */
    if (xes + zdif >= 0.f) {
	goto L320;
    } else {
	goto L315;
    }
/* .....IF LOWER DECILE IS A REGULAR E USE THE UPPER DECILE */
L315:
    mufs_1.sigl[3] = sigb;
    goto L335;
L320:
    if (xes - zdif >= 0.f) {
	goto L330;
    } else {
	goto L325;
    }
L325:
    mufs_1.sigl[3] = sigb + (xes + zdif) / (zdif * 2.f) * (mufs_1.sigu[3] - 
	    sigb);
    goto L335;
L330:
    mufs_1.sigl[3] = mufs_1.sigu[3];
/* .....IF UPPER DECILE IS TO LARGE RESET TO LOWER DECILE */
L335:
    mufs_1.sigl[3] = min(mufs_1.sigl[3],sigz);
    es_1.fs[ksx * 3 - 3] = es_1.fs[ksx * 3 - 2] - mufs_1.sigl[3] * 1.28f;
/* NOW DO  OBLIQUE CASE */
    mufs_1.sigl[3] *= secpx;
    mufs_1.sigu[3] *= secpx;
    mufs_1.yfot[3] = mufs_1.esmuf[time_1.it - 1] - mufs_1.sigl[3] * 1.28f;
    mufs_1.yhpf[3] = mufs_1.esmuf[time_1.it - 1] + mufs_1.sigu[3] * 1.28f;
L274:

/*  CIRCUIT MUF */

/* .....NOTE THAT ES IS NOT INCLUDED HERE */
/* Computing MAX */
    r__1 = max(mufs_1.yfot[0],mufs_1.yfot[1]);
    mufs_1.fot[time_1.it - 1] = max(r__1,mufs_1.yfot[2]);
/* Computing MAX */
    r__1 = mufs_1.emuf[time_1.it - 1], r__2 = mufs_1.f1muf[time_1.it - 1], 
	    r__1 = max(r__1,r__2), r__2 = mufs_1.f2muf[time_1.it - 1];
    mufs_1.allmuf[time_1.it - 1] = max(r__1,r__2);
/* Computing MAX */
    r__1 = max(mufs_1.yhpf[0],mufs_1.yhpf[1]);
    mufs_1.hpf[time_1.it - 1] = max(r__1,mufs_1.yhpf[2]);
    if (mufs_1.emuf[time_1.it - 1] - mufs_1.allmuf[time_1.it - 1] >= 0.f) {
	goto L275;
    } else {
	goto L280;
    }
L275:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[0];
    mufs_1.modmuf = 1;
    goto L295;
L280:
    if (mufs_1.f1muf[time_1.it - 1] - mufs_1.allmuf[time_1.it - 1] >= 0.f) {
	goto L285;
    } else {
	goto L290;
    }
L285:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[1];
    mufs_1.modmuf = 2;
    goto L295;
L290:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[2];
    mufs_1.modmuf = 3;
L295:
    return 0;
} /* curmuf_orig__ */

/* -------------------------------- */
/* ###curmuf.for */
/* Subroutine */ int curmuf_alex__(void)
{
    /* Initialized data */

    static real fqdel = .1f;
    static integer nfq = 4;
    static real ae = .5f;
    static real a1 = .5f;
    static real a2 = .5f;
    static real dzf = 2e3f;
    static real bex = 9.5f;
    static integer lx[3] = { 2,3,4 };

    /* System generated locals */
    integer i__1;
    real r__1, r__2;

    /* Builtin functions */
    double sqrt(doublereal), exp(doublereal), cos(doublereal), asin(
	    doublereal), sin(doublereal), atan(doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static real a;
    static integer k, kr, kt, ks;
    static real hp2, hp1, ht1, ht2, fx1, fx2, xt1, xt2, del, hpe, fxe, hte, 
	    phe, xte, psi;
    extern real pen_(integer *, integer *, real *);
    static real xhp, sph, sig, hop, esd;
    static integer ksx;
    static real xes, del1, del2, fob1, fob2, hpx1, hpx2, hpy2, hpy1, cdel, 
	    dele, beta, dels, tdel, cpsi, sphe, tanp, secp, spsi, xfsq, freq, 
	    zdif, sigb, sigz;
    static integer ntry;
    static real xmut;
    extern /* Subroutine */ int f2dis_(real *, real *, real *, real *, real *,
	     real *);
    extern real bendy_(integer *, integer *, real *);
    extern /* Subroutine */ int gethp_(real *, real *, real *);
    static integer nhops;
    static real tdelx, secpx, fzero, xhops, dummy1, dummy2, dummy3;
    extern /* Subroutine */ int lecden_(integer *);

    /* Fortran I/O blocks */
    static cilist io___115 = { 0, 99, 0, "(A,I2,3(A,F8.2))", 0 };
    static cilist io___126 = { 0, 99, 0, "(A,I2,3(A,F8.2))", 0 };


/* -------------------------------- */

/*     THIS ROUTINE CALCULATES MUF FOR ALL LAYERS AND CIRCUIT MUF (NO ES) */
/*     MUF FACTORS ARE COMPUTED USING COMPLETE ELECTRON DENSITY PROFILES */

/* >>>>>A.S. */
/* <<<<< */
    kt = 1;
    if ((i__1 = ron_1.kfx - 2) < 0) {
	goto L100;
    } else if (i__1 == 0) {
	goto L105;
    } else {
	goto L110;
    }
/*     RECEIVER SITE SAMPLE AREA */
L100:
    kr = 1;
    goto L115;
L105:
    kr = 2;
    goto L115;
L110:
    kr = 3;
L115:
/*  SELECT CONTROLING SAMPLE AREA. */
    if ((i__1 = kr - 2) < 0) {
	goto L125;
    } else if (i__1 == 0) {
	goto L120;
    } else {
	goto L130;
    }
L120:
    if (ron_1.fi[kt * 3 - 3] - ron_1.fi[kr * 3 - 3] <= 0.f) {
	goto L125;
    } else {
	goto L135;
    }
L125:
    ks = kt;
    goto L140;
/*    THE 0.01 MUST AGREE WITH SELMOD */
L130:
    if ((r__1 = ron_1.fi[kt * 3 - 1] - ron_1.fi[kr * 3 - 1], abs(r__1)) - 
	    .01f <= 0.f) {
	goto L120;
    } else {
	goto L132;
    }
L132:
    if ((r__1 = ron_1.fi[kt * 3 - 1] - ron_1.fi[kr * 3 - 1]) < 0.f) {
	goto L125;
    } else if (r__1 == 0) {
	goto L120;
    } else {
	goto L135;
    }
L135:
    ks = kr;
L140:
/*  CALCULATE ELECTRON DENSITY PROFILE. */
    lecden_(&ks);
/*  TANGENT FREQUENCIES */
    xte = 1.f / (real)sqrt((real)(ae * ron_1.yi[ks * 3 - 3] / ron_1.hi[ks * 3 
	    - 3] + 1.f));
    fxe = xte * ron_1.fi[ks * 3 - 3];
    fx1 = 0.f;
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L150;
    } else {
	goto L145;
    }
L145:
    xt1 = 1.f / (real)sqrt((real)(a1 * ron_1.yi[ks * 3 - 2] / ron_1.hi[ks * 3 
	    - 2] + 1.f));
    fx1 = xt1 * ron_1.fi[ks * 3 - 2];
L150:
    xt2 = 1.f / (real)sqrt((real)(a2 * ron_1.yi[ks * 3 - 1] / ron_1.hi[ks * 3 
	    - 1] + 1.f));
    fx2 = xt2 * ron_1.fi[ks * 3 - 1];
/* FORCE F2MUF TO APPROACH MUF(0) */
    if (don_1.gcdkm - dzf >= 0.f) {
	goto L147;
    } else {
	goto L146;
    }
L146:
    a = 1.f / xt2 - 1.f;
    beta = a * (real)exp((real)(-bex * don_1.gcdkm / dzf)) + 1.f;
    fx2 = beta * fx2;
    xt2 *= beta;
L147:

/*  ELAYER MUF */

/*  CALCULATE TRUE AND VIRTUAL HEIGHT */
    if (mfac_1.iedp >= 0) {
	goto L160;
    } else {
	goto L155;
    }
L155:
    gethp_(&fxe, &hpe, &hte);
    goto L165;
/* .....EQUIVALENT RESULT TO CALL OF SUBROUTINE GETHP FOR E LAYER */
/* .....PARAMETERS OF 110 AND 20 */
L160:
    hte = 104.25f;
    hpe = 125.3f;
L165:
    dele = max(0.f,don_1.amind);
    del = dele * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hpe)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    psi = don_1.gcdkm / (con_1.rz * 2.f);
    xhops = (real) (nhops + 1);
    psi /= xhops;
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
    tanp = spsi / (1.f - cpsi + hpe / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + hte);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    mufs_1.emuf[time_1.it - 1] = fxe * secp;
    dele = del * con_1.r2d;
/* .....DISTRIBUTION FOR E LAYER MUF */
/* Computing MAX */
    r__1 = .01f, r__2 = mufs_1.emuf[time_1.it - 1] * .1f;
    mufs_1.sigl[0] = max(r__1,r__2);
    mufs_1.sigu[0] = mufs_1.sigl[0];
/* .....DELMUF(1) IS THE ANGLE FOR THE E LAYER */
/* .....HPMUF(1) IS THE VIRTUAL HEIGHT FOR THE E LAYER */
/* .....HTMUF(1) IS THE TRUE HEIGHT FOR THE E LAYER */
/* .....FVMUF(1) IS THE EQUIVALENT VERTICAL FREQUENCY FOR THE E LAYER */
/* .....AFMUF(1) IS THE DEVIATIVE LOSS FACTOR FOR THE E LAYER */
/* .....NHOPMF(1) IS THE NUMBER OF HOPS FOR THE E LAYER */
/* .....YFOT(1) IS THE LOWER DECILE FOR THE E LAYER */
/* .....YHPF(1) IS THE UPPER DECILE FOR THE E LAYER */
/* .....YMUF(1) IS THE MEDIAN FOR THE E LAYER */
/* .....NOTE THAT THE SAME VARIABLES WITH INCREASING SUBSCRIPTS DENOTE THE */
/* .....E LAYER (SUBSCRIPT=1), F1 LAYER (SUBSCRIPT=2), F2 LAYER */
/* .....(SUBSCRIPT=3), AND ES SPORADIC E LAYER (SUBSCRIPT=4) */
    mufs_1.delmuf[0] = dele;
    mufs_1.hpmuf[0] = hpe;
    mufs_1.htmuf[0] = hte;
    mufs_1.fvmuf[0] = fxe;
    mufs_1.afmuf[0] = 0.f;
    mufs_1.nhopmf[0] = xhops;
    mufs_1.yfot[0] = mufs_1.emuf[time_1.it - 1] - mufs_1.sigl[0] * 1.28f;
    mufs_1.yhpf[0] = mufs_1.emuf[time_1.it - 1] + mufs_1.sigu[0] * 1.28f;
    mufs_1.ymuf[0] = mufs_1.emuf[time_1.it - 1];

/* F2  LAYER MUF */

/* CALCULATE TRUE AND VIRTUAL HEIGHTS */
    if (mfac_1.iedp >= 0) {
	goto L175;
    } else {
	goto L170;
    }
L170:
    gethp_(&fx2, &hp2, &ht2);
    goto L180;
/* .....PARABOLIC E AND F2 LAYERS */
L175:
    ht2 = ron_1.hi[ks * 3 - 1] - ron_1.yi[ks * 3 - 1] + ron_1.yi[ks * 3 - 1] *
	     (1.f - (real)sqrt((real)(1.f - xt2 * xt2)));
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L176;
    } else {
	goto L170;
    }
L176:
    hp2 = ron_1.hi[ks * 3 - 1] - ron_1.yi[ks * 3 - 1] + (real)bendy_(&c__3, &
	    ks, &fx2) + ((real)pen_(&c__1, &ks, &fx2) - ron_1.yi[ks * 3 - 3] *
	     2.f);
L180:
    del2 = max(0.f,don_1.amind);
    del = del2 * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hp2)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    xhops = (real) (nhops + 1);
    psi = don_1.gcdkm / (con_1.rz * 2.f * xhops);
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
/*  DEL2 IS TOO SMALL. */
    tanp = spsi / (1.f - cpsi + hp2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht2);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob1 = fx2 * secp;
    ntry = 0;
    fob2 = fob1;
    xhp = (hp2 - ht2) / con_1.rz;
/* -------------fjr-------------------------begin iteration for F2MUF, HPX2 */
/* -------------fjr----------allows 4 tries to obtain epsilon of 0.1 */
L190:
    fob1 = fob2;
/* .....CORRECTION TO MARTYN"S THEOREM */
    xmut = sphe * sphe;
    xfsq = fob1 * fob1 / (ron_1.fi[ks * 3 - 1] * ron_1.fi[ks * 3 - 1]);
    sph = xfsq * xmut * xhp * (ht2 + (con_1.rz + ht2) * 2.f * xhp);
/* .....SPH=amin1(SPH,60.) */
/*  CORRECTED VIRTUAL HEIGHT. */
    hpx2 = hp2 + sph;
    tanp = spsi / (1.f - cpsi + hpx2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht2);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob2 = fx2 * secp;
    hpx1 = hpx2;
    ++ntry;
    if ((inform_1.info & 8) > 0) {
	s_wsfe(&io___115);
	do_fio(&c__1, " \"CURMUF\"  F2-LAYER  NTRY=", (ftnlen)26);
	do_fio(&c__1, (char *)&ntry, (ftnlen)sizeof(integer));
	do_fio(&c__1, "  HP=", (ftnlen)5);
	do_fio(&c__1, (char *)&hp2, (ftnlen)sizeof(real));
	do_fio(&c__1, "  MARTYN CORR=", (ftnlen)14);
	do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	do_fio(&c__1, "  FOB=", (ftnlen)6);
	do_fio(&c__1, (char *)&fob2, (ftnlen)sizeof(real));
	e_wsfe();
    }
/* .....CORRECTION TO HPX2 IS SUFFICIENT */
    if ((r__1 = fob2 - fob1, abs(r__1)) - fqdel <= 0.f) {
	goto L200;
    } else {
	goto L195;
    }
L195:
    if (nfq - ntry >= 0) {
	goto L190;
    } else {
	goto L200;
    }
/* -------------------------fjr---------------end iteration for F2MUF, HPX2 */
L200:
    mufs_1.f2muf[time_1.it - 1] = fob2;
    del2 = del * con_1.r2d;
/* .....MULTIPLY BY ANY VALUE LESS THAN ONE */
    freq = mufs_1.f2muf[time_1.it - 1] * .9f;
/* .....OBTAIN THE F2 MUF DISTRIBUTION FROM THE F2 M(3000) TABLES */
    dummy1 = mufs_1.f2muf[time_1.it - 1];
/* >>>>>A.S. */
    dummy2 = ron_1.clat[lx[ks - 1] - 1];
    dummy3 = geog_1.clck[lx[ks - 1] - 1];
/* <<<<< */
    f2dis_(&dummy1, &don_1.ssn, &dummy2, &freq, &dummy3, &sig);
    mufs_1.sigl[2] = max(.01f,sig);
    freq = mufs_1.f2muf[time_1.it - 1] * 1.1f;
    dummy1 = mufs_1.f2muf[time_1.it - 1];
/* <<<<< */
    dummy2 = ron_1.clat[lx[ks - 1] - 1];
    dummy3 = geog_1.clck[lx[ks - 1] - 1];
/* <<<<< */
    f2dis_(&dummy1, &don_1.ssn, &dummy2, &freq, &dummy3, &sig);
    mufs_1.sigu[2] = max(.01f,sig);
    mufs_1.delmuf[2] = del2;
    mufs_1.hpmuf[2] = hpx2;
    mufs_1.htmuf[2] = ht2;
    mufs_1.fvmuf[2] = fx2;
    mufs_1.afmuf[2] = 0.f;
    mufs_1.nhopmf[2] = xhops;
    mufs_1.yfot[2] = mufs_1.f2muf[time_1.it - 1] - mufs_1.sigl[2] * 1.28f;
    mufs_1.ymuf[2] = mufs_1.f2muf[time_1.it - 1];
    mufs_1.yhpf[2] = mufs_1.f2muf[time_1.it - 1] + mufs_1.sigu[2] * 1.28f;
    if (ron_1.fi[ks * 3 - 2] <= 0.f) {
	goto L210;
    } else {
	goto L215;
    }
/* .....SET F1 TO E WHEN THERE IS NO F1 PRESENT */
L210:
    mufs_1.f1muf[time_1.it - 1] = mufs_1.emuf[time_1.it - 1];
    mufs_1.sigl[1] = mufs_1.sigl[0];
    mufs_1.sigu[1] = mufs_1.sigu[0];
    mufs_1.delmuf[1] = mufs_1.delmuf[0];
    mufs_1.hpmuf[1] = mufs_1.hpmuf[0];
    mufs_1.htmuf[1] = mufs_1.htmuf[0];
    mufs_1.fvmuf[1] = mufs_1.fvmuf[0];
    mufs_1.afmuf[1] = mufs_1.afmuf[0];
    mufs_1.nhopmf[1] = mufs_1.nhopmf[0];
    mufs_1.yfot[1] = mufs_1.yfot[0];
    mufs_1.ymuf[1] = mufs_1.ymuf[0];
    mufs_1.yhpf[1] = mufs_1.yhpf[0];
    goto L240;

/*  F1 LAYER MUF */

L215:
    gethp_(&fx1, &hp1, &ht1);
    del1 = max(0.f,don_1.amind);
    del = del1 * con_1.d2r;
    phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + hp1)));
    nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
    psi = don_1.gcdkm / (con_1.rz * 2.f);
    xhops = (real) (nhops + 1);
    psi /= xhops;
    cpsi = (real)cos(psi);
    spsi = (real)sin(psi);
    tanp = spsi / (1.f - cpsi + hp1 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht1);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob1 = fx1 * secp;
    ntry = 0;
    fob2 = fob1;
    xhp = (hp1 - ht1) / con_1.rz;
/* -------------fjr-------------------------begin iteration for F1MUF, HPF1 */
/* -------------fjr----------allows 4 tries to obtain epsilon of 0.1 */
L225:
    fob1 = fob2;
    xfsq = fob1 * fob1 / (ron_1.fi[ks * 3 - 2] * ron_1.fi[ks * 3 - 2]);
    xmut = sphe * sphe;
    sph = xfsq * xmut * xhp * (ht1 + (con_1.rz + ht1) * 2.f * xhp);
/* .....SPH=amin1(SPH,60.) */
    hpy2 = hp1 + sph;
    tanp = spsi / (1.f - cpsi + hpy2 / con_1.rz);
    phe = (real)atan(tanp);
    del = con_1.pio2 - phe - psi;
    cdel = (real)cos(del);
    sphe = con_1.rz * cdel / (con_1.rz + ht1);
    secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
    fob2 = fx1 * secp;
    ++ntry;
    hpy1 = hpy2;
    if ((inform_1.info & 8) > 0) {
	s_wsfe(&io___126);
	do_fio(&c__1, " \"CURMUF\"  F1-LAYER  NTRY=", (ftnlen)26);
	do_fio(&c__1, (char *)&ntry, (ftnlen)sizeof(integer));
	do_fio(&c__1, "  HP=", (ftnlen)5);
	do_fio(&c__1, (char *)&hp1, (ftnlen)sizeof(real));
	do_fio(&c__1, "  MARTYN CORR=", (ftnlen)14);
	do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	do_fio(&c__1, "  FOB=", (ftnlen)6);
	do_fio(&c__1, (char *)&fob2, (ftnlen)sizeof(real));
	e_wsfe();
    }
    if ((r__1 = fob2 - fob1, abs(r__1)) - fqdel <= 0.f) {
	goto L235;
    } else {
	goto L230;
    }
L230:
    if (nfq - ntry >= 0) {
	goto L225;
    } else {
	goto L235;
    }
/* -------------------------fjr---------------end iteration for F1MUF, HPF1 */
L235:
    mufs_1.f1muf[time_1.it - 1] = fob2;
    del1 = del * con_1.r2d;
/* Computing MAX */
    r__1 = .01f, r__2 = mufs_1.f1muf[time_1.it - 1] * .1f;
    mufs_1.sigl[1] = max(r__1,r__2);
    mufs_1.sigu[1] = mufs_1.sigl[1];
    mufs_1.delmuf[1] = del1;
    mufs_1.hpmuf[1] = hpy2;
    mufs_1.htmuf[1] = ht1;
    mufs_1.fvmuf[1] = fx1;
    mufs_1.afmuf[1] = 0.f;
    mufs_1.nhopmf[1] = xhops;
    mufs_1.yfot[1] = mufs_1.f1muf[time_1.it - 1] - mufs_1.sigl[1] * 1.28f;
    mufs_1.ymuf[1] = mufs_1.f1muf[time_1.it - 1];
    mufs_1.yhpf[1] = mufs_1.f1muf[time_1.it - 1] + mufs_1.sigu[1] * 1.28f;
L240:

/*  SPORADIC E MUF, PROB. OF REFLECTION = 0.5. */

    dels = max(0.f,don_1.amind);
    mufs_1.esmuf[time_1.it - 1] = 1e3f;
    i__1 = ron_1.km;
    for (k = 1; k <= i__1; ++k) {
	if (es_1.fs[k * 3 - 2] <= 0.f) {
	    goto L270;
	} else {
	    goto L260;
	}
L260:
	del = dels * con_1.d2r;
	phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + 
		es_1.hs[k - 1])));
	nhops = don_1.gcdkm * .5f / ((con_1.pio2 - del - phe) * con_1.rz);
	hop = (real) (nhops + 1);
	psi = don_1.gcd * .5f / hop;
	tdel = ((real)cos(psi) - con_1.rz / (con_1.rz + es_1.hs[k - 1])) / (
		real)sin(psi);
	cdel = 1.f / (real)sqrt((real)(tdel * tdel + 1.f));
	sphe = con_1.rz * cdel / (con_1.rz + es_1.hs[k - 1]);
	secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
	esd = es_1.fs[k * 3 - 2] * secp;
	if (mufs_1.esmuf[time_1.it - 1] - esd <= 0.f) {
	    goto L270;
	} else {
	    goto L265;
	}
L265:
	mufs_1.esmuf[time_1.it - 1] = esd;
	ksx = k;
	tdelx = tdel;
	secpx = secp;
L270:
	;
    }
    if (mufs_1.esmuf[time_1.it - 1] - 1e3f >= 0.f) {
	goto L271;
    } else {
	goto L272;
    }
L271:
    mufs_1.delmuf[3] = 0.f;
    mufs_1.hpmuf[3] = 0.f;
    mufs_1.htmuf[3] = 0.f;
    mufs_1.fvmuf[3] = 0.f;
    mufs_1.afmuf[3] = 0.f;
    mufs_1.nhopmf[3] = 0.f;
    mufs_1.yfot[3] = 0.f;
    mufs_1.ymuf[3] = 0.f;
    mufs_1.yhpf[3] = 0.f;
    mufs_1.sigl[3] = 0.f;
    mufs_1.sigu[3] = 0.f;
    mufs_1.esmuf[time_1.it - 1] = 0.f;
    goto L274;
L272:
    mufs_1.delmuf[3] = (real)atan(tdelx) * con_1.r2d;
    mufs_1.hpmuf[3] = es_1.hs[ksx - 1];
    mufs_1.htmuf[3] = mufs_1.hpmuf[3];
    mufs_1.fvmuf[3] = es_1.fs[ksx * 3 - 2];
    mufs_1.afmuf[3] = 0.f;
    mufs_1.nhopmf[3] = hop;
    mufs_1.ymuf[3] = mufs_1.esmuf[time_1.it - 1];
/* .....FS IS ES OR E CRITICAL FREQUENCY */
    xes = ron_1.fi[ks * 3 - 3] - es_1.fs[ksx * 3 - 3];
    zdif = .1f;
    fzero = .1f;
/* .....UPPER STANDARD DEVIATION (LOWER FROM MAPS) */
    mufs_1.sigu[3] = (es_1.fs[ksx * 3 - 1] - es_1.fs[ksx * 3 - 2]) / 1.28f;
    sigb = (es_1.fs[ksx * 3 - 2] - es_1.fs[ksx * 3 - 3]) / 1.28f;
    sigz = (es_1.fs[ksx * 3 - 2] - fzero) / 3.1f;
/* .....MAXIMUM LOWER - WANT PROB .GT. .001 FOR F .GT. FZERO */
    if (xes + zdif >= 0.f) {
	goto L320;
    } else {
	goto L315;
    }
/* .....IF LOWER DECILE IS A REGULAR E USE THE UPPER DECILE */
L315:
    mufs_1.sigl[3] = sigb;
    goto L335;
L320:
    if (xes - zdif >= 0.f) {
	goto L330;
    } else {
	goto L325;
    }
L325:
    mufs_1.sigl[3] = sigb + (xes + zdif) / (zdif * 2.f) * (mufs_1.sigu[3] - 
	    sigb);
    goto L335;
L330:
    mufs_1.sigl[3] = mufs_1.sigu[3];
/* .....IF UPPER DECILE IS TO LARGE RESET TO LOWER DECILE */
L335:
    mufs_1.sigl[3] = min(mufs_1.sigl[3],sigz);
    es_1.fs[ksx * 3 - 3] = es_1.fs[ksx * 3 - 2] - mufs_1.sigl[3] * 1.28f;
/* NOW DO  OBLIQUE CASE */
    mufs_1.sigl[3] *= secpx;
    mufs_1.sigu[3] *= secpx;
    mufs_1.yfot[3] = mufs_1.esmuf[time_1.it - 1] - mufs_1.sigl[3] * 1.28f;
    mufs_1.yhpf[3] = mufs_1.esmuf[time_1.it - 1] + mufs_1.sigu[3] * 1.28f;
L274:

/*  CIRCUIT MUF */

/* .....NOTE THAT ES IS NOT INCLUDED HERE */
/* Computing MAX */
    r__1 = max(mufs_1.yfot[0],mufs_1.yfot[1]);
    mufs_1.fot[time_1.it - 1] = max(r__1,mufs_1.yfot[2]);
/* Computing MAX */
    r__1 = mufs_1.emuf[time_1.it - 1], r__2 = mufs_1.f1muf[time_1.it - 1], 
	    r__1 = max(r__1,r__2), r__2 = mufs_1.f2muf[time_1.it - 1];
    mufs_1.allmuf[time_1.it - 1] = max(r__1,r__2);
/* Computing MAX */
    r__1 = max(mufs_1.yhpf[0],mufs_1.yhpf[1]);
    mufs_1.hpf[time_1.it - 1] = max(r__1,mufs_1.yhpf[2]);
    if (mufs_1.emuf[time_1.it - 1] - mufs_1.allmuf[time_1.it - 1] >= 0.f) {
	goto L275;
    } else {
	goto L280;
    }
L275:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[0];
    mufs_1.modmuf = 1;
    goto L295;
L280:
    if (mufs_1.f1muf[time_1.it - 1] - mufs_1.allmuf[time_1.it - 1] >= 0.f) {
	goto L285;
    } else {
	goto L290;
    }
L285:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[1];
    mufs_1.modmuf = 2;
    goto L295;
L290:
    mufs_1.angmuf[time_1.it - 1] = mufs_1.delmuf[2];
    mufs_1.modmuf = 3;
L295:
    return 0;
} /* curmuf_alex__ */

