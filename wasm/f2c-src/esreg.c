/* ./voacapw/esreg.f -- translated by f2c (version 20200916).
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
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sxgu, sxgl;
    integer kj, jk;
} anois_;

#define anois_1 anois_

struct {
    integer ielect[3], ktout[12], months[12];
    real sunsp[12];
    integer iantou, icard, integ, ired, isout, isproc, issn, itype, jdash, 
	    jfreq, jlong, kcard, krun, mapin, maxnam, monold, morem, mores, 
	    numnam, nuproc, maxmet, mspec, m100;
} contrl_;

#define contrl_1 contrl_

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
    real dsl, asm__, dsu, aglat, dslf, asmf, dsuf, acav, feav, afe, bfe, hnu, 
	    htloss, xnuz, xve;
} sigd_;

#define sigd_1 sigd_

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
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

struct {
    real adj, ads, gnos, got, rel, sl, sls, spr, su, sus, xnoise, znoise;
    integer nf;
} ton_;

#define ton_1 ton_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real ang[40];
    integer ifob[6000]	/* was [40][30][5] */, nang;
} rays_;

#define rays_1 rays_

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
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

/* Table of constant values */

static doublereal c_b38 = 1.98;
static integer c__4 = 4;
static doublereal c_b47 = -.7;
static integer c__1 = 1;
static integer c__2 = 2;
static doublereal c_b54 = .7;

