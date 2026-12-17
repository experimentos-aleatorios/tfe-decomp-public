/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409d60..0x00409dff (155 B code / 160 B span)
 * - __fastcall(ecx=kind, edx=mode), FPO, pushes ebp/esi/edi
 * - Scans g_00a31bd0[0..0xEF] for object with matching kind byte and
 *   mode-specific flag test: mode 0 returns first where !(flags&0x204000),
 *   mode 1 returns first where (flags&0x4000), mode 2 returns first where
 *   (flags&0x200000), else/default returns 0.
 */
typedef struct Obj409d60 {
    unsigned char kind;
    unsigned char pad[7];
    unsigned int flags;
} Obj409d60;

extern Obj409d60 *g_00a31bd0[0xF0];

Obj409d60 * __fastcall t_409d60(int kind, int mode)
{
    int i;
    Obj409d60 **p;
    unsigned int mask;
    int k;

    k = kind;
    p = g_00a31bd0;
    switch (mode) {
    case 0:
        mask = 0x204000;
        for (i = 0; i < 0xF0; i++, p++) {
            Obj409d60 *o = *p;
            if (o != 0) {
                unsigned int ok;
                ok = (unsigned char)o->kind;
                if ((int)ok == k && !(o->flags & mask))
                    return o;
            }
        }
        return 0;
    case 1:
        mask = 0x4000;
        for (i = 0; i < 0xF0; i++, p++) {
            Obj409d60 *o = *p;
            if (o != 0) {
                unsigned int ok;
                ok = (unsigned char)o->kind;
                if ((int)ok == k && (o->flags & mask))
                    return o;
            }
        }
        return 0;
    case 2:
        mask = 0x200000;
        for (i = 0; i < 0xF0; i++, p++) {
            Obj409d60 *o = *p;
            if (o != 0) {
                unsigned int ok;
                ok = (unsigned char)o->kind;
                if ((int)ok == k && (o->flags & mask))
                    return o;
            }
        }
        return 0;
    default:
        return 0;
    }
}