/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004614a0 (TU 27, 18 B code / 32 B span).
 * - Clears the two-int tail of the supplied block, if non-null.
 * - MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
#include <string.h>

void __fastcall t_4614a0(void *p)
{
    if (p) {
        memset((char *)p + 0x8010, 0, 8);
    }
}
