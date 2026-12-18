/* ./voacapw/findf.f -- translated by f2c (version 20200916).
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
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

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

struct {
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

/* Table of constant values */

static integer c__1 = 1;

/* ###findf.for */
/* Subroutine */ int findf_(integer *k)
{
    /* Initialized data */

    static integer itype[3] = { 1,2,3 };

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    double cos(doublereal), asin(doublereal);

    /* Local variables */
    static integer icuspmax, icuspskp, ia, ih, il;
    static real hp, fv, ht, fc2;
    static integer iaf;
    static real del, phe;
    static char itf[1];
    static real gdr, sph, xhp;
    static integer jfhz, ilow;
    static real xfsq, xmut;
    static integer ihigh;
    static real rcosd;
    static integer icusp;
    static real slopd, slope;
    extern /* Subroutine */ int penang_(integer *);
    static real skpsph;

    /* Fortran I/O blocks */
    static cilist io___6 = { 0, 99, 0, "(A1,/,/,18X,8H  FREQ  ,F7.3,8H   NAN"
	    "G ,I4,8H  AMIND , F6.2,/,31X,12HCONTROL AREA,I4,/,16X,20HPENETRA"
	    "TION ANGLES  , 3F8.3)", 0 };
    static cilist io___7 = { 0, 99, 0, "(/,A,A,/)", 0 };
    static cilist io___30 = { 0, 99, 0, "(2I5,F11.1,F7.2,F8.2,F6.2,F9.2,I4,F"
	    "8.3,F7.2))", 0 };
    static cilist io___31 = { 0, 99, 0, "(/,5H SKIP,I5,F11.1,F7.2,F8.2,F6.2,"
	    "F9.2,I4,F8.3,/,A, I5,F11.1)", 0 };


/* -------------------------------- */

/*     THIS ROUTINE DOES AREA COVERAGE FOR A SPECIFIED FREQUENCY */
/*     (FIND ALL MODES FOR AN OPERATING FREQUENCY) */
/*     INSERTS PENETRATION ANGLES INTO THE ANGLE TABLE AND COMPUTES ALL */
/*     RAY PATH PARAMETERS FOR EACH ANGLE AT THE FREQUENCY "FREQ" */

/*     FREQ  GIVEN OPERATING FREQUENCY  - MHZ- */
/*     GHOP  GIVEN GROUND DISTANCE -RADIANS- */
/*     DELPEN(3,5) PENETRATION ANGLE FOR FREQUENCY FMHZ -DEGREES- */


/*     DELMOD(6,5)  TAKE OFF ANGLE AT FMHZ,GHOP -DEGREES- */
/*     HPMOD (6,5)  VIRTUAL HEIGHT AT FMHZ,GHOP -KM- */
/*     HTMOD (6,5)  TRUE    HEIGHT AT FMHZ,GHOP -KM- */
/*     DSKPKM       SKIP DISTANCE AT FMHZ,GHOP -KM- */
/*     DELSKP       TAKE OFF ANGLE FOR SKIP DISTANCE -DEGREES- */
/*     HPSKP        VIRTUAL HEIGHT FOR SKIP DISTANCE -KM- */
/*     HTSKP        TRUE    HEIGHT FOR SKIP DISTANCE -KM- */
/*     NANG IS THE HIGHEST ANGLE NUMBER (PRESET IN SUBROUTINE SANG) */

/*     K IS THE SAMPLE AREA */
/*     ICUSP IS THE INSERT CUSP INDEX */
/*     (=-1 FOR NOT IN, =0 FOR ONE SIDE IN, =1 FOR FINISHED) */
/*     IH IS THE HEIGHT INDEX FOR COMMON/RAYS/ (FROM 1 TO 30) */
/*     ILOW IS THE LOWER LIMIT (IH) FOR LAYER */
/*     IHIGH IS THE UPPER LIMIT (IH) FOR LAYER */
/*     IA IS THE ANGLE INDEX FOR COMMON/RAYS/ (1 TO NANG .LE. 40) */
/*     IAF IS THE ANGLE INDEX FOR COMMON/REFLX/ (1 TO 45) */
/*     IFOB IS IN KHZ */

/*  LONG PATH PARAMETERS,SEE SUBR LNGPAT. */
    jfhz = 1e3f * frq_1.freq;
    reflx_1.dmaxkm[*k - 1] = 0.f;
    reflx_1.dskpkm[*k - 1] = 1e4f;
    for (ia = 1; ia <= 45; ++ia) {
	reflx_1.hpflx[ia + *k * 45 - 46] = 0.f;
	reflx_1.delfx[ia + *k * 45 - 46] = 0.f;
/* L100: */
	reflx_1.gdflx[ia + *k * 45 - 46] = 0.f;
    }
    fc2 = ron_1.fi[*k * 3 - 1] * ron_1.fi[*k * 3 - 1];

/*     FIND PENETRATION ANGLES */

    penang_(k);
    *(unsigned char *)itf = '\f';
    if ((inform_1.info & 32) > 0 || (inform_1.info & 8) > 0) {
	s_wsfe(&io___6);
	do_fio(&c__1, itf, (ftnlen)1);
	do_fio(&c__1, (char *)&frq_1.freq, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&rays_1.nang, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&don_1.amind, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&(*k), (ftnlen)sizeof(integer));
	for (ia = 1; ia <= 3; ++ia) {
	    do_fio(&c__1, (char *)&reflx_1.delpen[ia + *k * 3 - 4], (ftnlen)
		    sizeof(real));
	}
	e_wsfe();
	s_wsfe(&io___7);
	do_fio(&c__1, "  IDX  CUSP  DISTANCE  ANGLE V", (ftnlen)30);
	do_fio(&c__1, "IRTUAL M.CORR   TRUE  MODE  FVERT COLL-ADJ", (ftnlen)
		42);
	e_wsfe();
    }
    ia = 0;
    iaf = 1;

/*     SET  LAYER */

/* .....SET FOR E LAYER */
    icusp = -1;
    il = 1;
    ih = 1;
    ilow = 1;
    ihigh = 10;
    goto L275;
/* .....SET FOR F LAYER */
L225:
    ih = 11;
    ilow = 11;
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L235;
    } else {
	goto L245;
    }
