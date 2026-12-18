/* ./voacapw/lngpat.f -- translated by f2c (version 20200916).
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
    integer lui, luo, lu2, lu5, lu6, lu15, lu16, lu20, lu25, lu26, lu35;
} files_;

#define files_1 files_

struct {
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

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
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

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
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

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
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

/* Table of constant values */

static integer c__1 = 1;

/* ###lngpat.for */
/* Subroutine */ int lngpat_(void)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    double cos(doublereal), sqrt(doublereal), atan(doublereal), r_lg10(real *)
	    ;
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfi(icilist *), e_wsfi(void);

    /* Local variables */
    static integer k;
    static real p, af, df, ch;
    static integer ia;
    static real di, am, dm, dt, dr;
    static integer is, jj;
    static char mr[1];
    static real del;
    static char itf[1];
    static real hpx, phe, ray, xlm, xlf, xlt, xlr, cpr;
    extern /* Subroutine */ int babs_(real *, real *, real *, real *);
    static real free, sphe, ptot, dikm, gmkm;
    extern /* Subroutine */ int tabs_(real *, real *, real *, real *);
    static real fhop;
    static integer itry;
    static real rcosd;
    extern /* Subroutine */ int convh_(real *, real *, real *, real *, real *,
	     real *, real *);
    static real gloss, tlosl;
    extern real pwrdb_(real *);
    static real dummy, zlmuf, zlfot, zlhpf, dslff, dsuff;
    static integer nhops;
    extern real prbmuf_(real *, real *, real *, integer *);
    static char outdat[25];
    extern /* Subroutine */ int gettop_(real *, real *);

    /* Fortran I/O blocks */
    static cilist io___38 = { 0, 99, 0, "(A1,20X,20hCONTROL AREA NUMBER ,I2,"
	    "3X,11HMOST RELIAB,  3HLE ,I3,/,44H IDX    ABSORP   DEV LOS    OB"
	    "SCUR    GR LOS,4X,  31HA.GAIN   GN-LOS   F HOP  TO ANG,/)", 0 };
    static icilist io___42 = { 0, outdat, 0, "(F9.2,F8.4,F8.3)", 25, 1 };
    static icilist io___44 = { 0, outdat+9, 0, "(1H*)", 1, 1 };
    static icilist io___45 = { 0, outdat+17, 0, "(1H*)", 1, 1 };
    static cilist io___46 = { 0, 99, 0, "(I4,A1,5F10.2,A25)", 0 };
    static cilist io___48 = { 0, 99, 0, "(/,/,  14H  NUMBER HOPS ,I3,22H  MO"
	    "ST RELIABLE MODES:,  8H   XMTR ,I3,8H   RCVR ,I3,/,11H  F.S.LOSS"
	    " ,F8.2,3X,8H F-DAYS ,  6H XMTR ,F5.2,6H RCVR ,F5.2)", 0 };


/* -------------------------------- */

/*     THIS SUBROUTINE PUTS THE LONG PATH MODE TOGETHER */

/* ========================================================== */
/* .....LTXRGM(1) .GE. 1 AND LTXRGM(2) .GE. 1 SINCE OVER-THE-MUF ADDED */
    if ((real) lpath_1.ltxrgm[0] <= 0.f) {
	return 0;
    }
    if ((real) lpath_1.ltxrgm[1] <= 0.f) {
	return 0;
    }
/* .....AVERAGE TAKE-OFF ANGLE */
    del = con_1.d2r * .5f * (reflx_1.delfx[lpath_1.ltxrgm[0] - 1] + 
	    reflx_1.delfx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]);
/* .....AVERAGE VIRTUAL HEIGHT */
    hpx = (reflx_1.hpflx[lpath_1.ltxrgm[0] - 1] + reflx_1.hpflx[
	    lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) * .5f;
    rcosd = con_1.rz * (real)cos(del);
    sphe = rcosd / (con_1.rz + hpx);
    phe = (real)atan((real)(sphe / (real)sqrt((real)(1.f - sphe * sphe))));
    dt = reflx_1.gdflx[lpath_1.ltxrgm[0] - 1] * .5f / con_1.rz;
    dr = reflx_1.gdflx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46] * .5f / 
	    con_1.rz;
    ray = con_1.rz * (real)cos((real)(phe + del)) / sphe;
/* .....FREE-SPACE CONVERGENCE FACTOR */
    convh_(&don_1.gcd, &phe, &del, &hpx, &ray, &ch, &ptot);
/* .....FREE-SPACE LOSS */
    r__1 = ptot * .6214f * frq_1.freq;
    free = (real)r_lg10(&r__1) * 20.f + 36.58f - ch;
