/*
 * probes/r_409d20/READABLE.c
 *
 * MATCHED: 0x00409d20..0x00409d60 (60 B code / 64 B span, TU g00)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 2/2 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: If `this_->ptr` (+0x2c) is non-NULL, looks up `this_->ptr[idx - 1]` via
 *   `fn_409e00`; on nonzero result calls `fn_40ba10` and stores `(unsigned char)idx` into
 *   `this_->flag` (+0x30a), otherwise stores 0xff.
 * - Breakthrough: Removing the local cache of `this_->ptr` and adding standard C89 headers
 *   `<stdio.h>` + `<stdlib.h>` flipped the 1-byte SIB at `+0x13` (`[eax+ebx*1-1]` ->
 *   `[ebx+eax*1-1]`, `d=1 -> 0`) while also restoring the true `unsigned char *ptr` / `int idx`
 *   types.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Obj409d20 {
    unsigned char pad0[0x2c];
    unsigned char *ptr;         /* +0x2c */
    unsigned char pad30[0x2da];
    unsigned char flag;         /* +0x30a */
} Obj409d20;

extern int __fastcall fn_409e00(void *this_, unsigned int ch, int flag);
extern void __fastcall fn_40ba10(void *this_, int val, int flag);

void __fastcall t_409d20(Obj409d20 *this_, int idx)
{
    if (this_->ptr != 0) {
        int res = fn_409e00(this_, this_->ptr[idx - 1], 1);
        if (res != 0) {
            fn_40ba10(this_, res, 1);
            this_->flag = (unsigned char)idx;
        } else {
            this_->flag = 0xff;
        }
    }
}
