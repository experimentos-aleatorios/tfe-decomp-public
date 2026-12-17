/*
 * probes/r_492ce0/READABLE.c -- Clean C reconstruction of 0x00492ce0 (291 B + 13 B align = 304 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00492ce0..0x00492e03 (TU 100, GAME).
 * - Semantics: jinit_memory_mgr() for the bundled IJG libjpeg. It first clears
 *   cinfo->mem "for safety", queries the platform layer for the default memory
 *   budget (fn_4969a0 -> return value), and allocates the 0x50-byte memory
 *   manager control block via the small-pool allocator (fn_496850).
 *   On allocation failure it follows the libjpeg ERREXIT convention: clear the
 *   error state (fn_458300), set err->msg_code = 53 (JERR_OUT_OF_MEMORY),
 *   clear err->msg_parm.i[0], then dispatch err->error_exit(cinfo) virtually
 *   (which does not return).
 * - Otherwise it installs the eleven public pool method pointers, stores the
 *   default max_memory_to_use, empties the small_chunk / large_chunk free lists
 *   for both pools (max_pools == 2), zeroes total_space_allocated and
 *   peak_memory_used, sets chunk_size = 0x50 (MIN_SLOP), and publishes the
 *   manager on cinfo->mem.
 * - Finally it honours the "JPEGMEM" environment variable: sscanf("%ld%c")
 *   yields a number and an optional unit char; 'm' / 'M' means megabytes
 *   (value * 1000 * 1000), anything else means kilobytes (value * 1000).
 *   max_memory_to_use is overridden only when sscanf matched at least one item.
 * - Inputs: cinfo (ECX, __fastcall); the err pointer at cinfo+0x00 must already
 *   be valid. Outputs: cinfo->mem populated or a fatal error raised.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B span, 0 differing bytes, 18 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct JpegCommon JpegCommon;
typedef struct JpegErrorMgr JpegErrorMgr;
typedef struct JpegMemoryMgr JpegMemoryMgr;

enum { JERR_OUT_OF_MEMORY = 53 };

#define MAX_POOLS 2
#define MEM_MGR_CHUNK_SIZE 0x50

struct JpegErrorMgr {
    void (*error_exit)(JpegCommon *cinfo);                  /* +0x00 */
    void (*emit_message)(JpegCommon *cinfo, int msg_level); /* +0x04 */
    void (*output_message)(JpegCommon *cinfo);              /* +0x08 */
    void (*format_message)(JpegCommon *cinfo, char *buf);   /* +0x0c */
    void (*reset_error_mgr)(JpegCommon *cinfo);             /* +0x10 */
    int msg_code;                                           /* +0x14 */
    union {                                                 /* +0x18 */
        int i[8];
        char s[32];
    } msg_parm;
};

struct JpegMemoryMgr {
    void (*alloc_small)(void);         /* +0x00 */
    void (*alloc_large)(void);         /* +0x04 */
    void (*alloc_sarray)(void);        /* +0x08 */
    void (*alloc_barray)(void);        /* +0x0c */
    void (*request_virt_sarray)(void); /* +0x10 */
    void (*request_virt_barray)(void); /* +0x14 */
    void (*realize_virt_arrays)(void); /* +0x18 */
    void (*access_virt_sarray)(void);  /* +0x1c */
    void (*access_virt_barray)(void);  /* +0x20 */
    void (*free_pool)(void);           /* +0x24 */
    void (*self_destruct)(void);       /* +0x28 */
    long max_memory_to_use;            /* +0x2c */
    void *small_list[MAX_POOLS];       /* +0x30: free list of small chunks */
    void *large_list[MAX_POOLS];       /* +0x38: free list of large chunks */
    int total_space_allocated;         /* +0x40 */
    int peak_memory_used;              /* +0x44 */
    int chunk_size;                    /* +0x48 */
    int space_left;                    /* +0x4c */
};

struct JpegCommon {
    JpegErrorMgr *err;  /* +0x00 */
    JpegMemoryMgr *mem; /* +0x04 */
};

extern int __fastcall fn_4969a0(void);
extern void *__fastcall fn_496850(void *cinfo, int size);
extern void __fastcall fn_458300(void *cinfo);
extern int __cdecl fn_4a0240(const char *str, const char *fmt, ...);
extern char *__cdecl fn_4a0290(const char *name);

extern const char g_004c2aec[]; /* "%ld%c"   */
extern const char g_004c2af4[]; /* "JPEGMEM" */

extern void fn_492e10(void);
extern void fn_492f60(void);
extern void fn_493000(void);
extern void fn_4930b0(void);
extern void fn_493160(void);
extern void fn_4931d0(void);
extern void fn_493240(void);
extern void fn_4933e0(void);
extern void fn_4935b0(void);
extern void fn_493790(void);
extern void fn_493880(void);

void __fastcall t_492ce0(JpegCommon *cinfo)
{
    JpegMemoryMgr *mem;
    long max_to_use;
    char unit;
    char *env;
    int pool;

    cinfo->mem = 0; /* for safety */
    max_to_use = fn_4969a0();
    mem = (JpegMemoryMgr *)fn_496850(cinfo, sizeof(JpegMemoryMgr));
    if (mem == 0) {
        fn_458300(cinfo);
        cinfo->err->msg_code = JERR_OUT_OF_MEMORY;
        cinfo->err->msg_parm.i[0] = 0;
        cinfo->err->error_exit(cinfo);
    }

    mem->alloc_small = fn_492e10;
    mem->alloc_large = fn_492f60;
    mem->alloc_sarray = fn_493000;
    mem->alloc_barray = fn_4930b0;
    mem->request_virt_sarray = fn_493160;
    mem->request_virt_barray = fn_4931d0;
    mem->realize_virt_arrays = fn_493240;
    mem->access_virt_sarray = fn_4933e0;
    mem->access_virt_barray = fn_4935b0;
    mem->free_pool = fn_493790;
    mem->self_destruct = fn_493880;
    mem->max_memory_to_use = max_to_use;

    for (pool = MAX_POOLS - 1; pool >= 0; pool--) {
        mem->small_list[pool] = 0;
        mem->large_list[pool] = 0;
    }
    mem->total_space_allocated = 0;
    mem->peak_memory_used = 0;
    mem->chunk_size = MEM_MGR_CHUNK_SIZE;

    cinfo->mem = mem;

    env = fn_4a0290(g_004c2af4);
    if (env != 0) {
        unit = 'x';
        /* Reuses max_to_use as the sscanf destination slot. */
        if (fn_4a0240(env, g_004c2aec, &max_to_use, &unit) > 0) {
            if (unit == 'm' || unit == 'M')
                max_to_use *= 1000L;
            mem->max_memory_to_use = max_to_use * 1000L;
        }
    }
}
