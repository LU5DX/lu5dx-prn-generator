/* ./voacapw/gphbod.f -- translated by f2c (version 20200916).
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
    real ploti[24], plotj[24], plotk[24], xout[13];
    integer nplots;
} outgh_;

#define outgh_1 outgh_

struct {
    char label[55], laytyp[10], ieast[1], inorth[1], isouth[1], iwest[1], 
	    labli[5], lablj[5], lablk[5];
} outlab_;

#define outlab_1 outlab_

struct {
    integer linbot[26], linbd[14], lintop[15], lintp[14];
    real grptyp;
    integer jout, linbyp, lines, linmax, lintyp, lpages, nline;
} outprt_;

#define outprt_1 outprt_

struct {
    integer it;
    real gmt, utime[24], gmtr, xlmt[24];
    integer itim, jtx;
} time_;

#define time_1 time_

/* Table of constant values */

static integer c__1 = 1;
static integer c__25 = 25;

/* ###gphbod.for */
/* Subroutine */ int gphbod_(void)
{
    /* Initialized data */

    static char ihr[2*40] = "40" "  " "38" "  " "36" "  " "34" "  " "32" 
	    "  " "30" "  " "28" "  " "26" "  " "24" "  " "22" "  " "20" "  " 
	    "18" "  " "16" "  " "14" "  " "12" "  " "10" "  " "08" "  " "06" 
	    "  " "04" "  " "02" "  ";
    static char ndash[1] = "-";
    static char ltime[4] = " GMT";
    static real one = -.99f;
    static integer nhrp1 = 25;
    static char iblank[6] = "      ";
    static char isymbl[6] = ".     ";
    static char jsymbl[6] = "X     ";
    static char ksymbl[6] = "+     ";
    static integer nhr = 24;
    static char ichars[6] = "(....)";
    static char jchars[6] = "(XXXX)";
    static char kchars[6] = "(++++)";

    /* Format strings */
    static char fmt_1500[] = "(\002 \002,//,10x,3(a5,a6,5x)/)";
    static char fmt_1508[] = "(\002 \002,6x,\00200  02  04  06  08  10  12  "
	    "14  16  18  20  22\002,\002  00\002)";
    static char fmt_1510[] = "(\002 \002,4x,\002MHZ+-+-+-+-+-+-+-+-+-+-+-+-+"
	    "-+-+-+-+-+-+-+-+-+-+\002,\002-+-+MHZ\002)";
    static char fmt_1512[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2)";
    static char fmt_1514[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,a4,3(1x,a5))";
    static char fmt_1515[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,3(3x,a1,2x))";
    static char fmt_1516[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,3f6.1)";
    static char fmt_1517[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,3x,a1,2x,2f6.1)";
    static char fmt_1518[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,f6.1,2(3x,a1,2x))";
    static char fmt_1519[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,2(3x,a1,2x),f6.1)";
    static char fmt_1520[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,3x,a1,2x,f6.1,3x,a1)";
    static char fmt_1521[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,3x,a1,2x,2f6.1)";
    static char fmt_1522[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,f6.1,2(3x,a1,2x))";
    static char fmt_1523[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,f6.1,3x,a1,2x,f6.1)";
    static char fmt_1524[] = "(\002 \002,3x,a2,\002-\002,25(1x,a1),1x,\002"
	    "-\002,a2,3x,f4.1,2f6.1,3x,a1)";
    static char fmt_1525[] = "(\002 \002,20x,\002UNIVERSAL TIME\002)";

    /* System generated locals */
    integer i__1;

    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);
    integer s_wsfe(cilist *), do_fio(integer *, char *, ftnlen), e_wsfe(void);

    /* Local variables */
    static integer idn, icr;
    static char lin[6*25];
    static real zob1, zob2;
    static integer icrp1;
    static char ichar[6], jchar[6], kchar[6];

    /* Fortran I/O blocks */
    static cilist io___17 = { 0, 0, 0, fmt_1500, 0 };
    static cilist io___18 = { 0, 0, 0, fmt_1508, 0 };
    static cilist io___19 = { 0, 0, 0, fmt_1510, 0 };
    static cilist io___26 = { 0, 0, 0, fmt_1512, 0 };
    static cilist io___27 = { 0, 0, 0, fmt_1514, 0 };
    static cilist io___28 = { 0, 0, 0, fmt_1515, 0 };
    static cilist io___29 = { 0, 0, 0, fmt_1516, 0 };
    static cilist io___30 = { 0, 0, 0, fmt_1515, 0 };
    static cilist io___31 = { 0, 0, 0, fmt_1517, 0 };
    static cilist io___32 = { 0, 0, 0, fmt_1518, 0 };
    static cilist io___33 = { 0, 0, 0, fmt_1516, 0 };
    static cilist io___34 = { 0, 0, 0, fmt_1515, 0 };
    static cilist io___35 = { 0, 0, 0, fmt_1519, 0 };
    static cilist io___36 = { 0, 0, 0, fmt_1520, 0 };
    static cilist io___37 = { 0, 0, 0, fmt_1521, 0 };
    static cilist io___38 = { 0, 0, 0, fmt_1522, 0 };
    static cilist io___39 = { 0, 0, 0, fmt_1523, 0 };
    static cilist io___40 = { 0, 0, 0, fmt_1524, 0 };
    static cilist io___41 = { 0, 0, 0, fmt_1516, 0 };
    static cilist io___42 = { 0, 0, 0, fmt_1510, 0 };
    static cilist io___43 = { 0, 0, 0, fmt_1508, 0 };
    static cilist io___44 = { 0, 0, 0, fmt_1525, 0 };


