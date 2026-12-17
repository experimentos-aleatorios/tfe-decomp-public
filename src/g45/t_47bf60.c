/*
 * probes/r_47bf60/READABLE.c -- Clean C reconstruction of 0x0047bf60 (173 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047bf60..0x0047c00d (TU 45, GAME).
 * - Semantics: Allocates and zeroes a 0x4C-byte object, loads data via fn_45b220
 *   using global g_004b6ae0. On success stores the loaded pointer in g_00a7b3d8
 *   and obj+0x28, stores g_004b6ae0 in obj+0x44. Reads a FourCC via fn_47e060;
 *   if 'RIFF' (0x46464952) or 'FFIR' (0x52494646), reads/skips a size field.
 *   Calls fn_47be10 to parse; on parse failure or bad FourCC, frees resources
 *   and returns NULL. On success returns the object.
 * - Globals: g_004b6ae0 (void*), g_00a7b3d8 (unsigned char* cursor).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj47bf60 {
    unsigned char pad0[0x28];
    void *field_28;
    unsigned char pad2c[0x18];
    void *field_44;
    unsigned char pad48[4];
} Obj47bf60;

extern void *g_004b6ae0;
extern unsigned char *g_00a7b3d8;

extern void *__fastcall fn_45ec00(unsigned int size);
extern void *__fastcall fn_45b220(void *arg, void *ctx);
extern unsigned int __fastcall fn_47e060(unsigned char *p);
extern short __fastcall fn_47be10(Obj47bf60 *obj);
extern void __fastcall fn_45ee00(void *p);

void *__fastcall t_47bf60(void *arg)
{
    Obj47bf60 *obj;
    void *p;
    unsigned int tag;
    unsigned char *cur;

    obj = (Obj47bf60 *)fn_45ec00(0x4C);
    {
        unsigned int *dst = (unsigned int *)obj;
        unsigned int i;
        for (i = 0; i < 0x13; i++)
            dst[i] = 0;
    }

    p = fn_45b220(arg, g_004b6ae0);
    if (p == 0)
        return 0;

    g_00a7b3d8 = (unsigned char *)p;
    obj->field_28 = p;
    obj->field_44 = g_004b6ae0;

    tag = fn_47e060(g_00a7b3d8);
    cur = g_00a7b3d8 + 4;
    g_00a7b3d8 = cur;

    if (tag == 0x46464952u || tag == 0x52494646u) {
        unsigned int size;
        size = fn_47e060(g_00a7b3d8);
        cur = g_00a7b3d8 + 4;
        g_00a7b3d8 = cur;
        if ((int)size < 0)
            goto done;
        if (fn_47be10(obj) == 0)
            goto fail;
        goto done;
    }

fail:
    fn_45ee00(obj->field_28);
    fn_45ee00(obj);
    obj = 0;

done:
    return obj;
}