/* .....IONOSPHERIC DISTANCE */
    di = don_1.gcd - dt - dr;
    dikm = di * con_1.rz;
    if (dikm <= -1.f) {
	dm = 0.f;
	am = 0.f;
	af = 0.f;
	df = 0.f;
	gmkm = 0.f;
    } else {
/* .....OVER-THE-TOP DISTANCE */
	gettop_(&dikm, &gmkm);
	dm = gmkm / con_1.rz;
	df = di - dm;
	df = max(df,0.f);
/* .....LOSS PER KILOMETER */
	tabs_(&del, &hpx, &dm, &am);
	babs_(&del, &hpx, &df, &af);
    }
/* .....LOSSES */
    xlm = am * dm * con_1.rz;
    xlf = af * df * con_1.rz;
/*  LOSS AT TRANSMITTER END. */
    xlt = (losx_1.andvx[lpath_1.ltxrgm[0] - 1] + losx_1.advx[lpath_1.ltxrgm[0]
	     - 1]) / 2.f;
/*  LOSS AT RECEIVER END */
    xlr = (losx_1.andvx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46] + 
	    losx_1.advx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) / 2.f;
/* .....AVERAGE GROUND LOSS */
    gloss = (losx_1.grlosx[lpath_1.ltxrgm[0] - 1] + losx_1.grlosx[
	    lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) * .5f;
    fhop = df / (dr + dt);
    fhop = max(fhop,1.f);
    allmode_1.nmmod = 1;
/* .....TRANSMISSION LOSS */
/* cc      write(luo,108) df,di,dm,gcd,dt,dr,dikm */
/* cc108   format('df=',6f10.6,f10.3) */
/* cc      write(luo,109) xlf,af,df,rz */
/* cc109   format('xlf=',f10.3,f10.6,f10.6,f10.3) */
/* cc      write(luo,111) FREE,XLT,XLM,XLF,XLR,FHOP,GLOSS,ASM */
/* cc111   format('free=',8f10.3) */
    tlosl = free + xlt + xlm + xlf + xlr + (fhop - 1.f) * gloss + 
	    sigd_1.asm__ - losx_1.tgainx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] *
	     45 - 46] - losx_1.tgainx[lpath_1.ltxrgm[0] - 1];
/* cc      write(luo,'(''tlosl='',f10.3)') tlosl */
    allmode_1.grlos[0] = gloss;
    allmode_1.hn[0] = don_1.gcd * .5f / (dr + dt);
/* .....NUMBER OF HOPS */
    allmode_1.hn[0] = max(1.f,allmode_1.hn[0]);
/* .....VIRTUAL HEIGHT */
    allmode_1.hp[0] = hpx;
/* .....ANTENNA GAIN */
    allmode_1.rgain[0] = losx_1.tgainx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 
	    45 - 46];
    allmode_1.tgain[0] = losx_1.tgainx[lpath_1.ltxrgm[0] - 1];
    allmode_1.eff[0] = losx_1.efflp[lpath_1.ltxrgm[1] - 1];
/* .....TIME DELAY */
    allmode_1.timed[0] = ptot / con_1.vofl;
    allmode_1.tloss[0] = tlosl;
/* .....TRANSMISSION ANGLE */
    allmode_1.b[0] = reflx_1.delfx[lpath_1.ltxrgm[0] - 1];
/* .....RECEPTION ANGLE */
    allmode_1.b[1] = reflx_1.delfx[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 
	    46];
/* .....MODE TYPE */
    allmode_1.nmode[0] = reflx_1.imode[lpath_1.ltxrgm[0] - 1];
    allmode_1.nmode[1] = reflx_1.imode[lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 
	    45 - 46];
    allmode_1.fslos[0] = free;
    allmode_1.adv[0] = (losx_1.advx[lpath_1.ltxrgm[0] - 1] + losx_1.advx[
	    lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) * .5f;
    allmode_1.abps[0] = (losx_1.andvx[lpath_1.ltxrgm[0] - 1] + losx_1.andvx[
	    lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) * .5f;
    allmode_1.obf[0] = (losx_1.aofx[lpath_1.ltxrgm[0] - 1] + losx_1.aofx[
	    lpath_1.ltxrgm[1] + frq_1.itxrcp[1] * 45 - 46]) * .5f;
    allmode_1.sigpow[0] = (real)pwrdb_(&frq_1.freq) - tlosl;
/* .....FIELD STRENGTH */
    allmode_1.fldst[0] = (real)pwrdb_(&frq_1.freq) + 107.2f + (real)r_lg10(&
	    frq_1.freq) * 20.f - tlosl - allmode_1.rgain[0];
/* .....SNR */
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------            SN(1) = SIGPOW(1) - RCNSE */
    allmode_1.sn[0] = allmode_1.sigpow[0] - anois_1.rcnse - allmode_1.eff[0];
    itry = 1;
    is = allmode_1.nmode[0];
L200:
    dummy = mufs_1.ymuf[is - 1];
    p = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &is);
    zlmuf = (real)r_lg10(&p) * -10.f;
    dummy = mufs_1.yfot[is - 1];
    p = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &is);
    zlfot = (real)r_lg10(&p) * -10.f;
    dummy = mufs_1.yhpf[is - 1];
    p = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &is);
    zlhpf = (real)r_lg10(&p) * -10.f;
    cpr = mufs_1.fvmuf[is - 1] / mufs_1.ymuf[is - 1];
    sigd_1.dslf = (zlfot - zlmuf) / cpr;
    sigd_1.dsuf = (zlmuf - zlhpf) / cpr;
    if (itry - 1 <= 0) {
	goto L250;
    } else {
	goto L260;
    }
