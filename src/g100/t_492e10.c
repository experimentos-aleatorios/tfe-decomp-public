/*
 * probes/r_492e10/READABLE.c -- Clean C reconstruction of 0x00492e10 (301 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00492e10..0x00492f40 (TU 100, GAME).
 * - Semantics: alloc_small(cinfo, pool_id, sizeofobject) from IJG libjpeg jmemmgr.c.
 *   Enforces MAX_ALLOC_CHUNK (0xfff0) limit, aligns sizeofobject up to 8 bytes,
 *   validates pool_id (0..1, JERR_BAD_POOL_ID=12), searches small_list[pool_id],
 *   allocates a new small pool with halving slop (>= MIN_SLOP=50) via jpeg_get_small
 *   (fn_496850) / out_of_memory (fn_492f40), and carves out the requested slice.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B (301 B code), 0 differing bytes, 6 relocs exact,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct SmallPoolHdr {
    struct SmallPoolHdr *next;
    size_t bytes_used;
    size_t bytes_left;
} SmallPoolHdr;

typedef struct CInfo CInfo;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(CInfo *cinfo);
    unsigned char pad04[0x10];
    int msg_code;        /* +0x14 */
    int msg_parm[8];     /* +0x18 */
} ErrMgr;

typedef struct MemMgr {
    unsigned char pad00[0x30];
    SmallPoolHdr *small_list[2]; /* +0x30 */
    unsigned char pad38[0x10];
    long total_space_allocated;  /* +0x48 */
} MemMgr;

struct CInfo {
    ErrMgr *err; /* +0x00 */
    MemMgr *mem; /* +0x04 */
};

extern const size_t g_004aacf0[2];
extern const size_t g_004aacf8[2];

extern void __fastcall fn_492f40(CInfo *cinfo, int msg_code);
extern void *__fastcall fn_496850(CInfo *cinfo, size_t sizeofobject);

void *__fastcall t_492e10(CInfo *cinfo, int pool_id, size_t sizeofobject)
{
    MemMgr *mem = cinfo->mem;
    SmallPoolHdr *hdr_ptr, *prev_hdr_ptr;
    char *data_ptr;
    size_t odd_bytes, min_request, slop;

    if (sizeofobject > (size_t)(65520u - sizeof(SmallPoolHdr)))
        fn_492f40(cinfo, 1);

    odd_bytes = sizeofobject % sizeof(double);
    if (odd_bytes > 0)
        sizeofobject += sizeof(double) - odd_bytes;

    if (pool_id < 0 || pool_id >= 2) {
        cinfo->err->msg_code = 12;
        cinfo->err->msg_parm[0] = pool_id;
        cinfo->err->error_exit(cinfo);
    }

    prev_hdr_ptr = NULL;
    hdr_ptr = mem->small_list[pool_id];
    while (hdr_ptr != NULL) {
        if (hdr_ptr->bytes_left >= sizeofobject)
            break;
        prev_hdr_ptr = hdr_ptr;
        hdr_ptr = hdr_ptr->next;
    }

    if (hdr_ptr == NULL) {
        min_request = sizeofobject + sizeof(SmallPoolHdr);
        if (prev_hdr_ptr == NULL)
            slop = g_004aacf0[pool_id];
        else
            slop = g_004aacf8[pool_id];
        if (slop > (size_t)(65520u - min_request))
            slop = (size_t)(65520u - min_request);
        for (;;) {
            hdr_ptr = (SmallPoolHdr *)fn_496850(cinfo, min_request + slop);
            if (hdr_ptr != NULL)
                break;
            slop /= 2;
            if (slop < 50)
                fn_492f40(cinfo, 2);
        }
        mem->total_space_allocated += min_request + slop;
        hdr_ptr->next = NULL;
        hdr_ptr->bytes_used = 0;
        hdr_ptr->bytes_left = sizeofobject + slop;
        if (prev_hdr_ptr == NULL)
            mem->small_list[pool_id] = hdr_ptr;
        else
            prev_hdr_ptr->next = hdr_ptr;
    }

    data_ptr = (char *)(hdr_ptr + 1);
    data_ptr += hdr_ptr->bytes_used;
    hdr_ptr->bytes_used += sizeofobject;
    hdr_ptr->bytes_left -= sizeofobject;

    return (void *)data_ptr;
}
