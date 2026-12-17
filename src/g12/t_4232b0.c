typedef struct Obj4232b0 {
    short field_00; short pad02; short field_04; short field_06; void *field_08; unsigned char pad0c[4]; void *field_10; unsigned char pad14[0x20]; short field_34; short field_36; short field_38; short field_3a; short field_3c; short field_3e; int field_40; unsigned int field_44;
} Obj4232b0;
typedef struct CtxEntry4232b0 { unsigned char pad00[0x3c]; int field_3c; } CtxEntry4232b0;
typedef struct LinkA4232b0 { unsigned char pad00[4]; struct LinkA4232b0 *field_04; unsigned char pad08[0x30]; void *field_38; } LinkA4232b0;
typedef struct LinkB4232b0 { unsigned char pad00[0x0a]; short field_0a; unsigned char pad0c[0x0c]; void *field_18; } LinkB4232b0;
typedef struct Ctx4232b0 { unsigned char pad00[0x30]; CtxEntry4232b0 *entries[1]; unsigned char pad34[0xbc]; short flags[1]; } Ctx4232b0;
extern void *g_00a319e4;
extern short g_00a31b7c;
extern int __fastcall fn_418dd0(void);
void __fastcall t_4232b0(Ctx4232b0 *ctx, Obj4232b0 *obj, int unused, short idx)
{
    void *g; int i; CtxEntry4232b0 *entry; LinkB4232b0 *r;
    (void)unused; g = g_00a319e4; obj->field_10 = g; g = g_00a319e4; if (g == 0) return;
    { int idx32 = *(int *)&idx; obj->field_08 = ctx; obj->field_06 = (short)idx32; r = (LinkB4232b0 *)((LinkA4232b0 *)obj->field_10)->field_04; r = (LinkB4232b0 *)((LinkA4232b0 *)r)->field_38; r = (LinkB4232b0 *)r->field_18; i = (short)idx32; }
    entry = ctx->entries[i]; if (entry == 0) return; if (entry->field_3c == 0) return;
    if (ctx->flags[i] & 0x8000) return;
    ctx->flags[i] |= (short)0x8000;
    obj->field_40 = 0; obj->field_3c = 0; obj->field_38 = 0; obj->field_3a = 0; obj->field_00 = 0x1f;
    obj->field_44 = (unsigned int)(fn_418dd0() & 0x1f) + 0x40u;
    obj->field_44 |= ((unsigned int)(fn_418dd0() & 0x1f) + 0x40u) << 8;
    obj->field_44 |= ((unsigned int)(fn_418dd0() & 0x1f) + 0x60u) << 16;
    obj->field_04 = (short)(fn_418dd0() & 1);
    obj->field_3e = 6;
    obj->field_36 = g_00a31b7c;
    obj->field_34 = r->field_0a;
}