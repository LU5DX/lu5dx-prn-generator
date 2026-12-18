/* ./voacapw/fdist.f -- translated by f2c (version 20200916).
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
    real delfx[135]	/* was [45][3] */, hpflx[135]	/* was [45][3] */, 
	    htflx[135]	/* was [45][3] */, gdflx[135]	/* was [45][3] */, 
	    fvflx[135]	/* was [45][3] */, dskpkm[3], delskp[3], hpskp[3], 
	    htskp[3], dmaxkm[3], fvskp[3];
    integer iskp[3], imode[135]	/* was [45][3] */;
    real afflx[135]	/* was [45][3] */, delpen[15]	/* was [3][5] */, gml[
	    135]	/* was [45][3] */, fhp[135]	/* was [45][3] */;
} reflx_;

#define reflx_1 reflx_

struct {
    real ghop, delmod[18]	/* was [6][3] */, hpmod[18]	/* was [6][3] 
	    */, htmod[18]	/* was [6][3] */, fvmod[18]	/* was [6][3] 
	    */;
    integer itmod[18]	/* was [6][3] */;
    real afmod[18]	/* was [6][3] */;
} modes_;

#define modes_1 modes_

struct {
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* Table of constant values */

static integer c__1 = 1;
static integer c__6 = 6;

/* ###fdist.for */
/* Subroutine */ int fdist_(integer *ihop, integer *k, integer *nummod)
{
    /* Initialized data */

    static char mlay[3*3] = "  E" " F1" " F2";

    /* System generated locals */
    real r__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    double sin(doublereal), cos(doublereal), atan(doublereal), sqrt(
	    doublereal);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer i__, ih, il, im;
    static real hp, ht, st, hp1, hp2, ht1, ht2, phe, dth;
    static integer ilm;
    static real dth2, thet;
    static char modz[3*6];
    static real tanp, sphi, dhopkm;

    /* Fortran I/O blocks */
    static cilist io___22 = { 0, 99, 0, "(16h \"FDIST\"   Nhop=,I1,3x,6hHopk"
	    "m=,f6.0,7h  Mods=,      I1,3X,6A3)", 0 };


/* -------------------------------- */

/*     THIS ROUTINE FINDS UP TO SIX RAYSETS FOR THE CURRENT HOP DISTANCE */
/*     (SET IN SUBROUTINE LUFFY) AND FREQUENCY */
/*     LOOK FOR E, F1 AND F2 LOW ANGLES AND HIGH ANGLES */

/*     K IS THE SAMPLE AREA (USED AS AN INDEX) */

    for (i__ = 1; i__ <= 6; ++i__) {
/* L1: */
	s_copy(modz + (i__ - 1) * 3, "   ", (ftnlen)3, (ftnlen)3);
    }
/* $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ */
/* .....DHOP= HOP DISTANCE KM */
    dhopkm = modes_1.ghop * con_1.rz;
    for (im = 1; im <= 6; ++im) {
/* .....THIS INDICATES NO MODE */
	modes_1.hpmod[im + *k * 6 - 7] = -1.f;
/* L100: */
	modes_1.itmod[im + *k * 6 - 7] = 5;
    }
/* RMFORT      IF (DHOPKM - DMAXKM (K))135, 230, 230 */
/* cc      IF(DHOPKM+0.1.GT.DMAXKM(K)) GO TO 230 */
/*    The code below was done to fix a problem of no modes being found. */
/*    This was done 1/10/97 by Greg Hand.  Apparently the original line */
/*    was commented out with CRMFORT.  I am assuming this was done by NRL to */
/*    solve some problem with Ryan McFarlan Fortran compiler. */
    if (dhopkm >= reflx_1.dmaxkm[*k - 1]) {
	goto L230;
    }
    ih = 0;
    il = 0;
L140:
    ++il;
L145:
    ++ih;
    if (ih > 44) {
	goto L230;
    }
    if (reflx_1.hpflx[ih + 1 + *k * 45 - 46] <= 0.f) {
	goto L230;
    }
    if ((r__1 = reflx_1.gdflx[ih + *k * 45 - 46] - reflx_1.gdflx[ih + 1 + *k *
	     45 - 46]) < 0.f) {
	goto L170;
    } else if (r__1 == 0) {
	goto L160;
    } else {
	goto L215;
    }
/* cc  160 IF(DHOPKM - GDFLX(IH, K)) 145, 165, 145 */
L160:
    if ((r__1 = dhopkm - reflx_1.gdflx[ih + *k * 45 - 46], abs(r__1)) <= 
	    .001f) {
	goto L145;
    }
L165:
    modes_1.delmod[il + *k * 6 - 7] = reflx_1.delfx[ih + *k * 45 - 46];
    modes_1.hpmod[il + *k * 6 - 7] = reflx_1.hpflx[ih + *k * 45 - 46];
    modes_1.htmod[il + *k * 6 - 7] = reflx_1.htflx[ih + *k * 45 - 46];
    modes_1.itmod[il + *k * 6 - 7] = reflx_1.imode[ih + *k * 45 - 46];
    modes_1.afmod[il + *k * 6 - 7] = reflx_1.afflx[ih + *k * 45 - 46];
    modes_1.fvmod[il + *k * 6 - 7] = reflx_1.fvflx[ih + *k * 45 - 46];
    goto L305;
L170:
    if ((r__1 = reflx_1.gdflx[ih + *k * 45 - 46] - dhopkm) < 0.f) {
	goto L175;
    } else if (r__1 == 0) {
	goto L165;
    } else {
	goto L145;
    }
L175:
    if ((r__1 = dhopkm - reflx_1.gdflx[ih + 1 + *k * 45 - 46]) < 0.f) {
	goto L180;
    } else if (r__1 == 0) {
	goto L176;
    } else {
	goto L145;
    }
L176:
    ++ih;
    goto L165;
L180:
    dth2 = reflx_1.gdflx[ih + 1 + *k * 45 - 46] - reflx_1.gdflx[ih + *k * 45 
	    - 46];
    if (abs(dth2) - .001f <= 0.f) {
	goto L165;
    } else {
	goto L185;
    }
L185:
    dth = dhopkm - reflx_1.gdflx[ih + *k * 45 - 46];
/* .....BEGINNING OF SECTION TO SEARCH IN TABLE, DO LINEAR INTERPOLATION */
    thet = dhopkm * .5f / con_1.rz;
    hp1 = reflx_1.hpflx[ih + *k * 45 - 46];
    hp2 = reflx_1.hpflx[ih + 1 + *k * 45 - 46];
    ht1 = reflx_1.htflx[ih + *k * 45 - 46];
    ht2 = reflx_1.htflx[ih + 1 + *k * 45 - 46];
    hp = hp1 + (hp2 - hp1) * dth / dth2;
    ht = ht1 + (ht2 - ht1) * dth / dth2;
    modes_1.afmod[il + *k * 6 - 7] = reflx_1.afflx[ih + *k * 45 - 46] + (
	    reflx_1.afflx[ih + 1 + *k * 45 - 46] - reflx_1.afflx[ih + *k * 45 
	    - 46]) * dth / dth2;
    modes_1.hpmod[il + *k * 6 - 7] = hp;
    st = (real)sin(thet);
    tanp = st / (1.f - (real)cos(thet) + hp / con_1.rz);
    phe = (real)atan(tanp);
/* .....BUT FORCE CORRECT GEOMETRY BY CALCULATING RADIATION ANGLE AND */
/* .....SNELL"S LAW BY CALCULATING FV */
    modes_1.delmod[il + *k * 6 - 7] = (con_1.pio2 - phe - thet) * con_1.r2d;
    sphi = con_1.rz * (real)cos((real)(modes_1.delmod[il + *k * 6 - 7] * 
	    con_1.d2r)) / (con_1.rz + ht);
    sphi = 1.f - sphi * sphi;
    sphi = max(sphi,1e-6f);
    modes_1.fvmod[il + *k * 6 - 7] = frq_1.freq * (real)sqrt(sphi);
    modes_1.htmod[il + *k * 6 - 7] = ht;
    modes_1.itmod[il + *k * 6 - 7] = reflx_1.imode[ih + *k * 45 - 46];
/* .....CHECK ON MINIMUM ANGLE AFTER INTERPOLATION */
L305:
    if (modes_1.delmod[il + *k * 6 - 7] >= don_1.amind) {
	goto L315;
    }
    modes_1.hpmod[il + *k * 6 - 7] = -(r__1 = modes_1.hpmod[il + *k * 6 - 7], 
	    abs(r__1));
    goto L145;
/* .....END OF SECTION TO SEARCH IN TABLE, DO LINEAR INTERPOLATION */
/*  added from ICEPAC fdist */
L315:
    if (il - 6 >= 0) {
	goto L230;
    } else {
	goto L140;
    }
L215:
    if ((r__1 = reflx_1.gdflx[ih + *k * 45 - 46] - dhopkm) < 0.f) {
	goto L145;
    } else if (r__1 == 0) {
	goto L165;
    } else {
	goto L220;
    }
L220:
    if ((r__1 = dhopkm - reflx_1.gdflx[ih + 1 + *k * 45 - 46]) < 0.f) {
	goto L145;
    } else if (r__1 == 0) {
	goto L176;
    } else {
	goto L180;
    }
L230:
    *nummod = 0;
    for (ilm = 1; ilm <= 6; ++ilm) {
	if (modes_1.hpmod[ilm + *k * 6 - 7] < 0.f) {
	    goto L236;
	}
	++(*nummod);
	s_copy(modz + (*nummod - 1) * 3, mlay + (modes_1.itmod[ilm + *k * 6 - 
		7] - 1) * 3, (ftnlen)3, (ftnlen)3);
L236:
	;
    }
    if ((inform_1.info & 1) > 0) {
	s_wsfe(&io___22);
	do_fio(&c__1, (char *)&(*ihop), (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&dhopkm, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&(*nummod), (ftnlen)sizeof(integer));
	do_fio(&c__6, modz, (ftnlen)3);
	e_wsfe();
    }
    return 0;
} /* fdist_ */

