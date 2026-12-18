/* ./voacapw/seltxr.f -- translated by f2c (version 20200916).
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
    real alatd, amin, amind, btr, btrd, dlong, dmp, ertr, gcd, gcdkm, pmp, 
	    pwr, tlat, tlatd, tlong, tlongd, rsn, sigtr, rlat, rlatd, rlong, 
	    rlongd, brtd, flux, ulat, ulatd, ulong, ulongd, ssn, d90r, d50r, 
	    d10r, d90s, d50s, d10s;
} don_;

#define don_1 don_

struct {
    real andvx[135]	/* was [45][3] */, advx[135]	/* was [45][3] */, 
	    aofx[135]	/* was [45][3] */, arfx[135]	/* was [45][3] */, 
	    grlosx[135]	/* was [45][3] */, tgainx[135]	/* was [45][3] */, 
	    tlskm[135]	/* was [45][3] */, efflp[45];
    integer iaftxr[3];
} losx_;

#define losx_1 losx_

struct {
    real gcdlng, txrgml[90]	/* was [45][2] */, delopt, gmin, ymin;
    integer ltxrgm[2];
} lpath_;

#define lpath_1 lpath_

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
    integer info, ihshr, ihlng;
} inform_;

#define inform_1 inform_

struct {
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

/* Table of constant values */

static integer c__1 = 1;

/* ###seltxr.for */
/* Subroutine */ int seltxr_(void)
{
    extern /* Subroutine */ int seltxr_alex__(void), seltxr_orig__(void);

/* *********************************************** */
/*          Alex Shovkoplyas made some changes to: */
/*             curmuf */
/*             seltxr */
/*             settxr */
/*             sigdis */
/*          Normally if the version (..\database\version.w32) */
/*             is yy.mmddW then the original version is used. */
/*                yy.mmddA then Alex's version is used. */
/* *********************************************** */
/* ---- converted from module cversn ---- */
/* jw     common /CVERSN/ VERSN */
/* jw     character VERSN*8 */
    if (*(unsigned char *)&cversn_1.versn[7] == 'A' || *(unsigned char *)&
	    cversn_1.versn[7] == 'a') {
	seltxr_alex__();
/*  use Alex's modified version */
    } else {
	seltxr_orig__();
/*  use original version */
    }
    return 0;
} /* seltxr_ */

/* -------------------------------- */
/* Subroutine */ int seltxr_orig__(void)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k, ia, jj, ls, idf, ist;
    static real dend;
    static integer ihop;
    static real gmax;
    static integer lsav;
    static real gnow, xhpm, hopx, yhpm, xhop, yhop;
    static integer idnxs;
    static real delmax, xfract, delnow;

    /* Fortran I/O blocks */
    static cilist io___4 = { 0, 99, 0, "(13h \"SELTXR\" JJ=,I1,27h  CHANGE I"
	    "N MODE INDEX FROM,    9h \"1\" TO \",I2,25H\" USING \"LTXRGM-1\""
	    " VICE 1)", 0 };
    static cilist io___22 = { 0, 99, 0, "(A,I2,A,A,I3,A,I3)", 0 };


/* -------------------------------- */
/* ------------ SUBROUTINES SELRCR AND SELTMT COMBINED  1/10/91 FJR */

/*     THIS SUBROUTINE SELECTS THE OPTIMUM TRANSMISSION ANGLE */
/*     (NOTE THAT THIS IS AT THE TRANSMITTER/RECEIVER ENDS) */

    for (jj = 1; jj <= 2; ++jj) {
	k = frq_1.itxrcp[jj - 1];
	dend = min(don_1.gcdkm,4e3f);
	lpath_1.ltxrgm[jj - 1] = 1;
/* .....ONE MODE GOOD, AS OVER THE MUF FORCED */
	goto L105;
L95:
	--lpath_1.ltxrgm[jj - 1];
	if ((inform_1.info & 8) > 0) {
	    if (lpath_1.ltxrgm[jj - 1] > 1) {
		s_wsfe(&io___4);
		do_fio(&c__1, (char *)&jj, (ftnlen)sizeof(integer));
		do_fio(&c__1, (char *)&lpath_1.ltxrgm[jj - 1], (ftnlen)sizeof(
			integer));
		e_wsfe();
	    }
	}
	goto L1000;
/* .....FIND FIRST GOOD MODE (START) */
L105:
	xhpm = dend / reflx_1.gdflx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46];
	ihop = xhpm;
	if (xhpm - .9f >= 0.f) {
	    goto L115;
	} else {
	    goto L110;
	}
L110:
	++lpath_1.ltxrgm[jj - 1];
	if (reflx_1.hpflx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] <= 70.f) {
	    goto L95;
	}
