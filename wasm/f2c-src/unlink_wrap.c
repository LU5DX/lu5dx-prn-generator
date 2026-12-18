/* Wrapper for libc unlink(), which VOACAP calls as a Fortran EXTERNAL
 * subroutine but which libf2c does not provide. f2c mangles the Fortran
 * name by appending '_' and passes Fortran character strings as
 * (char* buffer, ftnlen length) — NOT null-terminated — so we copy and
 * null-terminate before calling the libc function.
 *
 * NOTE: do NOT include <stdlib.h> here — f2c.h #defines abs/min/max macros
 * that collide with the standard headers. A fixed buffer is fine because
 * VOACAP filenames are bounded (VOA_PATH_LEN+13 = 141, PROGRAM*300).
 */
#include "f2c.h"
#include <unistd.h>

int unlink_(char *name, integer *status, ftnlen len)
{
    char buf[1024];
    ftnlen i;
    if (len > (ftnlen)(sizeof(buf) - 1))
        len = (ftnlen)(sizeof(buf) - 1);
    for (i = 0; i < len; ++i)
        buf[i] = name[i];
    buf[len] = '\0';
    if (status)
        *status = (integer)unlink(buf);
    else
        (void)unlink(buf);
    return 0;
}
