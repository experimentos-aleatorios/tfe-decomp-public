/*
 * probes/r_496a40/READABLE.c -- Clean C reconstruction of 0x00496a40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496a40 (TU 101, GAME).
 * - Semantics: __fastcall (ECX = cinfo, EDX = flag). Allocates 0x40-byte
 *   controller object via cinfo->mem->alloc_small(cinfo, JPOOL_IMAGE, 0x40),
 *   sets start_pass = fn_496ad0. If cinfo->raw_data_out is zero: when flag is
 *   nonzero, signals error code 4 via cinfo->err->error_exit; otherwise
 *   allocates 2D sample buffers via alloc_sarray for each component in
 *   cinfo->comp_info using field_1c * 8 rows by field_0c * 8 cols.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct GameObject GameObject;

typedef void (__fastcall *HostMethod)(GameObject *self);

typedef struct HostObject {
    HostMethod method;
    unsigned char pad0[0x10];
    int mode;
} HostObject; /* sizeof == 0x18 */

typedef void *(__fastcall *AllocMethod)(GameObject *self, int kind, int size);
typedef void *(__fastcall *MakeMethod)(GameObject *self, int kind, int y, int x);

typedef struct FactoryVtbl {
    AllocMethod alloc;
    void *unused;
    MakeMethod make;
} FactoryVtbl;

typedef struct SourceEntry {
    unsigned char pad0[0x0c];
    int x;                  /* +0x0c */
    unsigned char pad10[0x0c];
    int y;                  /* +0x1c */
    unsigned char pad20[0x34];
} SourceEntry; /* sizeof == 0x54 */

typedef struct ResultTable {
    void (*vtable)(void);
    unsigned char pad4[0x14];
    void *items[1];
} ResultTable;

typedef struct GameObject {
    HostObject *host;
    FactoryVtbl *factory;
    unsigned char pad8[0x2c];
    int count;              /* +0x34 */
    unsigned char pad38[4];
    SourceEntry *entries;   /* +0x3c */
    unsigned char pad40[0x68];
    int gate;               /* +0xa8 */
    unsigned char padac[0x9c];
    ResultTable *table;     /* +0x148 */
} GameObject;

extern void fn_496ad0(void);

void __fastcall t_496a40(GameObject *self, int flag)
{
    ResultTable *table;
    SourceEntry *entry;
    int i;

    table = (ResultTable *)self->factory->alloc(self, 1, 0x40);
    self->table = table;
    table->vtable = fn_496ad0;

    if (!self->gate) {
        if (flag) {
            self->host->mode = 4;
            self->host->method(self);
        } else {
            for (i = 0, entry = self->entries; i < self->count; i++, entry++) {
                table->items[i] = self->factory->make(self, 1, entry->y * 8, entry->x * 8);
            }
        }
    }
}
