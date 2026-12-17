/*
 * probes/r_44cd50/READABLE.c -- Clean C reconstruction of 0x0044cd50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044cd50..0x0044cdf4 (TU 24, GAME); 164 B code + 12 B align.
 * - Semantics: Scan a 2-entry array of 0x18-byte slot records at 0x00a365a4 for
 *   one whose field_0 is zero.  If found, fill the slot from the context and
 *   object (field_0 = 20, field_4 = ctx pointer, field_8..10 = sign-extended
 *   short fields from ctx+0x310, field_2 = ctx->field_316, and field_14 set to
 *   1 or 0 depending on the object's flag bit 31).  If no slot is free, increment
 *   the word counter at 0x00a365d8 when the object's flag bit 31 is clear, then
 *   call fn_4343f0 with the sign-extended ctx->field_316.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify --plant PLANT OK.
 */

typedef struct Slot44CD50 {
    short field_0;
    short field_2;
    void *field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
} Slot44CD50; /* sizeof == 0x18 */

typedef struct Ctx44CD50 {
    char pad[0x310];
    short field_310;
    short field_312;
    short field_314;
    short field_316;
} Ctx44CD50;

typedef struct Obj44CD50 {
    char pad[0x28];
    unsigned int flags_28;
} Obj44CD50;

extern Slot44CD50 g_00a365a4[2];
extern short g_00a365d8;
extern void __fastcall fn_4343f0(int arg);

void __fastcall t_44cd50(Ctx44CD50 *ctx, Obj44CD50 *obj)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (g_00a365a4[i].field_0 == 0) {
            int off = i * 24;
            char *base = (char *)g_00a365a4;
            *(short *)(base + off) = 20;
            *(void **)(base + off + 4) = ctx;
            *(int *)(base + off + 8) = ctx->field_310;
            *(int *)(base + off + 12) = ctx->field_312;
            *(int *)(base + off + 16) = ctx->field_314;
            *(short *)(base + off + 2) = ctx->field_316;
            if (obj->flags_28 & 0x80000000u) {
                *(int *)(base + off + 20) = 1;
            } else {
                *(int *)(base + off + 20) = 0;
            }
            return;
        }
    }

    if (!(obj->flags_28 & 0x80000000u)) {
        g_00a365d8++;
    }
    fn_4343f0(ctx->field_316);
}
