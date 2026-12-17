/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040fce0..0x0040fd90 (TU 0, 161 B code / 176 B span).
 * - Semantics: Indexed sub-object dispatch. A zero sentinel word routes to
 *   fn_40d030/fn_40d350; otherwise fn_40d0d0 runs and three-word entries from
 *   g_00a69160 are copied into active children whose flag mask is clear.
 * - Inputs: ecx=self, edx=mode, stack[0]=mask, stack[1]=idx; ret 8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef short i16;

typedef struct SubObj {
    u8 pad0[2];
    u8 field2;
    u8 pad3;
    u8 count;
    u8 pad5[7];
    u16 *words;
} SubObj;

typedef struct Child {
    u8 pad0[0x40];
    u16 w40;
    u16 w42;
    u16 w44;
} Child;

typedef struct This40fce0 {
    u8 pad0[0x24];
    SubObj *subs[1];
    u8 pad28[8];
    Child *children[48];
    i16 flags[48];
} This40fce0;

extern void __fastcall fn_40d0d0(SubObj *sub, int mode);
extern void __fastcall fn_40d030(SubObj *sub, int zero);
extern void __fastcall fn_40d350(This40fce0 *self, int zero, int zero2, int idx);
extern i16 g_00a69160[];

void __fastcall t_40fce0(This40fce0 *self, int mode, int mask, int idx)
{
    SubObj *sub;

    sub = self->subs[idx];
    if (sub->words[sub->field2 - 1] != 0) {
        int i;
        u8 count;

        fn_40d0d0(sub, mode);
        sub = self->subs[idx];
        i = 0;
        count = sub->count;
        if (count > 0) {
            i16 *p;
            i16 *flags;
            Child **children;

            p = &g_00a69160[2];
            flags = &self->flags[0];
            children = &self->children[0];
            do {
                Child *child = *children;
                if (child != 0 && (mask & *flags) == 0) {
                    child->w40 = (u16)p[-2];
                    child->w42 = (u16)p[-1];
                    child->w44 = (u16)p[0];
                }
                i++;
                children++;
                sub = self->subs[idx];
                flags++;
                p += 3;
                count = sub->count;
            } while (i < (int)count);
        }
    } else {
        fn_40d030(sub, 0);
        fn_40d350(self, 0, 0, idx);
    }
}