/* ###esreg.for */
/* Subroutine */ int esreg_(void)
{
    /* Initialized data */

    static integer lx[3] = { 1,3,5 };

    /* System generated locals */
    integer i__1;
    real r__1;
    doublereal d__1;

    /* Builtin functions */
    double cos(doublereal), asin(doublereal), sin(doublereal), atan(
	    doublereal), sqrt(doublereal), r_lg10(real *), pow_dd(doublereal *
	    , doublereal *), log(doublereal);

    /* Local variables */
    static integer l;
    static real y, d1, d2, ac, bc, af;
    static integer kf, ih, im, ks, is;
    static real ht, fv, st;
    static integer ig;
    static real yg, hp1, hp2, ht1, ht2, del;
    static integer ims, ime, ins, ihx;
    static real phe, gdr, hop;
    static integer imd;
    static real dth, psi, fvs, esd, ref;
    static integer igx;
    static real xkm, cpr, pfl, psl, phf, gdr1, gdr2, psu, dth2, cdel, geff;
    extern /* Subroutine */ int gain_(integer *, real *, real *, real *, real 
	    *);
    static real tgcd, thet, tanp, sphi, psis, phes, path, xnsq, sinp, secp, 
	    fmhz, pros, xmuf, xlsf, teff, xlsl, obfl, refl, xlsu, obfu, refu, 
	    abpsf;
    static integer ihlow, nhopf, ismod;
    static real ghopf, pathf, cphes, paths, dummy, sphet, cphet, probf;
    extern real pwrdb_(real *);
    static real probs, fvfot, fvhpf, dummy1, dummy2, fsdead, dhopkm;
    extern real prbmuf_(real *, real *, real *, integer *);

/* -------------------------------- */

/*     THIS ROUTINE COMPUTES AN ES - F MODE.  IT IS A COMBINATION OF */
/*     SUBROUTINE REGMOD AND SUBROUTINE ESMOD.  ONE ES HOP IS DONE AND */
/*     THE REMAINDER ARE F HOPS.  THE POINT IS TO ADD NEW RADIATION */
/*     ANGLE POSSIBILITIES. */
/*     YOU CANNOT HAVE REGULAR E - N*F MODE FROM THE SAME IONOSPHERE */
/*     ONE COULD USE THE LOGIC BELOW TO MIX MODES FROM TWO OR MORE */
/*     SAMPLE AREAS */

/* AC(3) IS ABSORPTION LOSS FACTOR, SEE LUFFY. */
/* BC(3) IS DENOMINATOR OF LOSS FACTOR. */

/* PRESET ARRAYS WILL USE SIX ONLY */
    ims = 6;
    ime = 7;
    i__1 = ime;
    for (im = ims; im <= i__1; ++im) {
	zon_1.abps[im - 1] = 1e3f;
	zon_1.crel[im - 1] = 1e3f;
	zon_1.eff[im - 1] = 0.f;
	zon_1.fldst[im - 1] = -1e3f;
	zon_1.grlos[im - 1] = 1e3f;
	zon_1.hn[im - 1] = -1.f;
	zon_1.hp[im - 1] = -1.f;
	zon_1.prob[im - 1] = .001f;
	zon_1.rely[im - 1] = .001f;
	zon_1.rgain[im - 1] = 0.f;
	zon_1.tgain[im - 1] = 0.f;
	zon_1.timed[im - 1] = -1.f;
	zon_1.tloss[im - 1] = 1e3f;
	zon_1.b[im - 1] = -1.f;
	zon_1.fslos[im - 1] = 1e3f;
	zon_1.adv[im - 1] = 1e3f;
	zon_1.obf[im - 1] = 1e3f;
	zon_1.nmode[im - 1] = 5.f;
	zon_1.tllow[im - 1] = 10.f;
	zon_1.tlhgh[im - 1] = 10.f;
	zon_1.sigpow[im - 1] = -1e3f;
	zon_1.sn[im - 1] = -1e3f;
/* L100: */
	zon_1.spro[im - 1] = .001f;
    }

/*  ERRORS IN THE CODE BELOW */

    return 0;

/* --ESREG-------------------------------Nothing DONe here!!! */
/*                                       due to RETURN above */
/* ---------------------------------------------------------- */
/* L95: */
/* DETERMINE EXISTENCE OF ES MODE */
    ks = 1;
    i__1 = ron_1.km;
    for (is = 1; is <= i__1; ++is) {
/* .....SELECT THE SAMPLE AREA */
	if (es_1.fs[ks * 3 - 2] - es_1.fs[is * 3 - 2] >= 0.f) {
	    goto L110;
	} else {
	    goto L105;
	}
L105:
	ks = is;
L110:
	;
    }
    if (es_1.fs[ks * 3 - 2] <= 0.f) {
	goto L113;
    } else {
	goto L104;
    }
L104:
/* .....CUT OFF AT LOW FREQUENCIES. MAPS ARE ES AND E */
    fsdead = (real) rays_1.ifob[(frq_1.jmode * 30 + 3) * 40 - 1240];
    fsdead /= 1e3f;
    fsdead = min(fsdead,3.f);
    ins = -1;
    if (frq_1.freq - fsdead >= 0.f) {
	goto L111;
    } else {
	goto L112;
    }
L111:
    ins = 1;
L112:
    if (ins <= 0) {
	goto L113;
    } else {
	goto L114;
    }
L113:
    return 0;
/* DETERMINE EXISTENCE OF A F MODE */
/* .....KF IS THE SAMPLE AREA */
L114:
    kf = frq_1.jmode;
    if (ron_1.fi[kf * 3 - 2] <= 0.f) {
	goto L125;
    } else {
	goto L115;
    }
L115:
    if (reflx_1.delpen[kf * 3 - 2] - 89.99f >= 0.f) {
	goto L125;
    } else {
	goto L130;
    }
L125:
    if (reflx_1.delpen[kf * 3 - 1] - 89.99f >= 0.f) {
	goto L113;
    } else {
	goto L130;
    }
L130:
/*  CHECK FOR MINIMUM ANGLE */
    ih = 0;
/* .....FIND START OF F MODES */
    for (ihx = 1; ihx <= 45; ++ihx) {
	if (reflx_1.hpflx[ihx + kf * 45 - 46] <= 0.f) {
	    goto L155;
	} else {
	    goto L140;
	}
L140:
	if (reflx_1.delfx[ihx + kf * 45 - 46] - don_1.amind <= 0.f) {
	    goto L155;
	} else {
	    goto L145;
	}
L145:
	if (reflx_1.delfx[ihx + kf * 45 - 46] - reflx_1.delpen[kf * 3 - 3] <= 
		0.f) {
	    goto L155;
	} else {
	    goto L150;
	}
L150:
	ih = ihx - 1;
	goto L160;
L155:
	;
    }
L160:
    if (ih <= 0) {
	goto L113;
    } else {
	goto L165;
    }
L165:
    if (ih - 44 <= 0) {
	goto L170;
    } else {
	goto L113;
    }
/*  MIXED ES-F MODE EXISTS */
L170:
    ihlow = ih;
    reflx_1.dmaxkm[kf - 1] = reflx_1.gdflx[ihlow + kf * 45 - 46];
/* .....FIND THE MAXIMUM DISTANCE */
    for (ih = ihlow; ih <= 45; ++ih) {
	if (reflx_1.hpflx[ih + kf * 45 - 46] <= 0.f) {
	    goto L185;
	} else {
	    goto L175;
	}
L175:
	if (reflx_1.dmaxkm[kf - 1] - reflx_1.gdflx[ih + kf * 45 - 46] >= 0.f) 
		{
	    goto L185;
	} else {
	    goto L180;
	}
L180:
	reflx_1.dmaxkm[kf - 1] = reflx_1.gdflx[ih + kf * 45 - 46];
L185:
	;
    }
/* .....NHOPF IS THE NUMBER OF F HOPS */
    nhopf = don_1.gcdkm / reflx_1.dmaxkm[kf - 1] + 1.f;
    del = reflx_1.delfx[ihlow + kf * 45 - 46] * con_1.d2r;
    phe = con_1.rz * (real)cos(del) / (con_1.rz + es_1.hs[ks - 1]);
    phe = (real)asin(phe);
/* .....FIND THE ES HOP DISTANCE */
    gdr = con_1.rz * 2.f * (con_1.pio2 - del - phe);
    hop = (real) nhopf;
/* .....MAXIMUM DISTANCE TO THIS ANGLE */
    tgcd = (hop - 1.f) * reflx_1.dmaxkm[kf - 1] + gdr;
    if (tgcd - don_1.gcdkm <= 0.f) {
	goto L195;
    } else {
	goto L190;
    }
/* .....REDUCE THE NUMBER OF HOPS */
L190:
    --nhopf;
L195:
    if (nhopf <= 0) {
	goto L600;
    } else {
	goto L196;
    }
L196:
    hop = (real) nhopf;
    imd = 6;
/*  NOW DO MIXED MODE GEOMETRY,(LIKE FDIST) */
/* .....SEE THE COMMENTS IN SUBROUTINE FDIST FOR THIS SEARCH */
    for (ih = ihlow; ih <= 44; ++ih) {
	if (reflx_1.hpflx[ih + 1 + kf * 45 - 46] <= 0.f) {
	    goto L305;
	}
	del = reflx_1.delfx[ih + kf * 45 - 46] * con_1.d2r;
	phe = con_1.rz * (real)cos(del) / (con_1.rz + es_1.hs[ks - 1]);
	phe = (real)asin(phe);
	gdr1 = con_1.rz * 2.f * (con_1.pio2 - del - phe);
	del = reflx_1.delfx[ih + 1 + kf * 45 - 46] * con_1.d2r;
	phe = (real)asin((real)(con_1.rz * (real)cos(del) / (con_1.rz + 
		es_1.hs[ks - 1])));
	gdr2 = con_1.rz * 2.f * (con_1.pio2 - del - phe);
	d1 = hop * reflx_1.gdflx[ih + kf * 45 - 46] + gdr1;
	d2 = hop * reflx_1.gdflx[ih + 1 + kf * 45 - 46] + gdr2;
	if (d1 - d2 <= 0.f) {
	    goto L205;
	} else {
	    goto L215;
	}
L205:
	if ((r__1 = d1 - don_1.gcdkm) < 0.f) {
	    goto L210;
	} else if (r__1 == 0) {
	    goto L225;
	} else {
	    goto L300;
	}
L210:
	if (don_1.gcdkm - d2 >= 0.f) {
	    goto L300;
	} else {
	    goto L230;
	}
L215:
	if ((r__1 = d1 - don_1.gcdkm) < 0.f) {
	    goto L300;
	} else if (r__1 == 0) {
	    goto L225;
	} else {
	    goto L220;
	}
L220:
	if (don_1.gcdkm - d2 <= 0.f) {
	    goto L300;
	} else {
	    goto L230;
	}
L225:
	zon_1.hn[imd - 1] = (real) nhopf;
	gdr = gdr1;
	zon_1.hp[imd - 1] = reflx_1.hpflx[ih + kf * 45 - 46];
	zon_1.b[imd - 1] = reflx_1.delfx[ih + kf * 45 - 46];
	ismod = reflx_1.imode[ih + kf * 45 - 46];
	ht = reflx_1.htflx[ih + kf * 45 - 46];
	af = reflx_1.afflx[ih + kf * 45 - 46];
	fv = reflx_1.fvflx[ih + kf * 45 - 46];
	goto L310;
L230:
	if ((r__1 = d2 - d1, abs(r__1)) - 1.f <= 0.f) {
	    goto L225;
	} else {
	    goto L235;
	}
L235:
	dth2 = d2 - d1;
	gdr = (gdr1 + gdr2) * .5f;
	dhopkm = (don_1.gcdkm - gdr) / hop;
	dth = don_1.gcdkm - d1;
	thet = dhopkm * .5f / con_1.rz;
	hp1 = reflx_1.hpflx[ih + kf * 45 - 46];
	hp2 = reflx_1.hpflx[ih + 1 + kf * 45 - 46];
	ht1 = reflx_1.htflx[ih + kf * 45 - 46];
	ht2 = reflx_1.htflx[ih + 1 + kf * 45 - 46];
	ismod = reflx_1.imode[ih + kf * 45 - 46];
	zon_1.hn[imd - 1] = (real) nhopf;
	zon_1.hp[imd - 1] = hp1 + (hp2 - hp1) * dth / dth2;
	ht = ht1 + (ht2 - ht1) * dth / dth2;
	af = reflx_1.afflx[ih + kf * 45 - 46] + (reflx_1.afflx[ih + 1 + kf * 
		45 - 46] - reflx_1.afflx[ih + kf * 45 - 46]) * dth / dth2;
	st = (real)sin(thet);
	tanp = st / (1.f - (real)cos(thet) + zon_1.hp[imd - 1] / con_1.rz);
	phe = (real)atan(tanp);
	del = con_1.pio2 - phe - thet;
	zon_1.b[imd - 1] = del * con_1.r2d;
	sphi = con_1.rz * (real)cos(del) / (con_1.rz + ht);
	sphi = 1.f - sphi * sphi;
	sphi = max(sphi,1e-6f);
	fv = frq_1.freq * (real)sqrt(sphi);
	goto L310;
L300:
	;
    }
L305:
/* .....END OF FDIST SEARCH */
    goto L600;
L310:
/* FREE SPACE LOSS  AND TIME DELAY */
    cdel = (real)cos(del);
    hop = zon_1.hn[imd - 1];
    ghopf = (don_1.gcdkm - gdr) / (con_1.rz * hop);
    if (ghopf <= 0.f) {
	goto L600;
    }
    psi = ghopf * .5f;
    phe = con_1.pio2 - psi - del;
    pathf = hop * 2.f * (zon_1.hp[imd - 1] + con_1.rz * (1.f - (real)cos(psi))
	    ) / (real)cos(phe);
    psis = gdr * .5f / con_1.rz;
    phes = con_1.pio2 - psis - del;
    cphes = (real)cos(phes);
    paths = (es_1.hs[ks - 1] + con_1.rz * (1.f - (real)cos(psis))) * 2.f / 
	    cphes;
    path = pathf + paths;
    zon_1.timed[imd - 1] = path / con_1.vofl;
    if (path * frq_1.freq <= 0.f) {
	goto L600;
    }
    r__1 = path * frq_1.freq;
    zon_1.fslos[imd - 1] = (real)r_lg10(&r__1) * 20.f + 32.45f;
/*  F  ABSORPTION LOSS */
    xnsq = 10.2f;
    sinp = con_1.rz * cdel / (con_1.rz + 100.f);
    secp = 1.f / (real)sqrt((real)(1.f - sinp * sinp));
    ac = sigd_1.acav * 677.2f;
    l = lx[kf - 1];
    d__1 = (doublereal) (frq_1.freq + geog_1.gyz[l - 1]);
    bc = (real)pow_dd(&d__1, &c_b38);
    abpsf = secp * ac / (bc + xnsq);
    secp = 1.f / (real)sin((real)(del + psi));
    d__1 = (doublereal) (fv + geog_1.gyz[l - 1]);
    zon_1.adv[imd - 1] = secp * af * ((real)pow_dd(&d__1, &c_b38) + xnsq) / (
	    bc + xnsq);
/* ES  ABSORPTION LOSS, MODE DID NOT PASS THROUGH ALL OF E LAYER */
    fvs = frq_1.freq / cphes;
    if (ron_1.fi[kf * 3 - 3] - fvs <= 0.f) {
	goto L320;
    } else {
	goto L315;
    }
L315:
    zon_1.abps[imd - 1] = abpsf;
    goto L325;
L320:
    zon_1.abps[imd - 1] = abpsf + sigd_1.afe + sigd_1.bfe * (real)log((real)(
	    fvs / ron_1.fi[kf * 3 - 3]));
L325:
/*   F MODE OBSCURATION LOSS FROM ES LAYER */
    zon_1.obf[imd - 1] = 0.f;
/* .....NOT SAME SAMPLE AREA AS F SAMPLE */
    if (es_1.fs[kf * 3 - 2] <= 0.f) {
	goto L346;
    } else {
	goto L330;
    }
L330:
    fmhz = max(frq_1.freq,fsdead);
    esd = es_1.fs[kf * 3 - 2] / cphes;
    dummy = mufs_1.ymuf[3];
    pros = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
    pros = min(pros,.9f);
    r__1 = 1.f - pros;
    zon_1.obf[imd - 1] = (real)r_lg10(&r__1) * -10.f;
/* F   OVER-THE-MUF LOSS. */
L346:
    sphet = con_1.rz * cdel / (con_1.rz + ht);
    cphet = 1.f - sphet * sphet;
/* .....MUF FOR F HOP DISTANCE */
    xmuf = mufs_1.fvmuf[ismod - 1] / cphet;
    dummy = mufs_1.ymuf[ismod - 1];
    probf = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
    xlsf = (real)r_lg10(&probf) * -10.f;
/* ES  OVER-THE-MUF LOSS ( OR REFLECTION LOSS ) */
/* .....MUF FOR ES HOP DISTANCE */
    esd = es_1.fs[ks * 3 - 2] / cphes;
    dummy = mufs_1.ymuf[3];
    probf = (real)prbmuf_(&frq_1.freq, &esd, &dummy, &c__4);
    d__1 = (doublereal) probf;
    ref = (real)pow_dd(&d__1, &c_b47) * 8.9136f;
/* ANTENNA GAINS AND GROUND LOSS */
/* 125PC      if(MSPEC.ne.125)then */
    gain_(&c__1, &del, &frq_1.freq, &dummy, &teff);
    zon_1.tgain[imd - 1] = dummy;
    gain_(&c__2, &del, &frq_1.freq, &dummy1, &dummy2);
    zon_1.rgain[imd - 1] = dummy1;
    zon_1.eff[imd - 1] = dummy2;
/* 125PC      else */
/* .......set gains and EFF to 0. dB or unity */
/* 125PC        tgain(imd)=0. */
/* 125PC        rgain(imd)=0. */
/* 125PC        EFF(imd)=0. */
/* 125PC      ENDIF */
    y = 0.f;
    i__1 = ron_1.km;
    for (ig = 1; ig <= i__1; ++ig) {
	igx = -ig;
	gain_(&igx, &del, &frq_1.freq, &yg, &geff);
/* L380: */
	y += yg;
    }
    xkm = (real) ron_1.km;
    zon_1.grlos[imd - 1] = y / xkm;

/*  NOW SUM MEDIAN LOSSES,ETC. */

    zon_1.tloss[imd - 1] = zon_1.fslos[imd - 1] + hop * (abpsf + zon_1.adv[
	    imd - 1] + zon_1.grlos[imd - 1] + xlsf) + zon_1.obf[imd - 1] + 
	    zon_1.abps[imd - 1] - zon_1.rgain[imd - 1] - zon_1.tgain[imd - 1] 
	    + ref;
    zon_1.fldst[imd - 1] = (real)pwrdb_(&frq_1.freq) + 107.2f + (real)r_lg10(&
	    frq_1.freq) * 20.f - zon_1.tloss[imd - 1] - zon_1.rgain[imd - 1];
    zon_1.sigpow[imd - 1] = (real)pwrdb_(&frq_1.freq) - zon_1.tloss[imd - 1];
/* ------------    CHANGED 9/24/91  (LONG PATH RCVR EFF CORRECTION)  FJR */
/* ------------      SN(IMD)     = SIGPOW(IMD) - RCNSE */
    zon_1.sn[imd - 1] = zon_1.sigpow[imd - 1] - anois_1.rcnse - zon_1.eff[imd 
	    - 1];
    zon_1.nmode[imd - 1] = ismod;
/* PROB. FREQ.  LT  F2 MUF  *** AND ***  ES MUF */
    dummy = mufs_1.ymuf[ismod - 1];
    probf = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &ismod);
    dummy = mufs_1.ymuf[3];
    probs = (real)prbmuf_(&frq_1.freq, &dummy, &dummy, &c__4);
