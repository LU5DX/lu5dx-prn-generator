/* ./voacapw/inmuf.f -- translated by f2c (version 20200916).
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
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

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
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* Table of constant values */

static integer c__1 = 1;
static integer c__30 = 30;

/* ###inmuf.for */
/* Subroutine */ int inmuf_(integer *ihop, integer *nummod)
{
    /* Initialized data */

    static char mlay[4*3*2] = "  E " " F1 " " F2 " "  Ex" " F1x" " F2x";
    static real eps = .4001f;

    /* System generated locals */
    integer i__1;
    real r__1;
    icilist ici__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    double cos(doublereal), sin(doublereal), sqrt(doublereal);
    integer s_wsfi(icilist *), e_wsfi(void);
    double atan(doublereal);

    /* Local variables */
    static integer i__, k, ii, jh, ih, il, im;
    static real fv, ht, esd;
    static integer ilm, inm[3];
    static real hop, psi;
    static integer itp, ily;
    static real xhp, sph;
    static integer ihx;
    static real slp, fob1, cdel, tdel, secp;
    static char modz[4*3];
    static integer inum, isav, inew;
    extern real xlin_(real *, real *, real *, integer *, integer *);
    static integer nnow;
    static real sphe, xfsq, fmax, xmut, osigl[3], osigu[3], oyhpf[3], hpver, 
	    oymuf[3], oyfot[3], hpnow, slope, hopkm;
    extern /* Subroutine */ int regmod_(void);
    static real ghopkm;
    static char himufs[7*3];
    static integer ireset;

    /* Fortran I/O blocks */
    static cilist io___15 = { 0, 99, 0, "(16h \"INMUF1\"  Nhop=,I1,3x,6hHopk"
	    "m=,f6.0,7h  Mods=,    I1,3X,3A3)", 0 };
    static cilist io___42 = { 0, 99, 0, "(A,I2,3(A,F8.2))", 0 };
    static cilist io___43 = { 0, 99, 0, "(A,3(I1,A2,1H=,A7,2X))", 0 };
    static cilist io___44 = { 0, 99, 0, "(16h \"INMUF2\"  Nhop=,I1,3x,6hHopk"
	    "m=,f6.0,7h  Mods=,   I1,3X,3A3)", 0 };
    static cilist io___48 = { 0, 99, 0, "(A,I4,2F7.2)", 0 };
    static cilist io___52 = { 0, 99, 0, "(16h \"INMUF3\"  Nhop=,I1,3x,6hHopk"
	    "m=,f6.0,7h  Mods=,  I1,3X,A3)", 0 };


/* -------------------------------- */

/*     THIS ROUTINE INSERTS OVER-THE-MUF OR ZERO DISTANCE MODES */
/*     IHOP WILL MATCH THE CORRECT NUMBER OF HOP ON SOME CALL */
/*     THE ROUTINE ASSURES SMOOTH TRANSITIONS */

/*  IF NO MODE IN REFLECTRIX ADD A OVER-THE-MUF MODE FOR EACH LAYER. */

/* ***************************************************** */
    k = frq_1.jmode;
    ireset = 0;
/* .....WHAT LAYERS ARE IN. */
    for (i__ = 1; i__ <= 3; ++i__) {
	inm[i__ - 1] = -1;
/* L1: */
	s_copy(modz + (i__ - 1 << 2), "    ", (ftnlen)4, (ftnlen)4);
    }
/* .....BEINNING OF CHECK ON LAYER PRESENT */
    inum = 0;
    for (im = 1; im <= 6; ++im) {
/* .....IF NO MODE BRANCH TO STATEMENT LABEL 125 */
	if (modes_1.hpmod[im + k * 6 - 7] - 70.f >= 0.f) {
	    goto L100;
	} else {
	    goto L125;
	}
L100:
	++inum;
	itp = modes_1.itmod[im + k * 6 - 7];
	inm[itp - 1] = 1;
	modes_1.delmod[inum + k * 6 - 7] = modes_1.delmod[im + k * 6 - 7];
	modes_1.hpmod[inum + k * 6 - 7] = modes_1.hpmod[im + k * 6 - 7];
	modes_1.htmod[inum + k * 6 - 7] = modes_1.htmod[im + k * 6 - 7];
	modes_1.fvmod[inum + k * 6 - 7] = modes_1.fvmod[im + k * 6 - 7];
	modes_1.afmod[inum + k * 6 - 7] = modes_1.afmod[im + k * 6 - 7];
	modes_1.itmod[inum + k * 6 - 7] = modes_1.itmod[im + k * 6 - 7];
L125:
	;
    }
    isav = inum;
/* .....END OF CHECK ON LAYER PRESENT */
/* .....CHECK ON VERY SHORT DISTANCE (TAKE-OFF ANGLE .GE. 89.9) */
    if (mufs_1.delmuf[mufs_1.modmuf - 1] >= 89.9f) {
	goto L250;
    }
    for (ily = 1; ily <= 3; ++ily) {
/* .....CHECK TO SEE IF F1 EXISTS */
	if (ily == 2 && ron_1.fi[k * 3 - 2] <= 0.f) {
	    goto L150;
	}
/* .....ALL THE LAYERS ARE IN IF 5 OR 6 */
	if (inum >= 5) {
	    goto L151;
	}
/* .....CHECK IF LAYER(ILY) IS IN */
	if (inm[ily - 1] < 0) {
/* .......IF FREQ .GT. MUF AND THE NUMBER OF HOPS IS THE SAME INSERT MUF(ILY) */
	    if (frq_1.freq + eps >= mufs_1.ymuf[ily - 1] && *ihop == 
		    mufs_1.nhopmf[ily - 1]) {
/* .........OVER-THE-MUF */
/* .........INSERT MUF(ILY) MODE */
		++inum;
		inew = inum - isav;
		modes_1.delmod[inum + k * 6 - 7] = mufs_1.delmuf[ily - 1];
		modes_1.hpmod[inum + k * 6 - 7] = mufs_1.hpmuf[ily - 1];
		modes_1.htmod[inum + k * 6 - 7] = mufs_1.htmuf[ily - 1];
		modes_1.fvmod[inum + k * 6 - 7] = mufs_1.fvmuf[ily - 1];
		modes_1.afmod[inum + k * 6 - 7] = mufs_1.afmuf[ily - 1];
		modes_1.itmod[inum + k * 6 - 7] = ily;
		inm[ily - 1] = 1;
		s_copy(modz + (inew - 1 << 2), mlay + (ily - 1 << 2), (ftnlen)
			4, (ftnlen)4);
	    }
	}
L150:
	;
    }
L151:
    if (inum > isav) {
	if ((inform_1.info & 1) > 0) {
	    ghopkm = modes_1.ghop * con_1.rz;
	    s_wsfe(&io___15);
	    do_fio(&c__1, (char *)&(*ihop), (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&ghopkm, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&inum, (ftnlen)sizeof(integer));
	    i__1 = inew;
	    for (ii = 1; ii <= i__1; ++ii) {
		do_fio(&c__1, modz + (ii - 1 << 2), (ftnlen)3);
	    }
	    e_wsfe();
	}
	for (i__ = 1; i__ <= 3; ++i__) {
/* L152: */
	    s_copy(modz + (i__ - 1 << 2), "    ", (ftnlen)4, (ftnlen)4);
	}
	isav = inum;
    }
/* .....CHECK ON ABOVE ABOVE THE MUF FOR THIS ORDER HOP */
/* .....FIND NEW MUF FOR MODE WITH THIS NUMBER OF HOPS */
    if (*ihop == mufs_1.nhopmf[mufs_1.modmuf - 1]) {
	if (inum > 0) {
	    goto L275;
	} else {
	    goto L250;
	}
    }
/* .....SAVE CIRCUIT MUF PARAMETERS */
    ireset = 1;
    for (il = 1; il <= 3; ++il) {
	osigl[il - 1] = mufs_1.sigl[il - 1];
	osigu[il - 1] = mufs_1.sigu[il - 1];
	oyfot[il - 1] = mufs_1.yfot[il - 1];
	oyhpf[il - 1] = mufs_1.yhpf[il - 1];
/* L200: */
	oymuf[il - 1] = mufs_1.ymuf[il - 1];
    }
/* .....SET HIMUFS(JH) TO PRODUCE ***** IF NOT CALCULATED */
    for (jh = 1; jh <= 3; ++jh) {
/* L201: */
	s_copy(himufs + (jh - 1) * 7, "  *****", (ftnlen)7, (ftnlen)7);
    }
    for (jh = 1; jh <= 3; ++jh) {
/* .....ALL THE LAYERS ARE IN IF 5 OR 6 */
	if (inum >= 5) {
	    goto L241;
	}
/* .....CHECK IF MODE FOR LAYER ALREADY EXISTS */
	if (inm[jh - 1] > 0) {
	    goto L240;
	}
/* .....CHECK IF LAYER (F1) EXISTS */
	if (jh == 2 && ron_1.fi[k * 3 - 2] <= 0.f) {
	    goto L240;
	}
/* .....CHECK IF HOP NUMBER LESS THAN OR EQUAL TO LAYER MUF HOPS */
	if (*ihop <= mufs_1.nhopmf[jh - 1]) {
	    goto L240;
	}
	fv = mufs_1.fvmuf[jh - 1];
	k = frq_1.jmode;
	ht = mufs_1.htmuf[jh - 1];
	hpver = (real)xlin_(&fv, ron_1.fvert, ron_1.hprim, &c__30, &k);
	xhp = (hpver - ht) / con_1.rz;
	hpnow = hpver;
	nnow = *ihop;
	hop = (real) nnow;
	psi = don_1.gcd * .5f / hop;
	tdel = ((real)cos(psi) - con_1.rz / (con_1.rz + hpnow)) / (real)sin(
		psi);
	cdel = 1.f / (real)sqrt((real)(tdel * tdel + 1.f));
	sphe = con_1.rz * cdel / (con_1.rz + ht);
	secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
	esd = fv * secp;
/* .....CORRECTION TO MARTYN S THEOREM,SEE CURMUF */
	fob1 = esd;
	xmut = sphe * sphe;
	xfsq = fob1 * fob1 / (ron_1.fi[jh + k * 3 - 4] * ron_1.fi[jh + k * 3 
		- 4]);
	sph = xfsq * xmut * xhp * (ht + (con_1.rz + ht) * 2.f * xhp);
/* .....sph=amin1(sph,60.) */
	if ((inform_1.info & 8) > 0) {
	    s_wsfe(&io___42);
	    do_fio(&c__1, " \"INMUF\"  LAYER= ", (ftnlen)17);
	    do_fio(&c__1, (char *)&jh, (ftnlen)sizeof(integer));
	    do_fio(&c__1, "  HP= ", (ftnlen)6);
	    do_fio(&c__1, (char *)&hpver, (ftnlen)sizeof(real));
	    do_fio(&c__1, "  MARTYN CORR= ", (ftnlen)15);
	    do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	    do_fio(&c__1, "  FOB= ", (ftnlen)7);
	    do_fio(&c__1, (char *)&fob1, (ftnlen)sizeof(real));
	    e_wsfe();
	}
	hpnow = hpver + sph;
	tdel = ((real)cos(psi) - con_1.rz / (con_1.rz + hpnow)) / (real)sin(
		psi);
	cdel = 1.f / (real)sqrt((real)(tdel * tdel + 1.f));
	sphe = con_1.rz * cdel / (con_1.rz + ht);
	secp = 1.f / (real)sqrt((real)(1.f - sphe * sphe));
	esd = fv * secp;
	ici__1.icierr = 0;
	ici__1.icirnum = 1;
	ici__1.icirlen = 7;
	ici__1.iciunit = himufs + (jh - 1) * 7;
	ici__1.icifmt = "(F7.2)";
	s_wsfi(&ici__1);
	do_fio(&c__1, (char *)&esd, (ftnlen)sizeof(real));
	e_wsfi();
/* .....CHECK IF FREQ IS ABOVE NEW MUF (ESD) */
	if (frq_1.freq - esd + eps >= 0.f) {
	    goto L160;
	} else {
	    goto L240;
	}
/* .....NEW MUF HAS BEEN FOUND AND CAN BE USED */
L160:
	mufs_1.ymuf[jh - 1] = esd;
	mufs_1.sigl[jh - 1] = esd * osigl[jh - 1] / oymuf[jh - 1];
	mufs_1.yfot[jh - 1] = mufs_1.ymuf[jh - 1] - mufs_1.sigl[jh - 1] * 
		1.28f;
	mufs_1.sigu[jh - 1] = esd * osigu[jh - 1] / oymuf[jh - 1];
	mufs_1.yhpf[jh - 1] = mufs_1.ymuf[jh - 1] + mufs_1.sigu[jh - 1] * 
		1.28f;
	++inum;
	inew = inum - isav;
	modes_1.delmod[inum + k * 6 - 7] = (real)atan(tdel) * con_1.r2d;
	modes_1.hpmod[inum + k * 6 - 7] = hpnow;
	modes_1.htmod[inum + k * 6 - 7] = mufs_1.htmuf[jh - 1];
	modes_1.fvmod[inum + k * 6 - 7] = mufs_1.fvmuf[jh - 1];
	modes_1.afmod[inum + k * 6 - 7] = mufs_1.afmuf[jh - 1];
	modes_1.itmod[inum + k * 6 - 7] = jh;
	s_copy(modz + (inew - 1 << 2), mlay + (jh - 1 << 2), (ftnlen)4, (
		ftnlen)4);
	modes_1.ghop = psi * 2.f;
L240:
	;
    }
L241:
    if (inum > isav) {
	if ((inform_1.info & 1) > 0) {
	    s_wsfe(&io___43);
	    do_fio(&c__1, "  MUFS THIS HOP  ", (ftnlen)17);
	    for (il = 1; il <= 3; ++il) {
		do_fio(&c__1, (char *)&(*ihop), (ftnlen)sizeof(integer));
		do_fio(&c__1, mlay + ((il - 1 << 2) + 1), (ftnlen)2);
		do_fio(&c__1, himufs + (il - 1) * 7, (ftnlen)7);
	    }
	    e_wsfe();
	    ghopkm = modes_1.ghop * con_1.rz;
	    s_wsfe(&io___44);
	    do_fio(&c__1, (char *)&(*ihop), (ftnlen)sizeof(integer));
	    do_fio(&c__1, (char *)&ghopkm, (ftnlen)sizeof(real));
	    do_fio(&c__1, (char *)&inum, (ftnlen)sizeof(integer));
	    i__1 = inew;
	    for (ii = 1; ii <= i__1; ++ii) {
		do_fio(&c__1, modz + (ii - 1 << 2), (ftnlen)3);
	    }
	    e_wsfe();
	}
    }
    goto L275;
/*  VERY SHORT DISTANCE, MAY NOT BE OVER MUF FOR F2 LAYER. */
/*  SO PROGRAM WILL DO ZERO DISTANCE WHICH MAY NOT BE IN THE REFLECTRIX */
/*  TABLE */
L250:
    ++inum;
    inew = inum - isav;
/* .....BEGINNING OF SECTION TO ALWAYS FIND A MODE. */
/* .....THIS WILL REPRODUCE THE IONOGRAM */
    fv = frq_1.freq - .001f;
/* .....INTERPOLATE IN IONOGRAM */
/* .....FIND FREQ IN TABLE */
    fmax = ron_1.fvert[k * 30 - 30];
    for (ih = 2; ih <= 30; ++ih) {
	ihx = ih;
	if (ron_1.fvert[ih + k * 30 - 31] > fmax) {
	    fmax = ron_1.fvert[ih + k * 30 - 31];
	}
	if ((r__1 = fv - ron_1.fvert[ih + k * 30 - 31]) < 0.f) {
	    goto L260;
	} else if (r__1 == 0) {
	    goto L265;
	} else {
	    goto L255;
	}
L255:
	;
    }
/* .....FREQ ABOVE TABLE VALUES GO TO EXIT */
    if ((inform_1.info & 1) > 0) {
	s_wsfe(&io___48);
	do_fio(&c__1, "  FREQ ABOVE TABLE VALUES  K,FMAX,FREQ= ", (ftnlen)40);
	do_fio(&c__1, (char *)&k, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&fmax, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
	e_wsfe();
    }
    goto L275;
/* .....INTERPOLATE BETWEEN TABLE VALUES */
L260:
    slope = ron_1.fvert[ihx + k * 30 - 31] - ron_1.fvert[ihx - 1 + k * 30 - 
	    31];
    if (slope > .01f) {
	slp = (fv - ron_1.fvert[ihx - 1 + k * 30 - 31]) / slope;
	modes_1.delmod[inum + k * 6 - 7] = 90.f;
	modes_1.hpmod[inum + k * 6 - 7] = ron_1.hprim[ihx - 1 + k * 30 - 31] 
		+ (ron_1.hprim[ihx + k * 30 - 31] - ron_1.hprim[ihx - 1 + k * 
		30 - 31]) * slp;
	modes_1.htmod[inum + k * 6 - 7] = ron_1.htrue[ihx - 1 + k * 30 - 31] 
		+ (ron_1.htrue[ihx + k * 30 - 31] - ron_1.htrue[ihx - 1 + k * 
		30 - 31]) * slp;
	modes_1.fvmod[inum + k * 6 - 7] = fv;
	modes_1.afmod[inum + k * 6 - 7] = ron_1.afac[ihx - 1 + k * 30 - 31] + 
		(ron_1.afac[ihx + k * 30 - 31] - ron_1.afac[ihx - 1 + k * 30 
		- 31]) * slp;
    }
    goto L270;
/* .....FOUND EXACT FREQ IN FVERT TABLE SO USE ENTRIES */
L265:
    modes_1.delmod[inum + k * 6 - 7] = 90.f;
    modes_1.hpmod[inum + k * 6 - 7] = ron_1.hprim[ihx + k * 30 - 31];
    modes_1.htmod[inum + k * 6 - 7] = ron_1.htrue[ihx + k * 30 - 31];
    modes_1.fvmod[inum + k * 6 - 7] = ron_1.fvert[ihx + k * 30 - 31];
    modes_1.afmod[inum + k * 6 - 7] = ron_1.afac[ihx + k * 30 - 31];
L270:
    for (ily = 1; ily <= 3; ++ily) {
	if (ily == 2 && ron_1.fi[k * 3 - 2] <= 0.f) {
	    goto L272;
	}
	if (modes_1.htmod[inum + k * 6 - 7] <= ron_1.hi[ily + k * 3 - 4]) {
	    modes_1.itmod[inum + k * 6 - 7] = ily;
	    s_copy(modz + (inew - 1 << 2), mlay + (ily + 2 << 2), (ftnlen)4, (
		    ftnlen)4);
	    inm[ily - 1] = 1;
	    goto L273;
	}
L272:
	;
    }
    goto L275;
/* .....END OF SECTION TO FIND ZERO DISTANCE MODE. */
L273:
    if ((inform_1.info & 1) > 0) {
	hopkm = don_1.gcdkm / nnow;
	s_wsfe(&io___52);
	do_fio(&c__1, (char *)&nnow, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&hopkm, (ftnlen)sizeof(real));
	do_fio(&c__1, modz, (ftnlen)3);
	do_fio(&c__1, (char *)&inum, (ftnlen)sizeof(integer));
	e_wsfe();
    }
L275:
    *nummod = 0;
    for (ilm = 1; ilm <= 6; ++ilm) {
	if (modes_1.hpmod[ilm + k * 6 - 7] < 0.f) {
	    goto L276;
	}
	++(*nummod);
L276:
	;
    }
    regmod_();
    if (ireset == 1) {
/* .......RESTORE CIRCUIT MUF PARAMETERS */
	for (il = 1; il <= 3; ++il) {
	    mufs_1.sigl[il - 1] = osigl[il - 1];
	    mufs_1.sigu[il - 1] = osigu[il - 1];
	    mufs_1.yfot[il - 1] = oyfot[il - 1];
	    mufs_1.yhpf[il - 1] = oyhpf[il - 1];
/* L245: */
	    mufs_1.ymuf[il - 1] = oymuf[il - 1];
	}
    }
    return 0;
} /* inmuf_ */