/* -------------------------------- */

/*     THIS ROUTINE CREATES LINE PRINTER GRAPHS OF THE VARIABLES SET IN */
/*     SUBROUTINE SETGPH -THE GRAPHS OUTPUT DEPEND ON METHOD BUT THE */
/*     USER MAY SPECIFY ADDITIONAL GRAPHS VIA THE "OUTGRAPH" CONTROL CARD */

    outprt_1.jout = files_1.luo;
    s_copy(ichar, ichars, (ftnlen)6, (ftnlen)6);
    s_copy(jchar, jchars, (ftnlen)6, (ftnlen)6);
    s_copy(kchar, kchars, (ftnlen)6, (ftnlen)6);
/* .....CHECK THE NUMBER OF VARIABLES TO PLOT */
    if (outgh_1.nplots <= 0) {
	goto L110;
    } else {
	goto L120;
    }
L110:
    s_copy(outlab_1.labli, iblank, (ftnlen)5, (ftnlen)6);
    s_copy(outlab_1.lablj, iblank, (ftnlen)5, (ftnlen)6);
    s_copy(outlab_1.lablk, iblank, (ftnlen)5, (ftnlen)6);
    goto L710;
/* .....PRINT TOP SCALES */
L120:
    if ((i__1 = outgh_1.nplots - 2) < 0) {
	goto L122;
    } else if (i__1 == 0) {
	goto L124;
    } else {
	goto L126;
    }
L122:
    s_copy(jchar, iblank, (ftnlen)6, (ftnlen)6);
    s_copy(kchar, iblank, (ftnlen)6, (ftnlen)6);
    goto L126;
L124:
    s_copy(kchar, iblank, (ftnlen)6, (ftnlen)6);
