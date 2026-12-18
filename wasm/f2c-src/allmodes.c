/* ./voacapw/allmodes.f -- translated by f2c (version 20200916).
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
    real atnu, atny, cc, tm, rcnse, du, dl, sigm, sygu, sygl;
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
    real abps[7], crel[7], eff[7], fldst[7], grlos[7], hn[7], hp[7], prob[7], 
	    rely[7], rgain[7], sigpow[7], sn[7], spro[7], tgain[7], timed[7], 
	    tloss[7], b[7], fslos[7], adv[7], obf[7];
    integer nmode[7];
    real tllow[7], tlhgh[7];
} zon_;

#define zon_1 zon_

struct {
    real zabps[20], zcrel[20], zfldst[20], zhn[20], zhp[20], zprob[20], zrely[
	    20], zrgain[20], zsigpow[20], zsn[20], zspro[20], ztgain[20], 
	    ztimed[20], ztloss[20], zb[20], zfslos[20], zgrlos[20], zadv[20], 
	    zobf[20];
    integer iznmode[20];
    real ztllow[20], ztlhgh[20], zeff[20];
    integer nrel, nmmod;
} allmode_;

#define allmode_1 allmode_

struct {
    char imon[36], itran[20], ircvr[20], lbmap[20], mode[26], moder[26], 
	    itlat[1], itlong[1], irlat[1], irlong[1], irlatu[1], irlongu[1], 
	    nyear[5];
} alpha_;

#define alpha_1 alpha_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

struct {
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    integer ihre, ihro, ihrs, lufp, method, noise, npsl;
} ion_;

#define ion_1 ion_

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
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    integer itrun, itout, jtrun[40], jtout[40];
} metset_;

#define metset_1 metset_

/* ###allmodes.for */
/* Subroutine */ int allmodes_(integer *iflg, real *fval)
{
    /* System generated locals */
    integer i__1;

    /* Local variables */
    static integer i__, ist, lst;

/* -------------------------------- */

/*     THIS ROUTINE outputs THE binary values for the allmodes method */

/* 125PC      COMMON/SPALMOUT/RNZ(11,24,4,2),DUZ(11,24,4,2),DLZ(11,24,4,2), */
/* 125PC     -ZTL(20,11,24,4,2),BBZ(20,11,24,4,2), ZLO(20,11,24,4,2), */
/* 125PC     -ZHG(20,11,24,4,2) */
/* 125PC      COMMON/INDICEZ/ISP,ISZ,IFQN,IUR,NMS(11,24,4,2) */
/* 125PC      COMMON/LPALMOT2/zACAV(24,4,2),zASM(24,4,2),zDSL(24,4,2), */
/* 125PC     +zDSU(24,4,2),zYMUF(4,24,4,2),zYFOT(4,24,4,2),zYHPF(4,24,4,2), */
/* 125PC     +zFVMUF(4,24,4,2),zSIGL(4,24,4,2),zSIGU(4,24,4,2) */
/* 125PC      common/lpalmcmp/imddl(45,2,11,24,4,2),igdfx(45,2,11,24,4,2), */
/* 125PC     +itlos(45,2,11,24,4,2),ihpfx(45,2,11,24,4,2),lNANG(2,11,24,4,2) */
/* 125PC      integer*2 imddl,igdfx,itlos,ihpfx,lNANG */
/* -------------------------------------------------------------- */
/* 125PC   character*13 FILNAM */
/* 125PC   data FILNAM/'xmtrddddd.alm'/ */
/* ------------------------------------------------------------------------ */
/* 125PC      if(iflg.eq.200.AND.MSPEC.GT.120)GO TO 100 */
    if (*iflg == 0) {
	allmode_1.nmmod = 0;
	for (i__ = 1; i__ <= 20; ++i__) {
	    allmode_1.ztloss[i__ - 1] = 99999.f;
	    allmode_1.ztllow[i__ - 1] = 999.f;
	    allmode_1.ztlhgh[i__ - 1] = 999.f;
	    allmode_1.zhp[i__ - 1] = -1.f;
/* 125PC        IF(MSPEC.EQ.125)THEN */
/* 125PC          BBZ(I,IFQN,IUR,ISZ,ISP)=99. */
/* 125PC          ZTL(I,IFQN,IUR,ISZ,ISP)=99999. */
/* 125PC          ZLO(I,IFQN,IUR,ISZ,ISP)=999. */
/* 125PC          ZHG(I,IFQN,IUR,ISZ,ISP)=999. */
/* 125PC        ENDIF */
/* L2: */
	}
	frq_1.freq = *fval;
	return 0;
/* 125PC      else if(iflg.eq.1.AND.MSPEC.NE.125)then */
    } else if (*iflg == 1) {
	ist = 1;
	zon_1.hp[1] = zon_1.hp[0];
	allmode_1.ztloss[1] = 3.2e4f;
	lst = 1;
	allmode_1.iznmode[allmode_1.nmmod + 1] = zon_1.nmode[1];
	allmode_1.zb[allmode_1.nmmod + 1] = zon_1.b[1];
    } else if (*iflg == 2) {
	ist = 4;
	lst = 5;
    } else {
	ist = 1;
	lst = 6;
    }
/* 125PC      IF(NMMOD.EQ.0.AND.MSPEC.EQ.125)THEN */
/* 125PC        RNZ(IFQN,IUR,ISZ,ISP)=RCNSE */
/* 125PC        DUZ(IFQN,IUR,ISZ,ISP)=DU */
/* 125PC        DLZ(IFQN,IUR,ISZ,ISP)=DL */
/* 125PC      ENDIF */
    i__1 = lst;
    for (i__ = ist; i__ <= i__1; ++i__) {
	if (zon_1.hp[i__ - 1] > 0.f) {
	    ++allmode_1.nmmod;
/* 125PC        if(MSPEC.eq.125)then */
/* 125PC          ihn=1000.*hn(i) */
/* 125PC          ilay=100.*nmode(i) */
/* 125PC          BBZ(NMMOD,IFQN,IUR,ISZ,ISP)=b(i)+ihn+ilay */
/* 125PC          ZTL(NMMOD,IFQN,IUR,ISZ,ISP)=TLOSS(i) */
/* 125PC          ZLO(NMMOD,IFQN,IUR,ISZ,ISP)=TLLOW(i) */
/* 125PC          ZHG(NMMOD,IFQN,IUR,ISZ,ISP)=TLHGH(i) */
/* 125PC        else */
	    allmode_1.ztloss[allmode_1.nmmod - 1] = zon_1.tloss[i__ - 1];
	    allmode_1.ztllow[allmode_1.nmmod - 1] = zon_1.tllow[i__ - 1];
	    allmode_1.ztlhgh[allmode_1.nmmod - 1] = zon_1.tlhgh[i__ - 1];
	    allmode_1.zhp[allmode_1.nmmod - 1] = zon_1.hp[i__ - 1];
	    allmode_1.zcrel[allmode_1.nmmod - 1] = zon_1.crel[i__ - 1];
	    allmode_1.zrely[allmode_1.nmmod - 1] = zon_1.rely[i__ - 1];
	    allmode_1.zhn[allmode_1.nmmod - 1] = zon_1.hn[i__ - 1];
	    allmode_1.iznmode[allmode_1.nmmod - 1] = zon_1.nmode[i__ - 1];
	    allmode_1.zsn[allmode_1.nmmod - 1] = zon_1.sn[i__ - 1];
	    allmode_1.zfldst[allmode_1.nmmod - 1] = zon_1.fldst[i__ - 1];
	    allmode_1.zsigpow[allmode_1.nmmod - 1] = zon_1.sigpow[i__ - 1];
	    allmode_1.zb[allmode_1.nmmod - 1] = zon_1.b[i__ - 1];
	    allmode_1.ztimed[allmode_1.nmmod - 1] = zon_1.timed[i__ - 1];
	    allmode_1.zabps[allmode_1.nmmod - 1] = zon_1.abps[i__ - 1];
	    allmode_1.zprob[allmode_1.nmmod - 1] = zon_1.prob[i__ - 1];
	    allmode_1.zrgain[allmode_1.nmmod - 1] = zon_1.rgain[i__ - 1];
	    allmode_1.ztgain[allmode_1.nmmod - 1] = zon_1.tgain[i__ - 1];
	    allmode_1.zfslos[allmode_1.nmmod - 1] = zon_1.fslos[i__ - 1];
	    allmode_1.zspro[allmode_1.nmmod - 1] = zon_1.spro[i__ - 1];
	    allmode_1.zeff[allmode_1.nmmod - 1] = zon_1.eff[i__ - 1];
	    allmode_1.zgrlos[allmode_1.nmmod - 1] = zon_1.grlos[i__ - 1];
	    allmode_1.zadv[allmode_1.nmmod - 1] = zon_1.adv[i__ - 1];
	    allmode_1.zobf[allmode_1.nmmod - 1] = zon_1.obf[i__ - 1];
/* 125PC        ENDIF */
	}
/* L10: */
    }
/* 125PC      IF(MSPEC.EQ.125)THEN */
/* 125PC        NMS(IFQN,IUR,ISZ,ISP)=NMMOD */
/* 125PC        if(NMMOD.eq.0)NMS(IFQN,IUR,ISZ,ISP)=NMMOD+1 */
/* 125PC      ENDIF */
/* 125PC  100 if(fval.EQ.999..AND.MSPEC.EQ.125)then */
/* 125PC        IF(IFQN.EQ.11.AND.IUR.EQ.24.AND.ISZ.EQ.4.AND.ISP.EQ.2)THEN */
/* 125SPLP          IF(GCDKM.GE.7000.)THEN */
/* 125SPLP            NYEAR(1:1)='L' */
/* 125SPLP          ELSE */
/* 125PC            NYEAR(1:1)='A' */
/* 125SPLP          ENDIF */
/* 125PC          FILNAM(1:9)=itran(1)(1:9) */
/* 125PC          open(M100,file=FILNAM,status='new',form='unformatted') */
/* 125PC          WRITE(M100)tlatd,itlat,tLONGd,itLONG,RLATD,IRLAT, */
/* 125PC     +    RLONGD,irLONG,btrd,gcdkm,rsn,lufp,nyear */
/* 125PC          WRITE(M100)(FREL(if),if=1,11) */
/* 125PC          WRITE(M100)((((NMS(if,it,IM,IS),(ztl(ih,if,it,IM,IS), */
/* 125PC     -    BBZ(ih,if,it,IM,IS),zlo(ih,if,it,IM,IS),zhg(ih,if,it,IM,IS), */
/* 125PC     -    ih=1,NMS(if,it,IM,IS)),RNZ(if,it,IM,IS),DUZ(if,it,IM,IS), */
/* 125PC     -    DLZ(if,it,IM,IS),if=1,11),it=1,24),IM=1,4),IS=1,2) */
/* 125SPLP          IF(GCDKM.GE.7000.)THEN */
/* 125SPLP            WRITE(M100)(HI(1,ILY),FI(1,ILY),ILY=1,3),GYZ(3),AMIND, */
/* 125SPLP     +      km,(SIGPAT(icp),EPSPAT(icp),icp=1,km) */
/* 125SPLP            WRITE(m100)(((((LNANG(JJ,IF,IT,IM,IS), */
/* 125SPLP     +      (imddl(ia,JJ,if,it,im,is),igdfx(ia,JJ,if,it,im,is), */
/* 125SPLP     +      itlos(ia,JJ,if,it,im,is),ihpfx(ia,JJ,if,it,im,is), */
/* 125SPLP     +      IA=1,LNANG(JJ,IF,IT,IM,IS)),JJ=1,2),if=1,11),it=1,24), */
/* 125SPLP     +      IM=1,4),IS=1,2) */
/* 125SPLP            WRITE(m100)(((zACAV(it,im,is),zASM(IT,IM,IS), */
/* 125SPLP     +      zDSL(IT,IM,IS),zDSU(IT,IM,IS),(zYMUF(ILY,IT,IM,IS), */
/* 125SPLP     +      zYFOT(ILY,IT,IM,IS),zYHPF(ILY,IT,IM,IS), */
/* 125SPLP     +      zFVMUF(ILY,IT,IM,IS),zSIGL(ILY,IT,IM,IS), */
/* 125SPLP     +      zSIGU(ILY,IT,IM,IS),ILY=1,4),it=1,24),IM=1,4),IS=1,2) */
/* 125SPLP          ENDIF */
/* 125PC          close(M100) */
/* 125PC        ENDIF */
/* 125PC      ENDIF */
    return 0;
} /* allmodes_ */