/* .....SET FOR F2 LAYER ONLY */
L235:
    il = 3;
    icusp = -1;
    ihigh = 30;
L236:
    goto L275;
/* .....SET FOR F1 LAYER */
L245:
    il = 2;
    icusp = -1;
    ihigh = 20;
    goto L236;
/* .....SET FOR F2 LAYER */
L255:
    il = 3;
    icusp = -1;
    ilow = ihigh + 1;
    ihigh = 30;
    ih = 21;
    goto L236;
L265:
    switch (il) {
	case 1:  goto L225;
	case 2:  goto L255;
	case 3:  goto L400;
    }
/* .....START OF SEARCH */
L275:
/* .....CHECK TO SEE IF ANY MODES FROM THIS LAYER */
    if (reflx_1.delpen[il + *k * 3 - 4] <= 0.f) {
	goto L265;
    } else {
	goto L285;
    }
/* .....CHECK IF PENETRATED ALL LAYERS */
L285:
    if (reflx_1.delpen[il + *k * 3 - 4] - 89.99f <= 0.f) {
	goto L295;
    } else {
	goto L400;
    }
/* .....INCREMENT ANGLE */
L295:
    ++ia;
/* .....STOP IF THERE ARE MORE HOPS THAN REASONABLE */
    if (ia - rays_1.nang <= 0) {
	goto L300;
    } else {
	goto L400;
    }
L300:
/* .....CHECK TO SEE IF LAYER WAS PENETRATED */
    if (reflx_1.delpen[il + *k * 3 - 4] - rays_1.ang[ia - 1] <= 0.f) {
	goto L345;
    } else {
	goto L305;
    }
/* .....SEARCH FOR FREQUENCY */
L305:
    if (rays_1.ifob[ia + (ilow + *k * 30) * 40 - 1241] - jfhz >= 0) {
	goto L325;
    } else {
	goto L306;
    }
L306:
    if (ih - ihigh >= 0) {
	goto L275;
    } else {
	goto L315;
    }
L315:
    if ((i__1 = rays_1.ifob[ia + (ih + *k * 30) * 40 - 1241] - jfhz) < 0) {
	goto L335;
    } else if (i__1 == 0) {
	goto L325;
    } else {
	goto L330;
    }
/* .....EXACT FREQUENCY TO THREE PLACES (IN MHZ) */
L325:
    reflx_1.delfx[iaf + *k * 45 - 46] = rays_1.ang[ia - 1];
    reflx_1.htflx[iaf + *k * 45 - 46] = ron_1.htrue[ih + *k * 30 - 31];
    reflx_1.afflx[iaf + *k * 45 - 46] = ron_1.afac[ih + *k * 30 - 31];
    fv = ron_1.fvert[ih + *k * 30 - 31];
    hp = ron_1.hprim[ih + *k * 30 - 31];
    reflx_1.imode[iaf + *k * 45 - 46] = itype[il - 1];
    goto L375;