L126:
    io___17.ciunit = outprt_1.jout;
    s_wsfe(&io___17);
    do_fio(&c__1, outlab_1.labli, (ftnlen)5);
    do_fio(&c__1, ichar, (ftnlen)6);
    do_fio(&c__1, outlab_1.lablj, (ftnlen)5);
    do_fio(&c__1, jchar, (ftnlen)6);
    do_fio(&c__1, outlab_1.lablk, (ftnlen)5);
    do_fio(&c__1, kchar, (ftnlen)6);
    e_wsfe();
    io___18.ciunit = outprt_1.jout;
    s_wsfe(&io___18);
    e_wsfe();
    io___19.ciunit = outprt_1.jout;
    s_wsfe(&io___19);
    e_wsfe();
    zob2 = 40.5f;
    time_1.it = 1;
    for (idn = 1; idn <= 40; ++idn) {
/* .....BLANK OUT THE CURRENT LINE */
	i__1 = nhrp1;
	for (icr = 1; icr <= i__1; ++icr) {
/* L130: */
	    s_copy(lin + (icr - 1) * 6, iblank, (ftnlen)6, (ftnlen)6);
	}
	zob1 = zob2;
	zob2 = zob1 - 1.f;
/* .....SET PLOTTING SYMBOL FOR THE FIRST VARIABLE */
	i__1 = nhr;
	for (icr = 1; icr <= i__1; ++icr) {
	    if (outgh_1.ploti[icr - 1] - one <= 0.f) {
		goto L170;
	    } else {
		goto L140;
	    }
L140:
	    if (outgh_1.ploti[icr - 1] - zob1 <= 0.f) {
		goto L150;
	    } else {
		goto L170;
	    }
L150:
	    if (outgh_1.ploti[icr - 1] - zob2 <= 0.f) {
		goto L170;
	    } else {
		goto L160;
	    }
L160:
	    icrp1 = icr + 1;
	    s_copy(lin + (icrp1 - 1) * 6, isymbl, (ftnlen)6, (ftnlen)6);
	    if (icr - nhr != 0) {
		goto L170;
	    } else {
		goto L165;
	    }
L165:
	    s_copy(lin, isymbl, (ftnlen)6, (ftnlen)6);
L170:
	    ;
	}
/* .....SET PLOTTING SYMBOL FOR THE SECOND VARIABLE */
	if (outgh_1.nplots - 2 >= 0) {
	    goto L180;
	} else {
	    goto L280;
	}
L180:
	i__1 = nhr;
	for (icr = 1; icr <= i__1; ++icr) {
	    if (outgh_1.plotj[icr - 1] - one <= 0.f) {
		goto L220;
	    } else {
		goto L190;
	    }
L190:
	    if (outgh_1.plotj[icr - 1] - zob1 <= 0.f) {
		goto L200;
	    } else {
		goto L220;
	    }
L200:
	    if (outgh_1.plotj[icr - 1] - zob2 <= 0.f) {
		goto L220;
	    } else {
		goto L210;
	    }
L210:
	    icrp1 = icr + 1;
	    s_copy(lin + (icrp1 - 1) * 6, jsymbl, (ftnlen)6, (ftnlen)6);
	    if (icr - nhr != 0) {
		goto L220;
	    } else {
		goto L215;
	    }
L215:
	    s_copy(lin, jsymbl, (ftnlen)6, (ftnlen)6);
L220:
	    ;
	}
/* .....SET PLOTTING SYMBOL FOR THE THIRD VARIABLE */
	if (outgh_1.nplots - 3 >= 0) {
	    goto L230;
	} else {
	    goto L280;
	}
L230:
	i__1 = nhr;
	for (icr = 1; icr <= i__1; ++icr) {
	    if (outgh_1.plotk[icr - 1] - one <= 0.f) {
		goto L270;
	    } else {
		goto L240;
	    }
L240:
	    if (outgh_1.plotk[icr - 1] - zob1 <= 0.f) {
		goto L250;
	    } else {
		goto L270;
	    }
L250:
	    if (outgh_1.plotk[icr - 1] - zob2 <= 0.f) {
		goto L270;
	    } else {
		goto L260;
	    }
L260:
	    icrp1 = icr + 1;
	    s_copy(lin + (icrp1 - 1) * 6, ksymbl, (ftnlen)6, (ftnlen)6);
	    if (icr - nhr != 0) {
		goto L270;
	    } else {
		goto L265;
	    }
L265:
	    s_copy(lin, ksymbl, (ftnlen)6, (ftnlen)6);
L270:
	    ;
	}
/* .....CONTROL OUTPUT ACCORDING TO LINE NUMBER */
L280:
	if ((i__1 = idn - 5) < 0) {
	    goto L310;
	} else if (i__1 == 0) {
	    goto L320;
	} else {
	    goto L290;
	}
L290:
	if ((i__1 = idn - 7) < 0) {
	    goto L310;
	} else if (i__1 == 0) {
	    goto L330;
	} else {
	    goto L300;
	}
L300:
	if (idn - 30 <= 0) {
	    goto L330;
	} else {
	    goto L310;
	}
/* .....PRINT GRAPH ONLY */
L310:
	io___26.ciunit = outprt_1.jout;
	s_wsfe(&io___26);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	e_wsfe();
	goto L700;
/* .....PRINT THE GRAPHS AND THE HEADINGS */
L320:
	io___27.ciunit = outprt_1.jout;
	s_wsfe(&io___27);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, ltime, (ftnlen)4);
	do_fio(&c__1, outlab_1.labli, (ftnlen)5);
	do_fio(&c__1, outlab_1.lablj, (ftnlen)5);
	do_fio(&c__1, outlab_1.lablk, (ftnlen)5);
	e_wsfe();
	goto L700;
/* .....PRINT THE GRAPH AND THE VARIABLES */
L330:
	if (nhr - time_1.it >= 0) {
	    goto L332;
	} else {
	    goto L310;
	}
L332:
	if (time_1.utime[time_1.it - 1] >= 0.f) {
	    goto L336;
	} else {
	    goto L334;
	}
L334:
	++time_1.it;
	goto L330;
