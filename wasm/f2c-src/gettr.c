/* ./voacapw/gettr.f -- translated by f2c (version 20200916).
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
    doublereal montha[10], qindexa[10];
    integer method, icoeffs, year, ssna[10], ihr1, ihr2, ihrinc, itimecode, 
	    ipath;
    real gcdkm, gcdnmi, gcdmi, tazr;
    integer freq[11], noise;
    real amind;
    integer xlufp, rsn;
    real pmp, dmpx, fprob[4], rec_bear__, rec_gain__;
    char methodname[50], tlatdeg[10], tlondeg[10], tname[20], rlatdeg[10], 
	    rlondeg[10], rname[20], rec_dir__[8], rec_file__[12];
} fields_;

#define fields_1 fields_

struct {
    integer numants, index_ant__, minfreq[4], maxfreq[4];
    real design_freq__[4], beam_main__[4], txpower[4];
    char xmtr_dir__[32], xmtr_file__[48], xmtr_model__[40];
} fieldsa_;

#define fieldsa_1 fieldsa_

/* Table of constant values */

static integer c__0 = 0;
static integer c__1 = 1;

/* Subroutine */ int gettr_(real *tlat, real *tlon, real *rlat, real *rlon)
{
    /* Builtin functions */
    /* Subroutine */ int s_copy(char *, char *, ftnlen, ftnlen);

    /* Local variables */
    static integer nch;
    static char cdeg[10];
    static integer ierr;
    extern /* Subroutine */ int chardeg_(char *, integer *, real *, integer *,
	     ftnlen), rblankc_(char *, integer *, ftnlen);


/* Header file of ICEPAC.FOR */
/* to declare fields for data entry screens */

    s_copy(cdeg, fields_1.tlatdeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__0, tlat, &ierr, (ftnlen)10);
    s_copy(cdeg, fields_1.tlondeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__1, tlon, &ierr, (ftnlen)10);
    s_copy(cdeg, fields_1.rlatdeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__0, rlat, &ierr, (ftnlen)10);
    s_copy(cdeg, fields_1.rlondeg, (ftnlen)10, (ftnlen)10);
    nch = 10;
    rblankc_(cdeg, &nch, (ftnlen)10);
    chardeg_(cdeg, &c__1, rlon, &ierr, (ftnlen)10);
    return 0;
} /* gettr_ */