/* .....CHECK MINIMUM ANGLE */
	if (lpath_1.ltxrgm[jj - 1] - losx_1.iaftxr[k - 1] <= 0) {
	    goto L112;
	} else {
	    goto L95;
	}
L112:
	if (reflx_1.delfx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] - don_1.amind 
		>= 0.f) {
	    goto L115;
	} else {
	    goto L110;
	}
L115:
	hopx = (real) ihop;
	yhpm = xhpm - hopx;
/* ------      IF(YHPM -.05) 120,120,116 */
/* ------      Changed 9/23/91 to reflect proper parTIAL hop.   FJR */
/* ------      IF(YHPM -.5) 120,120,116 */
	ist = 2;
	idnxs = lpath_1.ltxrgm[jj - 1];
	if ((inform_1.info & 4) > 0) {
	    ist = 1;
	}
	for (idf = ist; idf <= 2; ++idf) {
	    if (idf == 2) {
		xfract = .5f;
		lpath_1.ltxrgm[jj - 1] = idnxs;
	    } else {
		xfract = .05f;
	    }
	    if (yhpm - xfract <= 0.f) {
		goto L120;
	    } else {
		goto L116;
	    }
/* .....HOP INCREMENT */
L116:
	    yhpm = 1.f - yhpm;
/* .....GAIN-LOSS */
L120:
	    gmax = losx_1.tgainx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] - xhpm 
		    * (losx_1.andvx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] + 
		    losx_1.advx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46]);
/* .....ANGLE INCREMENT */
	    delmax = (r__1 = reflx_1.delfx[lpath_1.ltxrgm[jj - 1] + k * 45 - 
		    46] - lpath_1.delopt, abs(r__1));
/* .....FIND FIRST GOOD MODE (END) */
	    ls = lpath_1.ltxrgm[jj - 1];
	    i__1 = losx_1.iaftxr[k - 1];
	    for (ia = ls; ia <= i__1; ++ia) {
/* .....DOES THE MODE EXIST (QUESTION MARK) */
		if (reflx_1.hpflx[ia + k * 45 - 46] - 70.f <= 0.f) {
		    goto L165;
		} else {
		    goto L125;
		}
/* .....NUMBER OF HOPS */
L125:
		xhop = dend / reflx_1.gdflx[ia + k * 45 - 46];
		ihop = xhop;
/* .....AT LEAST NEAR 1 */
		if (xhop - .9f >= 0.f) {
		    goto L126;
		} else {
		    goto L165;
		}
L126:
		hopx = (real) ihop;
		yhop = xhop - hopx;
		if (yhop - .5f <= 0.f) {
		    goto L135;
		} else {
		    goto L130;
		}
/* .....HOP INCREMENT */
L130:
		yhop = 1.f - yhop;
/* .....GAIN-LOSS */
L135:
		gnow = losx_1.tgainx[ia + k * 45 - 46] - xhop * (losx_1.andvx[
			ia + k * 45 - 46] + losx_1.advx[ia + k * 45 - 46]);
		reflx_1.gml[ia + k * 45 - 46] = gnow;
		reflx_1.fhp[ia + k * 45 - 46] = yhop;
/* .....ANGLE INCREMENT */
		delnow = (r__1 = reflx_1.delfx[ia + k * 45 - 46] - 
			lpath_1.delopt, abs(r__1));
/*  FIRST CHOICE ON SMALLEST GAIN MINUS LOSS. */
		if ((r__1 = gnow - gmax, abs(r__1)) - lpath_1.gmin <= 0.f) {
		    goto L145;
		} else {
		    goto L140;
		}
L140:
		if (gnow - gmax <= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
/* SECOND CHOICE ON CLOSEST TO SPECULAR REFLECTION (INTEGER NO. OF HOPS). */
L145:
		if ((r__1 = yhop - yhpm, abs(r__1)) - lpath_1.ymin <= 0.f) {
		    goto L155;
		} else {
		    goto L150;
		}
L150:
		if (yhop - yhpm >= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
/* THIRD   CHOICE ON CLOSEST TO APRIORI OPTIMUM TAKEOFF ANGLE. */
L155:
		if (delnow - delmax >= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
L160:
		lpath_1.ltxrgm[jj - 1] = ia;
		xhpm = xhop;
		gmax = gnow;
		delmax = delnow;
		yhpm = yhop;
L165:
		;
	    }
	    if (ist == 1) {
		if (idf == 1) {
		    lsav = lpath_1.ltxrgm[jj - 1];
		} else {
		    if (lpath_1.ltxrgm[jj - 1] != lsav) {
			s_wsfe(&io___22);
			do_fio(&c__1, " \"SELTXR\" JJ= ", (ftnlen)14);
			do_fio(&c__1, (char *)&jj, (ftnlen)sizeof(integer));
			do_fio(&c__1, "  CHANG", (ftnlen)7);
			do_fio(&c__1, "ING FROM 0.05 TO 0.5 CHANGED SELECT M"
				"ODE FROM ", (ftnlen)46);
			do_fio(&c__1, (char *)&lsav, (ftnlen)sizeof(integer));
			do_fio(&c__1, " TO", (ftnlen)3);
			do_fio(&c__1, (char *)&lpath_1.ltxrgm[jj - 1], (
				ftnlen)sizeof(integer));
			e_wsfe();
		    }
		}
	    }
/* L999: */
	}
L1000:
	;
    }
    return 0;
} /* seltxr_orig__ */

