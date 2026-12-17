/*
 * PORT NOTES:
 * - PC.EXE @ 0x00406340 (180 B code / 192 B span, TU 0, __fastcall).
 * - Allocates a 0x18-byte descriptor via fn_408ed0(0x18). If NULL, returns NULL.
 * - Copies input filename `src` into `buf1` (128 B), normalizes via fn_4062b0,
 *   strips the 4-char extension (`buf1[strlen(buf1) - 4] = '\0'`), and formats
 *   `"%s\\VAG\\%s"` with `"G:/MUSIC/5EME/WAV/"` into `buf2` (128 B).
 * - Opens/loads the VAG path via fn_457ae0(buf2), initializes descriptor fields
 *   (+0x08 handle, +0x10 = +0x04, +0x0c = 0x3fff, +0x14 = 0), and returns it.
 * - `buf2` is declared before `buf1` so MSVC 5.0 places `buf1` at `[esp+0]`
 *   and `buf2` at `[esp+0x80]`.
 */

#include <stdio.h>
#include <string.h>

extern void * __fastcall fn_408ed0(int size);
extern void __fastcall fn_4062b0(char *s);
extern int __fastcall fn_457ae0(char *s);

extern const char g_004ae620[];
extern const char g_004ae62c[];

struct S_406340 {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
};

struct S_406340 * __fastcall t_406340(const char *src)
{
    char buf2[128];
    char buf1[128];
    struct S_406340 *p;

    p = (struct S_406340 *)fn_408ed0(0x18);
    if (!p) {
        return NULL;
    }

    strcpy(buf1, src);
    fn_4062b0(buf1);
    buf1[strlen(buf1) - 4] = '\0';
    sprintf(buf2, g_004ae620, g_004ae62c, buf1);

    p->f08 = fn_457ae0(buf2);
    p->f10 = p->f04;
    p->f0c = 0x3fff;
    p->f14 = 0;

    return p;
}