/* .....INCREMENT HEIGHT INDEX */
L330:
    ++ih;
    goto L305;
L335:
    if (rays_1.ifob[ia + (ih + 1 + *k * 30) * 40 - 1241] - jfhz >= 0) {
	goto L340;
    } else {
	goto L330;
    }
/* .....BEGIN INTERPOLATION */
L340:
    slopd = (real) (rays_1.ifob[ia + (ih + 1 + *k * 30) * 40 - 1241] - 
	    rays_1.ifob[ia + (ih + *k * 30) * 40 - 1241]);
    slopd = max(1.f,slopd);
    slope = (real) (jfhz - rays_1.ifob[ia + (ih + *k * 30) * 40 - 1241]);
    slope /= slopd;
    reflx_1.htflx[iaf + *k * 45 - 46] = ron_1.htrue[ih + *k * 30 - 31] + 
	    slope * (ron_1.htrue[ih + 1 + *k * 30 - 31] - ron_1.htrue[ih + *k 
	    * 30 - 31]);
    fv = ron_1.fvert[ih + *k * 30 - 31] + slope * (ron_1.fvert[ih + 1 + *k * 
	    30 - 31] - ron_1.fvert[ih + *k * 30 - 31]);
    reflx_1.delfx[iaf + *k * 45 - 46] = rays_1.ang[ia - 1];
    hp = ron_1.hprim[ih + *k * 30 - 31] + slope * (ron_1.hprim[ih + 1 + *k * 
	    30 - 31] - ron_1.hprim[ih + *k * 30 - 31]);
    reflx_1.afflx[iaf + *k * 45 - 46] = ron_1.afac[ih + *k * 30 - 31] + slope 
	    * (ron_1.afac[ih + 1 + *k * 30 - 31] - ron_1.afac[ih + *k * 30 - 
	    31]);
    reflx_1.imode[iaf + *k * 45 - 46] = itype[il - 1];
/* .....END INTERPOLATION */
    goto L375;
/* .....BEGIN INSERT OF CUSP */
L345:
    reflx_1.delfx[iaf + *k * 45 - 46] = reflx_1.delpen[il + *k * 3 - 4];
    reflx_1.htflx[iaf + *k * 45 - 46] = ron_1.htrue[ihigh + *k * 30 - 31];
    reflx_1.afflx[iaf + *k * 45 - 46] = ron_1.afac[ihigh + *k * 30 - 31];
    fv = ron_1.fvert[ihigh + *k * 30 - 31];
    hp = ron_1.hprim[ihigh + *k * 30 - 31];
/* .....KEEP ANGLE COUNT CORRECT */
    --ia;
    icusp = 0;
    reflx_1.imode[iaf + *k * 45 - 46] = itype[il - 1];
/* .....END OF INSERT CUSP */
    goto L375;
/* .....F2 IS THE LAST LAYER */
L350:
    if (il - 3 >= 0) {
	goto L400;
    } else {
	goto L355;
    }
/* .....IS NEXT LAYER POSSIBLE */

/* .....BEGIN INSERT CUSP FOR NEXT LAYER */
L355:
    if (reflx_1.delpen[il + *k * 3 - 4] - 89.9f >= 0.f) {
	goto L400;
    } else {
	goto L360;
    }
L360:
    reflx_1.delfx[iaf + *k * 45 - 46] = reflx_1.delfx[iaf - 1 + *k * 45 - 46] 
	    + .001f;
    reflx_1.htflx[iaf + *k * 45 - 46] = ron_1.htrue[ihigh + 1 + *k * 30 - 31];
    reflx_1.afflx[iaf + *k * 45 - 46] = ron_1.afac[ihigh + 1 + *k * 30 - 31];
    fv = ron_1.fvert[ihigh + 1 + *k * 30 - 31];
    hp = ron_1.hprim[ihigh + 1 + *k * 30 - 31];
    icusp = 1;
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L365;
    } else {
	goto L370;
    }
L365:
    reflx_1.imode[iaf + *k * 45 - 46] = itype[2];
    goto L375;
L370:
    reflx_1.imode[iaf + *k * 45 - 46] = itype[il];