/* -------------------------------- */
/* ###seltxr.for */
/* Subroutine */ int seltxr_alex__(void)
{
    /* System generated locals */
    integer i__1;
    real r__1;

    /* Builtin functions */
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer k, ia, jj, ls, idf, ist;
    static real dend;
    static integer ihop;
    static real gmax;
    static integer lsav;
    static real gnow, xhpm, hopx, yhpm, xhop, yhop;
    static integer idnxs;
    static real delmax, xfract, delnow;

    /* Fortran I/O blocks */
    static cilist io___43 = { 0, 99, 0, "(A,I2,A,A,I3,A,I3)", 0 };


/* -------------------------------- */
/* ------------ SUBROUTINES SELRCR AND SELTMT COMBINED  1/10/91 FJR */

/*     THIS SUBROUTINE SELECTS THE OPTIMUM TRANSMISSION ANGLE */
/*     (NOTE THAT THIS IS AT THE TRANSMITTER/RECEIVER ENDS) */

    for (jj = 1; jj <= 2; ++jj) {
	k = frq_1.itxrcp[jj - 1];
	dend = min(don_1.gcdkm,4e3f);
/* >>>>>A.S. */
/*     find the first good mode */
/*     at least one good mode is alvays available */
/*     finding it is easy since all bad modes now have HPFLX = 0 */
/*     and all good modes have HPFLX > 0 */
	for (ia = 1; ia <= 45; ++ia) {
	    if (reflx_1.hpflx[ia + k * 45 - 46] >= 70.f) {
		lpath_1.ltxrgm[jj - 1] = ia;
		goto L320;
/* mode found, exit the loop */
	    }
/* L310: */
	}
L320:
	xhpm = dend / reflx_1.gdflx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46];
	ihop = xhpm;
/* <<<<< */
/* L115: */
	hopx = (real) ihop;
	yhpm = xhpm - hopx;
/* ------      IF(YHPM -.05) 120,120,116 */
/* ------      Changed 9/23/91 to reflect proper parTIAL hop.   FJR */
/* ------      IF(YHPM -.5) 120,120,116 */
	ist = 2;
	idnxs = lpath_1.ltxrgm[jj - 1];
	if ((inform_1.info & 4) > 0) {
	    ist = 1;
	}
	for (idf = ist; idf <= 2; ++idf) {
	    if (idf == 2) {
		xfract = .5f;
		lpath_1.ltxrgm[jj - 1] = idnxs;
	    } else {
		xfract = .05f;
	    }
	    if (yhpm - xfract <= 0.f) {
		goto L120;
	    } else {
		goto L116;
	    }
/* .....HOP INCREMENT */
L116:
	    yhpm = 1.f - yhpm;
/* .....GAIN-LOSS */
L120:
	    gmax = losx_1.tgainx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] - xhpm 
		    * (losx_1.andvx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46] + 
		    losx_1.advx[lpath_1.ltxrgm[jj - 1] + k * 45 - 46]);
