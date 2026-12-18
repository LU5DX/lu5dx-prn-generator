/* ./voacapw/selmod.f -- translated by f2c (version 20200916).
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
    real frea[13], frel[29], freq;
    integer jmode, itxrcp[2];
} frq_;

#define frq_1 frq_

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

/* ###selmod.for */
/* Subroutine */ int selmod_(void)
{
    static real delfi;

/* -------------------------------- */

/*     THIS ROUTINE SELECTS THE SAMPLE AREA TO BE USED IN RAY PATH */
/*     CALCULATIONS. */

    if (ron_1.kfx == 1) {
/* .......ONLY ONE AVAILABLE */
	frq_1.jmode = 1;
    } else if (ron_1.kfx == 2) {
/* .......ONLY TWO WITH THE SAME F (SET EQUAL IN IONSET) */
/* .......SO CHECK E LAYER */
	if (ron_1.fi[0] > ron_1.fi[3]) {
/* .........RECEIVER END CONTROLS */
	    frq_1.jmode = 2;
	} else {
/* .........TRANSMITTER END CONTROLS */
	    frq_1.jmode = 1;
	}
    } else {
/* .......THREE SAMPLES BUT CHECK ENDS ONLY */
/* .......CHECK  F2 LAYERS */
	delfi = ron_1.fi[2] - ron_1.fi[8];
	if (abs(delfi) < .01f) {
/* .........F2 LAYER IS SAME SO CHECK E LAYER */
	    if (ron_1.fi[0] > ron_1.fi[6]) {
/* ...........RECEIVER END CONTROLS */
		frq_1.jmode = 3;
	    } else {
/* ...........TRANSMITTER END CONTROLS */
		frq_1.jmode = 1;
	    }
	} else {
/* .........F2 LAYER CONTROLS */
	    if (delfi > 0.f) {
/* ...........RECEIVER END CONTROLS */
		frq_1.jmode = 3;
	    } else {
/* ...........TRANSMITTER END CONTROLS */
		frq_1.jmode = 1;
	    }
	}
    }
    return 0;
} /* selmod_ */

