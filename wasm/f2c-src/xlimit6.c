/* ./voacapw/xlimit6.f -- translated by f2c (version 20200916).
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

real xlimit6_(real *x, integer *i__)
{
    /* Initialized data */

    static real xmin[4] = { -999.9f,-99.99f,-9.999f,-.9999f };
    static real xmax[4] = { 9999.9f,999.99f,99.999f,9.9999f };

    /* System generated locals */
    real ret_val;

/*          make sure x will print in the F6.i format */
    ret_val = *x;
    if (*x < xmin[*i__ - 1]) {
	ret_val = xmin[*i__ - 1];
    }
    if (*x > xmax[*i__ - 1]) {
	ret_val = xmax[*i__ - 1];
    }
    return ret_val;
} /* xlimit6_ */