/* .....ANGLE INCREMENT */
	    delmax = (r__1 = reflx_1.delfx[lpath_1.ltxrgm[jj - 1] + k * 45 - 
		    46] - lpath_1.delopt, abs(r__1));
/* .....FIND FIRST GOOD MODE (END) */
	    ls = lpath_1.ltxrgm[jj - 1];
	    i__1 = losx_1.iaftxr[k - 1];
	    for (ia = ls; ia <= i__1; ++ia) {
/* .....DOES THE MODE EXIST (QUESTION MARK) */
		if (reflx_1.hpflx[ia + k * 45 - 46] - 70.f <= 0.f) {
		    goto L165;
		} else {
		    goto L125;
		}
/* .....NUMBER OF HOPS */
L125:
		xhop = dend / reflx_1.gdflx[ia + k * 45 - 46];
		ihop = xhop;
/* .....AT LEAST NEAR 1 */
/* >>>>>A.S. */
/*      this line was causing problems and has been removed */
/*      no need to check XHOP */
/*      since all bad modes now have HPFLX = 0 */
/*      IF(XHOP - 0.9) 165, 126, 126 */
/* <<<<< */
/* L126: */
		hopx = (real) ihop;
		yhop = xhop - hopx;
		if (yhop - .5f <= 0.f) {
		    goto L135;
		} else {
		    goto L130;
		}
/* .....HOP INCREMENT */
L130:
		yhop = 1.f - yhop;
/* .....GAIN-LOSS */
L135:
		gnow = losx_1.tgainx[ia + k * 45 - 46] - xhop * (losx_1.andvx[
			ia + k * 45 - 46] + losx_1.advx[ia + k * 45 - 46]);
		reflx_1.gml[ia + k * 45 - 46] = gnow;
		reflx_1.fhp[ia + k * 45 - 46] = yhop;
/* .....ANGLE INCREMENT */
		delnow = (r__1 = reflx_1.delfx[ia + k * 45 - 46] - 
			lpath_1.delopt, abs(r__1));
/*  FIRST CHOICE ON SMALLEST GAIN MINUS LOSS. */
		if ((r__1 = gnow - gmax, abs(r__1)) - lpath_1.gmin <= 0.f) {
		    goto L145;
		} else {
		    goto L140;
		}
L140:
		if (gnow - gmax <= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
/* SECOND CHOICE ON CLOSEST TO SPECULAR REFLECTION (INTEGER NO. OF HOPS). */
L145:
		if ((r__1 = yhop - yhpm, abs(r__1)) - lpath_1.ymin <= 0.f) {
		    goto L155;
		} else {
		    goto L150;
		}
L150:
		if (yhop - yhpm >= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
/* THIRD   CHOICE ON CLOSEST TO APRIORI OPTIMUM TAKEOFF ANGLE. */
L155:
		if (delnow - delmax >= 0.f) {
		    goto L165;
		} else {
		    goto L160;
		}
L160:
		lpath_1.ltxrgm[jj - 1] = ia;
		xhpm = xhop;
		gmax = gnow;
		delmax = delnow;
		yhpm = yhop;
L165:
		;
	    }
	    if (ist == 1) {
		if (idf == 1) {
		    lsav = lpath_1.ltxrgm[jj - 1];
		} else {
		    if (lpath_1.ltxrgm[jj - 1] != lsav) {
			s_wsfe(&io___43);
			do_fio(&c__1, " \"SELTXR\" JJ= ", (ftnlen)14);
			do_fio(&c__1, (char *)&jj, (ftnlen)sizeof(integer));
			do_fio(&c__1, "  CHANG", (ftnlen)7);
			do_fio(&c__1, "ING FROM 0.05 TO 0.5 CHANGED SELECT M"
				"ODE FROM ", (ftnlen)46);
			do_fio(&c__1, (char *)&lsav, (ftnlen)sizeof(integer));
			do_fio(&c__1, " TO", (ftnlen)3);
			do_fio(&c__1, (char *)&lpath_1.ltxrgm[jj - 1], (
				ftnlen)sizeof(integer));
			e_wsfe();
		    }
		}
	    }
/* L999: */
	}
/* L1000: */
    }
    return 0;
} /* seltxr_alex__ */

