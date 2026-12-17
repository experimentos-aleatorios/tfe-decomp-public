/*
 * probes/r_4930b0/READABLE.c -- Clean C reconstruction of 0x004930b0 (174 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004930b0..0x00493160 (TU 100, GAME).
 * - Semantics: alloc_barray(cinfo, pool_id, blocksperrow, numrows) from IJG libjpeg
 *   jmemmgr.c. Exact twin of alloc_sarray (0x00493000) for 128-byte JBLOCK rows:
 *   computes rowsperchunk = (MAX_ALLOC_CHUNK - sizeof(large_pool_hdr)) / (blocksperrow * 128),
 *   signals JERR_WIDTH_OVERFLOW (0x45) if <= 0, clamps to numrows, records
 *   mem->last_rowsperchunk, allocates JBLOCKROW table via alloc_small (fn_492e10),
 *   and allocates block row chunks via alloc_large (fn_492f60).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B (174 B code), 0 differing bytes, 2 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;
typedef unsigned int JDIMENSION;

typedef struct CInfo CInfo;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(CInfo *cinfo);
    unsigned char pad[0x10];
    int msg_code; /* +0x14 */
} ErrMgr;

typedef struct MemMgr {
    unsigned char pad[0x4c];
    JDIMENSION last_rowsperchunk; /* +0x4c */
} MemMgr;

struct CInfo {
    ErrMgr *err; /* +0x00 */
    MemMgr *mem; /* +0x04 */
};

extern void *__fastcall fn_492e10(CInfo *cinfo, int pool_id, size_t sizeofobject);
extern void *__fastcall fn_492f60(CInfo *cinfo, int pool_id, size_t sizeofobject);

JBLOCKARRAY __fastcall t_4930b0(CInfo *cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows)
{
    MemMgr *mem = cinfo->mem;
    JBLOCKARRAY result;
    JBLOCKROW workspace;
    JDIMENSION rowsperchunk, currow, i;
    long ltemp;

    ltemp = (long)((65536u - 28u) / (blocksperrow * sizeof(JBLOCK)));
    if (ltemp <= 0) {
        cinfo->err->msg_code = 0x45;
        cinfo->err->error_exit(cinfo);
    }
    if (ltemp < (long)numrows)
        rowsperchunk = (JDIMENSION)ltemp;
    else
        rowsperchunk = numrows;
    mem->last_rowsperchunk = rowsperchunk;

    result = (JBLOCKARRAY)fn_492e10(cinfo, pool_id, (size_t)(numrows * sizeof(JBLOCKROW)));

    currow = 0;
    while (currow < numrows) {
        rowsperchunk = MIN(rowsperchunk, numrows - currow);
        workspace = (JBLOCKROW)fn_492f60(cinfo, pool_id,
            (size_t)(rowsperchunk * blocksperrow * sizeof(JBLOCK)));
        for (i = rowsperchunk; i > 0; i--) {
            result[currow++] = workspace;
            workspace += blocksperrow;
        }
    }

    return result;
}