L336:
	if ((i__1 = outgh_1.nplots - 2) < 0) {
	    goto L340;
	} else if (i__1 == 0) {
	    goto L370;
	} else {
	    goto L440;
	}
/* .....PLOT AND PRINT ONE VARIABLE */
L340:
	if (outgh_1.ploti[time_1.it - 1] - one <= 0.f) {
	    goto L350;
	} else {
	    goto L360;
	}
L350:
	io___28.ciunit = outprt_1.jout;
	s_wsfe(&io___28);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L360:
	io___29.ciunit = outprt_1.jout;
	s_wsfe(&io___29);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
/* .....PLOT AND PRINT TWO VARIABLES */
L370:
	if (outgh_1.ploti[time_1.it - 1] - one <= 0.f) {
	    goto L380;
	} else {
	    goto L410;
	}
L380:
	if (outgh_1.plotj[time_1.it - 1] - one <= 0.f) {
	    goto L390;
	} else {
	    goto L400;
	}
L390:
	io___30.ciunit = outprt_1.jout;
	s_wsfe(&io___30);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L400:
	io___31.ciunit = outprt_1.jout;
	s_wsfe(&io___31);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
L410:
	if (outgh_1.plotj[time_1.it - 1] - one <= 0.f) {
	    goto L420;
	} else {
	    goto L430;
	}
L420:
	io___32.ciunit = outprt_1.jout;
	s_wsfe(&io___32);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L430:
	io___33.ciunit = outprt_1.jout;
	s_wsfe(&io___33);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
/* .....PLOT AND PRINT THREE VARIABLES */
L440:
	if (outgh_1.ploti[time_1.it - 1] - one <= 0.f) {
	    goto L450;
	} else {
	    goto L520;
	}
L450:
	if (outgh_1.plotj[time_1.it - 1] - one <= 0.f) {
	    goto L460;
	} else {
	    goto L490;
	}
L460:
	if (outgh_1.plotk[time_1.it - 1] - one <= 0.f) {
	    goto L470;
	} else {
	    goto L480;
	}
L470:
	io___34.ciunit = outprt_1.jout;
	s_wsfe(&io___34);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L480:
	io___35.ciunit = outprt_1.jout;
	s_wsfe(&io___35);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, (char *)&outgh_1.plotk[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
L490:
	if (outgh_1.plotk[time_1.it - 1] - one <= 0.f) {
	    goto L500;
	} else {
	    goto L510;
	}
L500:
	io___36.ciunit = outprt_1.jout;
	s_wsfe(&io___36);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L510:
	io___37.ciunit = outprt_1.jout;
	s_wsfe(&io___37);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.plotk[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
L520:
	if (outgh_1.plotj[time_1.it - 1] - one <= 0.f) {
	    goto L530;
	} else {
	    goto L560;
	}
L530:
	if (outgh_1.plotk[time_1.it - 1] - one <= 0.f) {
	    goto L540;
	} else {
	    goto L550;
	}
L540:
	io___38.ciunit = outprt_1.jout;
	s_wsfe(&io___38);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L550:
	io___39.ciunit = outprt_1.jout;
	s_wsfe(&io___39);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	do_fio(&c__1, (char *)&outgh_1.plotk[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
	goto L600;
L560:
	if (outgh_1.plotk[time_1.it - 1] - one <= 0.f) {
	    goto L570;
	} else {
	    goto L580;
	}
L570:
	io___40.ciunit = outprt_1.jout;
	s_wsfe(&io___40);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, ndash, (ftnlen)1);
	e_wsfe();
	goto L600;
L580:
	io___41.ciunit = outprt_1.jout;
	s_wsfe(&io___41);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__25, lin, (ftnlen)6);
	do_fio(&c__1, ihr + (idn - 1 << 1), (ftnlen)2);
	do_fio(&c__1, (char *)&time_1.utime[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.ploti[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.plotj[time_1.it - 1], (ftnlen)sizeof(
		real));
	do_fio(&c__1, (char *)&outgh_1.plotk[time_1.it - 1], (ftnlen)sizeof(
		real));
	e_wsfe();
L600:
	++time_1.it;
L700:
	;
    }
    io___42.ciunit = outprt_1.jout;
    s_wsfe(&io___42);
    e_wsfe();
    io___43.ciunit = outprt_1.jout;
    s_wsfe(&io___43);
    e_wsfe();
    io___44.ciunit = outprt_1.jout;
    s_wsfe(&io___44);
    e_wsfe();
L710:
    return 0;
/* .....FORMAT STATEMENTS */
} /* gphbod_ */

