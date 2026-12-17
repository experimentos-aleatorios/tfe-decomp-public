/* PORT NOTES:
 * Target: PC.EXE VA 0x004720f0..0x00472240 (321 B code / 336 B span, TU 30, GAME).
 * Semantics: __fastcall method on This4720f0* (ECX). If obj->child is null, return.
 * Calls fn_471f80 to get a value (retv). Builds a 256-entry PALETTEENTRY buffer
 * (4 bytes each, 0x400 bytes on stack). First loop copies first 10 and last 10
 * system palette entries from g_00a821c0 (3-byte RGB) into the buffer with shift
 * g_00a86704 and peFlags=5. Second loop fills middle entries [half, top) from the
 * object's embedded palette (self + half*3 + 0xd) with peFlags=1. Then calls
 * child->vtbl->SetEntries (stdcall slot 6) with either full range or centered range
 * depending on field_580. On failure calls fn_45b2b0(8, ": cannot SetEntries").
 */
typedef struct Quad4720f0 { unsigned char a, b, c, d; } Quad4720f0;
typedef struct Vtbl4720f0 {
    void *slots[6];
    int (__stdcall *SetEntries)(void *self, int flags, int start, int count, void *entries);
} Vtbl4720f0;
typedef struct Child4720f0 { Vtbl4720f0 *vtbl; } Child4720f0;
typedef struct Obj4720f0 { int field0; char pad4[12]; Child4720f0 *child; } Obj4720f0;
typedef struct This4720f0 { char pad0[0x578]; Obj4720f0 *obj; int field_57c; int field_580; } This4720f0;

extern int g_00a86704;
extern unsigned char g_00a821c0[];
extern char g_004b99b0[];

int __fastcall fn_471f80(This4720f0 *self);
int __cdecl fn_45b2b0(int a1, char *a2);

void __fastcall t_4720f0(This4720f0 *self)
{
    Obj4720f0 *obj;
    This4720f0 *saved;
    int retv;
    unsigned char buf[0x400];

    obj = self->obj;
    saved = self;
    if (obj->child == 0) {
        return;
    }

    retv = fn_471f80(self);
    {
        int shift;
        unsigned char *dst;
        unsigned char *src;
        unsigned char flag5;
        unsigned char b;

        shift = g_00a86704;
        dst = buf + 1;
        src = g_00a821c0 + 1;
        flag5 = 5;
        do {
            b = src[-1];
            b = (unsigned char)(b << shift);
            ((Quad4720f0 *)(dst - 1))->a = b;
            src += 3;
            dst += 4;
            b = src[-3];
            b = (unsigned char)(b << shift);
            ((Quad4720f0 *)(dst - 5))->b = b;
            b = src[-2];
            b = (unsigned char)(b << shift);
            ((Quad4720f0 *)(dst - 5))->c = b;
            b = src[0x2de];
            b = (unsigned char)(b << shift);
            ((Quad4720f0 *)(dst - 5))->d = flag5;
            dst[0x3d3] = b;
            b = src[0x2df];
            b = (unsigned char)(b << shift);
            dst[0x3d4] = b;
            b = src[0x2e0];
            b = (unsigned char)(b << shift);
            {
                unsigned char *q;
                q = dst + 0x3d5;
                *q++ = b;
                *q = flag5;
            }
        } while ((int)src < (int)(g_00a821c0 + 0x1f));

        {
            int half;
            int top;

            half = retv / 2;
            top = 0x100 - half;
            if (half < top) {
                unsigned char *d2;
                unsigned char *s2;
                int n;

                d2 = buf + 1 + half * 4;
                s2 = (unsigned char *)saved + half * 3 + 0xd;
                n = top - half;
                do {
                    unsigned char bl;
                    bl = s2[-1];
                    bl = (unsigned char)(bl << shift);
                    ((Quad4720f0 *)(d2 - 1))->a = bl;
                    s2 += 3;
                    d2 += 4;
                    bl = s2[-3];
                    bl = (unsigned char)(bl << shift);
                    ((Quad4720f0 *)(d2 - 5))->b = bl;
                    bl = s2[-2];
                    bl = (unsigned char)(bl << shift);
                    ((Quad4720f0 *)(d2 - 5))->c = bl;
                    ((Quad4720f0 *)(d2 - 5))->d = 1;
                    n--;
                } while (n != 0);
            }

            {
                int hr;
                Child4720f0 *ch;

                if (saved->field_580 != 0) {
                    ch = obj->child;
                    hr = ch->vtbl->SetEntries(ch, 0, 0, 0x100, buf);
                } else {
                    ch = obj->child;
                    hr = ch->vtbl->SetEntries(ch, 0, half, 0x100 - retv, buf + half * 4);
                }
                if (hr != 0) {
                    fn_45b2b0(8, g_004b99b0);
                }
            }
        }
    }
}
