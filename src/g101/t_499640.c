#include <windows.h>
#include <string.h>
#pragma intrinsic(memcpy)

typedef unsigned char *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;

typedef struct Decompress Decompress;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(Decompress *cinfo, int pool_id, unsigned int sizeofobject);
    void *pad04;
    JSAMPARRAY (__fastcall *alloc_sarray)(Decompress *cinfo, int pool_id, unsigned int samplesperrow, unsigned int numrows);
} MemMgr;

typedef struct CompInfo {
    int pad00[2];
    int h_samp_factor;
    int pad0c[4];
    int width_in_blocks;
    int pad20[13];
} CompInfo;

typedef struct MainCtrl {
    void *start_pass;
    void *process_data;
    JSAMPARRAY buffer[14];
} MainCtrl;

struct Decompress {
    int pad00;              /* 0x000 */
    MemMgr *mem;            /* 0x004 */
    int pad08[11];          /* 0x008..0x033 */
    int num_components;     /* 0x034 */
    int pad38;              /* 0x038 */
    CompInfo *comp_info;    /* 0x03c */
    int pad40[40];          /* 0x040..0x0df */
    int field_e0;           /* 0x0e0 */
    int field_e4;           /* 0x0e4 */
    int padE8[25];          /* 0x0e8..0x14b */
    MainCtrl *main;         /* 0x14c */
};

void __fastcall t_499640(Decompress *cinfo)
{
    int M = cinfo->field_e4;
    MemMgr *mem = cinfo->mem;
    MainCtrl *main = cinfo->main;
    JSAMPARRAY xbuf;
    int ci;
    CompInfo *compptr;

    xbuf = (JSAMPARRAY)(*mem->alloc_small)(cinfo, 1, M * cinfo->num_components * 5 * sizeof(JSAMPROW));
    compptr = cinfo->comp_info;

    for (ci = 0; ci < cinfo->num_components; ci++, compptr++) {
        JSAMPARRAY sbuf;
        int i;

        sbuf = (*cinfo->mem->alloc_sarray)(
            cinfo, 1,
            (compptr->width_in_blocks * cinfo->field_e0 * 8) / compptr->h_samp_factor,
            M * 3);

        memcpy(xbuf + M, sbuf, M * 3 * sizeof(JSAMPROW));

        for (i = 0; i < M; i++) {
            xbuf[i] = sbuf[i + M * 2];
            xbuf[i + M * 4] = sbuf[i];
        }

        main->buffer[ci] = xbuf + M;
        xbuf += M * 5;
    }
}