/* .....F. DAYS */
    zon_1.prob[imd - 1] = probf * probs;
    if (zon_1.prob[imd - 1] < .003f) {
/* cc         xfac=alog10(prob(imd)) */
/* cc         if(xfac.gt.-2.5) xfac=-2.5 */
/* cc         if(xfac.lt.-4.) xfac=-4. */
/* cc         ghlos=(xfac+2.5)*20. */
/* cc         tloss(imd)=tloss(imd)-ghlos */
/* cc         fldst(imd)=fldst(imd)+ghlos */
/* cc         sigpow(imd)=sigpow(imd)+ghlos */
/* cc         sn(imd)=sn(imd)+ghlos */
    }
/*  LOWER DECILE  SIGNAL LEVEL ADJUSTMENT */
    cpr = mufs_1.fvmuf[ismod - 1] / mufs_1.ymuf[ismod - 1];
    fvfot = mufs_1.yfot[ismod - 1] * cpr;
    xmuf = fvfot * cphet;
    dummy = mufs_1.yfot[ismod - 1];
    pfl = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
    xlsl = (real)r_lg10(&pfl) * -10.f / cphet;
    esd = es_1.fs[kf * 3 - 1] / cphes;
    dummy = mufs_1.yhpf[3];
    pros = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
    pros = min(pros,.9f);
    r__1 = 1.f - pros;
    obfl = (real)r_lg10(&r__1) * -10.f;
    esd = es_1.fs[ks * 3 - 3] / cphes;
    dummy = mufs_1.yfot[3];
    psl = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
    d__1 = (doublereal) psl;
    refl = (real)pow_dd(&d__1, &c_b54) * 8.9136f;
    zon_1.tllow[imd - 1] = sigd_1.dsl + (refl - ref) + (obfl - zon_1.obf[imd 
	    - 1]) + hop * (xlsl - xlsf);
