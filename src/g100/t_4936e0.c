/*
 * probes/r_4936e0/READABLE.c -- Clean C reconstruction of 0x004936e0 (162 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004936e0..0x00493790 (TU 100, GAME).
 * - Semantics: do_barray_io(cinfo, ptr, writing) from IJG libjpeg jmemmgr.c.
 *   Transfers virtual coefficient block array rows (128 B per JBLOCK) between
 *   memory buffer and backing store in rowsperchunk chunks, clamping to
 *   rows_in_mem, first_undef_row, and rows_in_array.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B (162 B code), 0 differing bytes, 0 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <windows.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef unsigned int JDIMENSION;
typedef short JBLOCK[64];
typedef void (__fastcall *BackingIoFn)(void *cinfo, void *info, void *buf, long file_offset, long byte_count);

typedef struct BackingStore {
    BackingIoFn read_backing_store;   /* +0x00 (struct +0x30) */
    BackingIoFn write_backing_store;  /* +0x04 (struct +0x34) */
} BackingStore;

typedef struct VirtBarray {
    void **mem_buffer;          /* +0x00 */
    JDIMENSION rows_in_array;   /* +0x04 */
    JDIMENSION blocksperrow;    /* +0x08 */
    JDIMENSION maxaccess;       /* +0x0c */
    JDIMENSION rows_in_mem;     /* +0x10 */
    JDIMENSION rowsperchunk;    /* +0x14 */
    JDIMENSION cur_start_row;   /* +0x18 */
    JDIMENSION first_undef_row; /* +0x1c */
    int pre_zero;               /* +0x20 */
    int dirty;                  /* +0x24 */
    int b_s_open;               /* +0x28 */
    void *next;                 /* +0x2c */
    BackingStore b_s_info;      /* +0x30 */
} VirtBarray;

void __fastcall t_4936e0(void *cinfo, VirtBarray *ptr, int writing)
{
    long bytesperrow, file_offset, byte_count, rows, thisrow, i;

    bytesperrow = (long)ptr->blocksperrow * sizeof(JBLOCK);
    file_offset = ptr->cur_start_row * bytesperrow;
    for (i = 0; i < (long)ptr->rows_in_mem; i += ptr->rowsperchunk) {
        rows = MIN((long)ptr->rowsperchunk, (long)ptr->rows_in_mem - i);
        thisrow = (long)ptr->cur_start_row + i;
        rows = MIN(rows, (long)ptr->first_undef_row - thisrow);
        rows = MIN(rows, (long)ptr->rows_in_array - thisrow);
        if (rows <= 0)
            break;
        byte_count = rows * bytesperrow;
        if (writing)
            ptr->b_s_info.write_backing_store(cinfo, &ptr->b_s_info, ptr->mem_buffer[i], file_offset, byte_count);
        else
            ptr->b_s_info.read_backing_store(cinfo, &ptr->b_s_info, ptr->mem_buffer[i], file_offset, byte_count);
        file_offset += byte_count;
    }
}