L250:
    if (is - allmode_1.nmode[1] != 0) {
	goto L255;
    } else {
	goto L265;
    }
L255:
    itry = 2;
    is = allmode_1.nmode[1];
    dslff = sigd_1.dslf;
    dsuff = sigd_1.dsuf;
    goto L200;
L260:
    sigd_1.dsuf = (sigd_1.dsuf + dsuff) * .5f;
    sigd_1.dslf = (sigd_1.dslf + dslff) * .5f;
L265:
    allmode_1.tllow[0] = sigd_1.dsl + allmode_1.hn[0] * sigd_1.dslf;
    allmode_1.tlhgh[0] = sigd_1.dsu + allmode_1.hn[0] * sigd_1.dsuf;
/* .....LOWER DECILE */
    allmode_1.tllow[0] = min(allmode_1.tllow[0],25.f);
/* .....UPPER DECILE */
    allmode_1.tlhgh[0] = min(allmode_1.tlhgh[0],25.f);
/* -------------------------------- */
    if ((inform_1.info & 128) > 0) {
	*(unsigned char *)itf = '\f';
	for (jj = 1; jj <= 2; ++jj) {
	    s_wsfe(&io___38);
	    do_fio(&c__1, itf, (ftnlen)1);
	    do_fio(&c__1, (char *)&frq_1.itxrcp[jj - 1], (ftnlen)sizeof(
		    integer));
	    do_fio(&c__1, (char *)&lpath_1.ltxrgm[jj - 1], (ftnlen)sizeof(
		    integer));
	    e_wsfe();
	    k = frq_1.itxrcp[jj - 1];
	    i__1 = losx_1.iaftxr[k - 1];
	    for (ia = 1; ia <= i__1; ++ia) {
		if (reflx_1.gml[ia + k * 45 - 46] == -999.f && reflx_1.fhp[ia 
			+ k * 45 - 46] == 999.f || losx_1.andvx[ia + k * 45 - 
			46] == 1e3f && losx_1.advx[ia + k * 45 - 46] == 1e3f) 
			{
		    s_copy(outdat, " ", (ftnlen)25, (ftnlen)1);
		} else {
		    s_wsfi(&io___42);
		    do_fio(&c__1, (char *)&reflx_1.gml[ia + k * 45 - 46], (
			    ftnlen)sizeof(real));
		    do_fio(&c__1, (char *)&reflx_1.fhp[ia + k * 45 - 46], (
			    ftnlen)sizeof(real));
		    do_fio(&c__1, (char *)&reflx_1.delfx[ia + k * 45 - 46], (
			    ftnlen)sizeof(real));
		    e_wsfi();
		}
		*(unsigned char *)mr = ' ';
		if (ia == lpath_1.ltxrgm[jj - 1]) {
		    s_wsfi(&io___44);
		    e_wsfi();
		    s_wsfi(&io___45);
		    e_wsfi();
		    *(unsigned char *)mr = '*';
		}
		s_wsfe(&io___46);
		do_fio(&c__1, (char *)&ia, (ftnlen)sizeof(integer));
		do_fio(&c__1, mr, (ftnlen)1);
		do_fio(&c__1, (char *)&losx_1.andvx[ia + k * 45 - 46], (
			ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&losx_1.advx[ia + k * 45 - 46], (ftnlen)
			sizeof(real));
		do_fio(&c__1, (char *)&losx_1.aofx[ia + k * 45 - 46], (ftnlen)
			sizeof(real));
		do_fio(&c__1, (char *)&losx_1.grlosx[ia + k * 45 - 46], (
			ftnlen)sizeof(real));
		do_fio(&c__1, (char *)&losx_1.tgainx[ia + k * 45 - 46], (
			ftnlen)sizeof(real));
		do_fio(&c__1, outdat, (ftnlen)25);
		e_wsfe();
/* L275: */
	    }
/* L280: */
	}
	nhops = allmode_1.hn[0] + .01f;
	s_wsfe(&io___48);
	do_fio(&c__1, (char *)&nhops, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&lpath_1.ltxrgm[0], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&lpath_1.ltxrgm[1], (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&free, (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&allmode_1.prob[0], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&allmode_1.prob[1], (ftnlen)sizeof(real));
	e_wsfe();
    }
/* .....F.DAYS */
    allmode_1.prob[0] = min(allmode_1.prob[0],allmode_1.prob[1]);
    return 0;
} /* lngpat_ */

