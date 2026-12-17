/*
 * probes/r_493000/READABLE.c -- Clean C reconstruction of 0x00493000 (162 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493000..0x004930b0 (TU 100, GAME).
 * - Semantics: alloc_sarray(cinfo, pool_id, samplesperrow, numrows) from IJG libjpeg
 *   jmemmgr.c. Computes rowsperchunk = (MAX_ALLOC_CHUNK - sizeof(large_pool_hdr)) / samplesperrow,
 *   signals JERR_WIDTH_OVERFLOW (0x45) if <= 0, clamps to numrows, records
 *   mem->last_rowsperchunk, allocates the JSAMPROW pointer table via alloc_small
 *   (fn_492e10), and allocates sample row chunks via alloc_large (fn_492f60).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B (162 B code), 0 differing bytes, 2 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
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

JSAMPARRAY __fastcall t_493000(CInfo *cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows)
{
    MemMgr *mem = cinfo->mem;
    JSAMPARRAY result;
    JSAMPROW workspace;
    JDIMENSION rowsperchunk, currow, i;
    long ltemp;

    ltemp = (long)((65536u - 28u) / samplesperrow);
    if (ltemp <= 0) {
        cinfo->err->msg_code = 0x45;
        cinfo->err->error_exit(cinfo);
    }
    if (ltemp < (long)numrows)
        rowsperchunk = (JDIMENSION)ltemp;
    else
        rowsperchunk = numrows;
    mem->last_rowsperchunk = rowsperchunk;

    result = (JSAMPARRAY)fn_492e10(cinfo, pool_id, (size_t)(numrows * sizeof(JSAMPROW)));

    currow = 0;
    while (currow < numrows) {
        rowsperchunk = MIN(rowsperchunk, numrows - currow);
        workspace = (JSAMPROW)fn_492f60(cinfo, pool_id,
            (size_t)(rowsperchunk * samplesperrow * sizeof(JSAMPLE)));
        for (i = rowsperchunk; i > 0; i--) {
            result[currow++] = workspace;
            workspace += samplesperrow;
        }
    }

    return result;
}
