/*
 * probes/r_484ff0/cand.c -- Clean C reconstruction of 0x00484ff0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484ff0 (TU 83, 85 B code / 96 B span).
 * - Semantics: Lazily allocates object via fn_493930 if *pSlot is NULL.
 *   Copies a 17-byte header (4 dwords + 1 byte) from hdr into object+0x00,
 *   copies 256 bytes (64 dwords, rep movsd) from data256 into object+0x11,
 *   then clears the dword at object+0x114.
 * - Calling convention: __fastcall; ECX = ctx (unused), EDX = pSlot,
 *   stack: hdr, data256. ret 0x8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memcpy)

extern void *__fastcall fn_493930(void *self);

typedef struct Obj484ff0 {
    int h0;                  /* 0x00 */
    int h1;                  /* 0x04 */
    int h2;                  /* 0x08 */
    int h3;                  /* 0x0C */
    unsigned char h4;        /* 0x10 */
    unsigned char data[256]; /* 0x11 */
    unsigned char pad[3];    /* 0x111 */
    int field_114;           /* 0x114 */
} Obj484ff0;

#pragma pack(1)
typedef struct Hdr17 {
    int d0;
    int d1;
    int d2;
    int d3;
    unsigned char b4;
} Hdr17;
#pragma pack()

void __fastcall t_484ff0(void *ctx, void **pSlot, const Hdr17 *hdr, const void *data256)
{
    Obj484ff0 *obj;
    void **slot;
    const Hdr17 *h;
    const void *src;

    slot = pSlot;
    h = hdr;
    src = data256;
    if (*slot == 0) {
        *slot = fn_493930(ctx);
    }

    obj = (Obj484ff0 *)*slot;
    *(Hdr17 *)obj = *h;

    memcpy(((unsigned char *)*slot) + 0x11, src, 0x100);

    obj = (Obj484ff0 *)*slot;
    obj->field_114 = 0;
}