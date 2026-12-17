/*
 * probes/r_497420/READABLE.c -- Clean C reconstruction of 0x00497420 (283 B code / 288 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497420..0x00497540 (TU 101, GAME).
 * - Semantics: jpeg_make_c_derived_tbl(cinfo, htbl, pdtbl) from IJG libjpeg jchuff.c.
 *   Allocates *pdtbl via cinfo->mem->alloc_small(cinfo, JPOOL_IMAGE=1, sizeof(DerivedTbl))
 *   if NULL; builds huffsize[] (Figure C.1) and huffcode[] (Figure C.2) from htbl->bits[1..16];
 *   zeroes dtbl->ehufsi[] and populates dtbl->ehufco[]/dtbl->ehufsi[] indexed by htbl->huffval[p]
 *   (Figure C.3).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - SIB Note: Including the standard IJG jinclude.h headers (<stddef.h>, <stdlib.h>,
 *   <stdio.h>, <string.h>) populates MSVC 5.0's C2 symbol table as in the original TU,
 *   resolving all 3 SIB base/index diffs ([eax+ebp*1+0x11] and [ebx+esi*1+0x400]).
 * - Verification: 288/288 B (283 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(void *cinfo, int pool_id, size_t size);
} MemMgr;

typedef struct CInfo {
    void *err;
    MemMgr *mem;
} CInfo;

typedef struct HuffTbl {
    unsigned char bits[17];
    unsigned char huffval[256];
} HuffTbl;

typedef struct DerivedTbl {
    unsigned int ehufco[256];
    char ehufsi[256];
} DerivedTbl;

void __fastcall t_497420(CInfo *cinfo, HuffTbl *htbl, DerivedTbl **pdtbl)
{
    DerivedTbl *dtbl;
    int p, i, l, lastp, si;
    char huffsize[257];
    unsigned int huffcode[257];
    unsigned int code;

    if (*pdtbl == NULL) {
        *pdtbl = (DerivedTbl *)cinfo->mem->alloc_small(cinfo, 1, sizeof(DerivedTbl));
    }
    dtbl = *pdtbl;

    p = 0;
    for (l = 1; l <= 16; l++) {
        for (i = 1; i <= (int)htbl->bits[l]; i++) {
            huffsize[p++] = (char)l;
        }
    }
    huffsize[p] = 0;
    lastp = p;

    code = 0;
    si = huffsize[0];
    p = 0;
    while (huffsize[p]) {
        while (((int)huffsize[p]) == si) {
            huffcode[p++] = code;
            code++;
        }
        code <<= 1;
        si++;
    }

    memset(dtbl->ehufsi, 0, sizeof(dtbl->ehufsi));

    for (p = 0; p < lastp; p++) {
        dtbl->ehufco[htbl->huffval[p]] = huffcode[p];
        dtbl->ehufsi[htbl->huffval[p]] = huffsize[p];
    }
}
