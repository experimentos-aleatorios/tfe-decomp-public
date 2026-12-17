/*
 * probes/r_496b20/READABLE.c -- Clean C reconstruction of 0x00496b20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496b20 (TU 101, GAME), 177 B code / 192 B span.
 * - Semantics: __fastcall (ECX = cinfo, EDX = input_buf, stack: out_row_ctr,
 *   out_rows_avail). IJG libjpeg process_data_simple_main() / sep_upsample()-style
 *   controller loop: while entry->index < self->limit, refills entry->data up to
 *   8 rowgroups via vtbl14c[1], verifies entry->count == 8, and passes data to
 *   vtbl150[1]. On success, clears entry->flag (incrementing *counter if set),
 *   advances entry->index, and resets entry->count = 0; on stall, sets
 *   entry->flag (decrementing *counter if clear) and returns.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct StreamEntry {
    char pad0[8];
    unsigned int index; /* +0x08 */
    unsigned int count; /* +0x0c */
    int flag;           /* +0x10 */
    char pad14[4];
    char data[1];       /* +0x18 */
} StreamEntry;

typedef struct This496b20 {
    char pad0[0xe8];
    unsigned int limit; /* +0xe8 */
    char padEC[0x5c];
    StreamEntry *entry; /* +0x148 */
    void **vtbl14c;     /* +0x14c */
    void **vtbl150;     /* +0x150 */
} This496b20;

typedef void (__fastcall *Fn14C)(This496b20 *self, int arg2, int *counter, void *arg4, void *data, unsigned int *count, unsigned int n);
typedef int (__fastcall *Fn150)(This496b20 *self, void *data);

void __fastcall t_496b20(This496b20 *self, int arg2, int *counter, void *arg4)
{
    StreamEntry *entry = self->entry;

    while (entry->index < self->limit) {
        if (entry->count < 8) {
            ((Fn14C)self->vtbl14c[1])(self, arg2, counter, arg4, entry->data, &entry->count, 8);
        }
        if (entry->count != 8)
            return;

        if (!((Fn150)self->vtbl150[1])(self, entry->data)) {
            if (!entry->flag) {
                (*counter)--;
                entry->flag = 1;
            }
            return;
        }
        if (entry->flag) {
            (*counter)++;
            entry->flag = 0;
        }
        entry->index++;
        entry->count = 0;
    }
}