/* .....END OF INSERT CUSP FOR NEXT LAYER */
L375:
/*  CORRECT MARTYN S THEOREM */
/* .....MARTYN"S THEOREM ASSUMES FLAT IONOSPHERE */
/* .....THIS IS A CORRECTION FOR A SPHERICAL IONOSPHERE */
    del = reflx_1.delfx[iaf + *k * 45 - 46] * con_1.d2r;
    rcosd = con_1.rz * (real)cos(del);
    xfsq = frq_1.freq * frq_1.freq / fc2;
    ht = reflx_1.htflx[iaf + *k * 45 - 46];
    xmut = 1.f - fv * fv / (frq_1.freq * frq_1.freq);
    xhp = (hp - ht) / con_1.rz;
    sph = xfsq * xmut * xhp * (ht + (con_1.rz + ht) * 2.f * xhp);
/* .....SPH=amin1(SPH,60.) */
/* ANCEL      IF(IAND(INFO,8).GT.0)THEN */
/* ANCEL        WRITE(99,'(2(A,I2),3(A,F7.2))')' "FINDF" LAYER=',IL, */
/* ANCEL     1'  IAF=',IAF,'  FREQ=',FREQ,'  HP=',HP,'  MARTYN CORR=',SPH */
/* ANCEL      ENDIF */
    hp += sph;
    phe = rcosd / (con_1.rz + hp);
    phe = (real)asin(phe);
    gdr = con_1.rz * 2.f * (con_1.pio2 - del - phe);
/* .....GROUND DISTANCE (KM) */
    reflx_1.gdflx[iaf + *k * 45 - 46] = gdr;
    reflx_1.hpflx[iaf + *k * 45 - 46] = hp;
    reflx_1.fvflx[iaf + *k * 45 - 46] = fv;
/* .....BEGIN TO FIND SKIP DISTANCE (MINIMUM) */
    if (reflx_1.dskpkm[*k - 1] - gdr <= 0.f) {
	goto L385;
    } else {
	goto L380;
    }
L380:
    reflx_1.dskpkm[*k - 1] = gdr;
    reflx_1.delskp[*k - 1] = reflx_1.delfx[iaf + *k * 45 - 46];
    reflx_1.htskp[*k - 1] = ht;
    reflx_1.hpskp[*k - 1] = hp;
    reflx_1.fvskp[*k - 1] = fv;
    reflx_1.iskp[*k - 1] = itype[il - 1];
    skpsph = sph;
    icuspskp = icusp;
/* .....END OF FINDING SKIP DISTANCE */
L385:
    if (reflx_1.dmaxkm[*k - 1] - gdr <= 0.f) {
	goto L390;
    } else {
	goto L395;
    }
L390:
    if (reflx_1.delfx[iaf + *k * 45 - 46] - don_1.amind >= 0.f) {
	goto L391;
    } else {
	goto L395;
    }
/* .....FIND MAXIMUM DISTANCE */
L391:
    reflx_1.dmaxkm[*k - 1] = gdr;
    icuspmax = icusp;
L395:
/* .....INCREMENT INDEX FOR COMMON/REFLX/ (MAXIMUM IS 45) */
    if ((inform_1.info & 32) > 0 || (inform_1.info & 8) > 0) {
	s_wsfe(&io___30);
	do_fio(&c__1, (char *)&iaf, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&icusp, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&reflx_1.gdflx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.delfx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.hpflx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&sph, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.htflx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.imode[iaf + *k * 45 - 46], (ftnlen)
		sizeof(integer));
	do_fio(&c__1, (char *)&reflx_1.fvflx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.afflx[iaf + *k * 45 - 46], (ftnlen)
		sizeof(real));
	e_wsfe();
    }
    losx_1.iaftxr[*k - 1] = iaf;
    ++iaf;
    if (iaf - 45 <= 0) {
	goto L396;
    } else {
	goto L400;
    }
L396:
    if (icusp < 0) {
	goto L275;
    } else if (icusp == 0) {
	goto L350;
    } else {
	goto L265;
    }
L400:
/* .....END OF INSERT CUSP  (IE CUSP FINISHED) */
    if ((inform_1.info & 32) > 0 || (inform_1.info & 8) > 0) {
	s_wsfe(&io___31);
	do_fio(&c__1, (char *)&icuspskp, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&reflx_1.dskpkm[*k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.delskp[*k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.hpskp[*k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&skpsph, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.htskp[*k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&reflx_1.iskp[*k - 1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&reflx_1.fvskp[*k - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, " MAX ", (ftnlen)5);
	do_fio(&c__1, (char *)&icuspmax, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&reflx_1.dmaxkm[*k - 1], (ftnlen)sizeof(real));
	e_wsfe();
    }
    return 0;
} /* findf_ */

