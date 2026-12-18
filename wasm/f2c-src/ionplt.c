/* ./voacapw/ionplt.f -- translated by f2c (version 20200916).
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
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

struct {
    real f2m3[5], hpf2[5], zenang[5], zenmax[5];
    integer iedp;
    real fsecv[3];
} mfac_;

#define mfac_1 mfac_

struct {
    real gyz[5], rat[5], gmdip[5], clck[5], abiy[5], artic[5], sigpat[5], 
	    epspat[5];
} geog_;

#define geog_1 geog_

struct {
    real fs[15]	/* was [3][5] */, hs[5];
} es_;

#define es_1 es_

struct {
    real d2r, dcl, gama, pi, pi2, pio2, r2d, rz, vofl;
} con_;

#define con_1 con_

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

/* Table of constant values */

static integer c__1 = 1;
static integer c__10 = 10;
static integer c__100 = 100;

/* ###ionplt.for */
/* Subroutine */ int ionplt_(integer *k)
{
    /* Initialized data */

    static char ily[3*4] = " E=" "F1=" "F2=" "ES=";
    static char ifone[10*3] = "GONE      " "PARABOLIC " "LINEAR    ";
    static char iminus[1] = "-";
    static char iplus[1] = "+";
    static char iblank[3] = "   ";
    static char idot[3] = ".  ";
    static char ixxx[3] = "X  ";
    static char ibb[3*6] = "600" "500" "400" "300" "200" "100";
    static char is[3*3] = "U  " "M  " "L  ";
    static char intg[10*2] = "GAUSSIAN  " "MODEL SEG ";

    /* Format strings */
    static char fmt_524[] = "(\002 \002,2x,\002GMT = \002,f5.1,3x,\002LMT ="
	    " \002,f5.1,3x,\002LAT = \002,f6.2,\002 N\002,2x,f7.2,\002 W  DIS"
	    "T = \002,2(f5.0,1x),\002 KM\002,2x,a10,\002 HP   F1 IS \002,a10,"
	    "/)";
    static char fmt_522[] = "(\002 \002,20x,\002VIRTUAL HEIGHT - REFLECTION "
	    "HEIGHT VS. SOUNDING\002,\002 FREQUENCY -MHZ-\002)";
    static char fmt_501[] = "(\002 \002,13x,9(i2,8x),i2,6x,\002FVERT\002,2x"
	    ",\002HTRUE\002,2x,\002HPRIM\002)";
    static char fmt_502[] = "(\002 \002,4x,20(\002+----\002))";
    static char fmt_506[] = "(\002 \002,1x,a3,a1,1x,a3,f5.2,2(1x,f5.1),1x,78"
	    "a1,a1,i3,3f7.2)";
    static char fmt_528[] = "(\002 \002,1x,a3,a1,1x,a3,3(f5.2,1x),f5.1,1x,72"
	    "a1,a1,i3,3f7.2)";
    static char fmt_505[] = "(\002 \002,1x,a3,a1,100a1,a1,i3,3f7.2)";
    static char fmt_504[] = "(\002 \002,1x,a3,a1,100a1,a1)";
    static char fmt_500[] = "(\002 \002,13x,10(i2,8x))";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static char ib[3], ic[1];
    static integer ih, ij, jj;
    static char ix[3*100];
    static integer iz;
    static real cla, ckc;
    static integer ibi, idn, ine, icr, isb;
    static char itf[1];
    static integer idx, idy;
    static real rdx, rdy;
    static integer ipx, isx;
    static real zob1, zob2, finc, clon;
    static integer ihls, iprt, jout, index, jfscal[10];
    extern /* Subroutine */ int outtop_(void);

    /* Fortran I/O blocks */
    static cilist io___13 = { 0, 0, 0, "(A1)", 0 };
    static cilist io___26 = { 0, 0, 0, fmt_524, 0 };
    static cilist io___27 = { 0, 0, 0, fmt_522, 0 };
    static cilist io___28 = { 0, 0, 0, fmt_501, 0 };
    static cilist io___29 = { 0, 0, 0, fmt_502, 0 };
    static cilist io___45 = { 0, 0, 0, fmt_506, 0 };
    static cilist io___47 = { 0, 0, 0, fmt_528, 0 };
    static cilist io___48 = { 0, 0, 0, fmt_505, 0 };
    static cilist io___49 = { 0, 0, 0, fmt_504, 0 };
    static cilist io___50 = { 0, 0, 0, fmt_502, 0 };
    static cilist io___51 = { 0, 0, 0, fmt_500, 0 };


/* -------------------------------- */

/*     THIS ROUTINE OUTPUTS IONOGRAMS */

/*     K IS SAMPLE AREA INDEX */

    *(unsigned char *)itf = '\f';
    if (ion_1.method - 2 != 0) {
	goto L100;
    } else {
	goto L105;
    }
L100:
    jout = 61;
    io___13.ciunit = jout;
    s_wsfe(&io___13);
    do_fio(&c__1, itf, (ftnlen)1);
    e_wsfe();
    goto L107;
L105:
    jout = files_1.luo;
/* .....CALL SUBROUTINE OUTTOP TO OUTPUT HEADER LINES */
    outtop_();
L107:
    if (ron_1.fi[*k * 3 - 1] - 10.f <= 0.f) {
	goto L110;
    } else {
	goto L130;
    }
L110:
    finc = .1f;
    for (ij = 1; ij <= 10; ++ij) {
/* L115: */
	jfscal[ij - 1] = ij;
    }
    goto L140;
L130:
    finc = .2f;
    for (ij = 1; ij <= 10; ++ij) {
/* L135: */
	jfscal[ij - 1] = ij + ij;
    }
L140:
    cla = ron_1.clat[*k - 1] * con_1.r2d;
    clon = ron_1.clong[*k - 1] * con_1.r2d;
    idx = (*k << 1) - 1;
    if (ron_1.kfx - 3 >= 0) {
	goto L142;
    } else {
	goto L141;
    }
L141:
    idy = ron_1.kfx;
    goto L143;
L142:
    idy = *k + 1;
L143:
    rdx = ron_1.rd[idx - 1] * con_1.rz;
    rdy = ron_1.rd[idy - 1] * con_1.rz;
    ckc = geog_1.clck[*k - 1];
    index = 1;
    if (ron_1.fi[*k * 3 - 2] <= 0.f) {
	goto L305;
    } else {
	goto L310;
    }
L305:
    ine = 1;
    if (mfac_1.iedp >= 0) {
	goto L306;
    } else {
	goto L325;
    }
L306:
    index = 2;
    goto L325;
L310:
    if (mfac_1.fsecv[*k - 1] <= 0.f) {
	goto L315;
    } else {
	goto L320;
    }
L315:
    ine = 2;
    goto L325;
L320:
    ine = 3;
L325:
    io___26.ciunit = jout;
    s_wsfe(&io___26);
    do_fio(&c__1, (char *)&time_1.gmt, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&ckc, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&cla, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&clon, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rdx, (ftnlen)sizeof(real));
    do_fio(&c__1, (char *)&rdy, (ftnlen)sizeof(real));
    do_fio(&c__1, intg + (index - 1) * 10, (ftnlen)10);
    do_fio(&c__1, ifone + (ine - 1) * 10, (ftnlen)10);
    e_wsfe();
    io___27.ciunit = jout;
    s_wsfe(&io___27);
    e_wsfe();
    io___28.ciunit = jout;
    s_wsfe(&io___28);
    do_fio(&c__10, (char *)&jfscal[0], (ftnlen)sizeof(integer));
    e_wsfe();
    io___29.ciunit = jout;
    s_wsfe(&io___29);
    e_wsfe();
    ibi = 1;
    zob2 = 605.f;
    ihls = (zob2 - es_1.hs[*k - 1]) * .1f + 1.f;
    ipx = 1;
    for (idn = 1; idn <= 51; ++idn) {
	for (icr = 1; icr <= 100; ++icr) {
/* L145: */
	    s_copy(ix + (icr - 1) * 3, iblank, (ftnlen)3, (ftnlen)3);
	}
	zob1 = zob2;
	zob2 = zob1 - 10.f;
	if (idn - ipx >= 0) {
	    goto L155;
	} else {
	    goto L150;
	}
L150:
	*(unsigned char *)ic = *(unsigned char *)&iminus[0];
	s_copy(ib, iblank, (ftnlen)3, (ftnlen)3);
	goto L160;
L155:
	*(unsigned char *)ic = *(unsigned char *)&iplus[0];
	s_copy(ib, ibb + (ibi - 1) * 3, (ftnlen)3, (ftnlen)3);
	++ibi;
	ipx += 10;
L160:

/*     TEST FOR ES LEVEL */

	if (idn - ihls != 0) {
	    goto L180;
	} else {
	    goto L165;
	}
L165:
	isx = 0;
	for (iz = 1; iz <= 3; ++iz) {
	    isb = isx + 1;
	    isx = es_1.fs[iz + *k * 3 - 4] / finc + .5f;
	    isx = min(100,isx);
	    if (isx < isb) {
		goto L265;
	    }
	    i__1 = isx;
	    for (jj = isb; jj <= i__1; ++jj) {
/* L170: */
		s_copy(ix + (jj - 1) * 3, is + (iz - 1) * 3, (ftnlen)3, (
			ftnlen)3);
	    }
L265:
/* L175: */
	    ;
	}
	goto L225;
L180:
	for (ih = 1; ih <= 30; ++ih) {
	    icr = ron_1.fvert[ih + *k * 30 - 31] / finc + 1.f;
	    icr = min(100,icr);
	    icr = max(1,icr);
	    if (ron_1.hprim[ih + *k * 30 - 31] - zob1 <= 0.f) {
		goto L185;
	    } else {
		goto L195;
	    }
L185:
	    if (ron_1.hprim[ih + *k * 30 - 31] - zob2 <= 0.f) {
		goto L195;
	    } else {
		goto L190;
	    }
L190:
	    s_copy(ix + (icr - 1) * 3, ixxx, (ftnlen)3, (ftnlen)3);
L195:
	    if (ron_1.htrue[ih + *k * 30 - 31] - zob1 <= 0.f) {
		goto L200;
	    } else {
		goto L215;
	    }
L200:
	    if (ron_1.htrue[ih + *k * 30 - 31] - zob2 <= 0.f) {
		goto L215;
	    } else {
		goto L205;
	    }
L205:
	    s_copy(ix + (icr - 1) * 3, idot, (ftnlen)3, (ftnlen)3);
L215:
	    ;
	}
L225:
	if (idn - 3 <= 0) {
	    goto L235;
	} else {
	    goto L245;
	}
L235:
	io___45.ciunit = jout;
	s_wsfe(&io___45);
	do_fio(&c__1, ib, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__1, ily + (idn - 1) * 3, (ftnlen)3);
	do_fio(&c__1, (char *)&ron_1.fi[idn + *k * 3 - 4], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&ron_1.yi[idn + *k * 3 - 4], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&ron_1.hi[idn + *k * 3 - 4], (ftnlen)sizeof(
		real));
	for (iprt = 23; iprt <= 100; ++iprt) {
	    do_fio(&c__1, ix + (iprt - 1) * 3, (ftnlen)3);
	}
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__1, (char *)&idn, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ron_1.fvert[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.htrue[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hprim[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	e_wsfe();
	goto L255;
L245:
	if (idn - 4 != 0) {
	    goto L247;
	} else {
	    goto L246;
	}
L246:
	io___47.ciunit = jout;
	s_wsfe(&io___47);
	do_fio(&c__1, ib, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__1, ily + (idn - 1) * 3, (ftnlen)3);
	do_fio(&c__1, (char *)&es_1.fs[*k * 3 - 3], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.fs[*k * 3 - 2], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.fs[*k * 3 - 1], (ftnlen)sizeof(real));
	do_fio(&c__1, (char *)&es_1.hs[*k - 1], (ftnlen)sizeof(real));
	for (iprt = 29; iprt <= 100; ++iprt) {
	    do_fio(&c__1, ix + (iprt - 1) * 3, (ftnlen)3);
	}
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__1, (char *)&idn, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ron_1.fvert[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.htrue[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hprim[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	e_wsfe();
	goto L255;
L247:
	if (idn - 30 <= 0) {
	    goto L250;
	} else {
	    goto L252;
	}
L250:
	io___48.ciunit = jout;
	s_wsfe(&io___48);
	do_fio(&c__1, ib, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__100, ix, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__1, (char *)&idn, (ftnlen)sizeof(integer));
	do_fio(&c__1, (char *)&ron_1.fvert[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.htrue[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	do_fio(&c__1, (char *)&ron_1.hprim[idn + *k * 30 - 31], (ftnlen)
		sizeof(real));
	e_wsfe();
	goto L255;
L252:
	io___49.ciunit = jout;
	s_wsfe(&io___49);
	do_fio(&c__1, ib, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	do_fio(&c__100, ix, (ftnlen)3);
	do_fio(&c__1, ic, (ftnlen)1);
	e_wsfe();
L255:
	;
    }
    io___50.ciunit = jout;
    s_wsfe(&io___50);
    e_wsfe();
    io___51.ciunit = jout;
    s_wsfe(&io___51);
    do_fio(&c__10, (char *)&jfscal[0], (ftnlen)sizeof(integer));
    e_wsfe();
    return 0;
} /* ionplt_ */