/* UPPER DECILE  SIGNAL LEVEL ADJUSTMENT */
    fvhpf = mufs_1.yhpf[ismod - 1] / cpr;
    xmuf = fvhpf * cphet;
    dummy = mufs_1.yhpf[ismod - 1];
    phf = (real)prbmuf_(&frq_1.freq, &xmuf, &dummy, &ismod);
    xlsu = (real)r_lg10(&phf) * -10.f / cphet;
    esd = ron_1.fi[kf * 3 - 3] / cphes;
    dummy = mufs_1.yfot[3];
    psu = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
    psu = min(psu,.9f);
    r__1 = 1.f - psu;
    obfu = (real)r_lg10(&r__1) * -10.f;
    esd = es_1.fs[ks * 3 - 1] / cphes;
    dummy = mufs_1.yhpf[3];
    psu = (real)prbmuf_(&fmhz, &esd, &dummy, &c__4);
    d__1 = (doublereal) psu;
    refu = (real)pow_dd(&d__1, &c_b47) * 8.9136f;
    zon_1.tlhgh[imd - 1] = sigd_1.dsu + (ref - refu) + (zon_1.obf[imd - 1] - 
	    obfu) + hop * (xlsf - xlsu);
    zon_1.tlhgh[imd - 1] = (r__1 = zon_1.tlhgh[imd - 1], abs(r__1));
/*  BUT NO MORE THAN MAX IN TABLES */
/* Computing MIN */
    r__1 = zon_1.tllow[imd - 1];
    zon_1.tllow[imd - 1] = min(r__1,25.f);
/* Computing MIN */
    r__1 = zon_1.tlhgh[imd - 1];
    zon_1.tlhgh[imd - 1] = min(r__1,25.f);
L600:
    return 0;
} /* esreg_ */

