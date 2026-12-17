/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409ed0..0x0040a280 (937 B code / 944 B span), TU 0.
 * - Calling convention: __fastcall(Entity *s, B409 *b, int slot), ret 0x4.
 * - Switches an entity's active animation/action slot `slot` to `b`, resets
 *   flag masks and timing counters, queries optional key parameters via
 *   fn_409e80, updates initial root displacement and position via
 *   fn_40c380 / fn_40c3f0, and dispatches transition triggers via fn_40d730.
 * - Uses plain local `Vec4I out` + scalar locals (`v10`, `v14`, `v18`) matching
 *   PC.EXE's exact 0x1c stack frame without synthetic wrapper structs.
 */
typedef struct E409 {
    unsigned char f0;
    unsigned char f1;
} E409;

typedef struct Sub04 {
    unsigned char pad40[0x40];
    short field40;
    unsigned char pad42[0x46 - 0x42];
    unsigned char field46;
} Sub04;

typedef struct Sub20 {
    unsigned char pad04[4];
    Sub04 *field04;
    unsigned char pad08[0x44 - 0x08];
    short field44;
} Sub20;

typedef struct Vec3I {
    int x;
    int y;
    int z;
} Vec3I;

typedef struct Vec4I {
    int x;
    int y;
    int z;
    int pad;
} Vec4I;

typedef struct B409 B409;
typedef struct Entity {
    unsigned char  pad00[0x0c];
    int            field0c;
    int            field10;
    unsigned char  pad14[0x20 - 0x14];
    Sub20         *field20;
    B409          *slots[1];              /* +0x24 */
    unsigned char  pad28[0xee - 0x28];
    E409           arr[1];                /* +0xee */
    unsigned char  padf0[0x1e8 - 0xf0];
    int            field1e8;
    unsigned char  pad1ec[0x1f8 - 0x1ec];
    int            field1f8;
    int            field1fc;
    int            field200;
    unsigned char  pad204[4];
    int            field208;
    unsigned char  pad20c[0x220 - 0x20c];
    short          field220;
    unsigned char  pad222[2];
    short          field224;
    unsigned char  pad226[0x236 - 0x226];
    short          field236;
    unsigned char  pad238[0x248 - 0x238];
    unsigned int   flags248;
    unsigned int   flags24c;
    unsigned char  pad250[0x26c - 0x250];
    int            field26c;
    int            f270[1];              /* +0x270 */
    unsigned char  pad274[0x290 - 0x274];
    short          f290[1];              /* +0x290 */
    unsigned char  pad292[2];
    unsigned int   f294[1];              /* +0x294 */
    unsigned char  pad298[4];
    short          field29c;
    short          field29e;
    unsigned char  pad2a0[2];
    short          field2a2;
    short          field2a4;
    unsigned char  pad2a6[0x2d2 - 0x2a6];
    short          field2d2;
    short          field2d4;
    unsigned char  pad2d6[0x2dc - 0x2d6];
    short          field2dc;
    unsigned char  pad2de[0x2f0 - 0x2de];
    unsigned char  field2f0;
    unsigned char  pad2f1[0x305 - 0x2f1];
    unsigned char  field305;
    unsigned char  pad306[3];
    unsigned char  field309;
    unsigned char  pad30a[3];
    unsigned char  field30d;
    unsigned char  pad30e[0x324 - 0x30e];
    int            f324[1];              /* +0x324 */
    unsigned char  pad328[4];
    int            f32c[1];              /* +0x32c */
    unsigned char  pad330[4];
    int            f334[1];              /* +0x334 */
} Entity;

typedef struct B409 {
    unsigned char pad0[2];
    unsigned char field02;
    unsigned char pad3[5];
    int           field08;
    short        *field0c;
    int           field10;
    unsigned char pad14[8];
    int           field1c[1];
} B409;

extern int g_004c6538; /* tick counter */
extern void *g_00a5c7ac;
extern union GFlagWord { int dw; struct { short flags; short pad_02; } w; } g_00a5c7b4;
extern int g_00a5c7b8;
extern unsigned char g_00a366d5;

extern void __fastcall fn_44bde0(void *);
extern void __fastcall fn_410b30(void *);
extern int  __fastcall fn_409e80(void *, int);
extern void __fastcall fn_40d030(void *, int);
extern void __fastcall fn_40d350(void *, int, int, int);
extern void __fastcall fn_40c380(void *, void *, int *);
extern void __fastcall fn_40c3f0(void *, Vec3I *);
extern int  __fastcall fn_40d730(void *, void *, int, int, int);

void __fastcall t_409ed0(Entity *s, B409 *b, int slot)
{
    Vec4I out;
    int v10;
    int v14;
    int v18;
    int bflags;
    int e;

    v10 = 0;
    v14 = 0;
    if (s->field20 == 0)
        return;

    e = s->flags248;
    s->field2d4 = 0;
    e &= 0xfffffcff;
    s->field2d2 = 0;
    s->field0c = 0;
    s->field10 = 0;
    s->flags248 = e;

    {
        int c = ((Sub04 *)s->field20->field04)->field46;
        short *p = (short *)&s->arr[c];
        *p &= 0xfffd;
    }

    e = s->flags248;
    if (e & 1) {
        if (s->field305 != 0x0f) {
            s->flags248 = e & 0xffffff3f;
            s->flags24c &= 0xefffffff;
        }
    }

    v18 = s->f294[0] >> 8;
    v18 &= 1;
    s->field30d = 0;
    s->field2dc = 0;
    fn_44bde0(s);

    {
        int ed = s->flags248;
        int ec = s->flags24c;
        ed &= 0xfffff7ff;
        ec &= 0xfffffff1;
        s->field1f8 = 0;
        s->field1fc = 0;
        s->flags248 = ed;
        s->flags24c = ec;
    }

    if (g_00a5c7b4.w.flags & 0x40) {
        if (g_00a5c7ac == (void *)s) {
            if (g_00a5c7b8 == 2)
                g_00a5c7b4.w.flags = (g_00a5c7b4.w.flags & ~0x40) | 0x100;
            else
                g_00a5c7b8 = 0;
        }
    }

    {
        B409 *cur = s->slots[slot];
        if (cur != 0) {
            v14 = cur->field08;
            if (v14 & 4)
                s->flags24c |= 0x1000;
            else
                s->flags24c &= ~0x1000;
        }
    }

    s->slots[slot] = b;
    s->field26c = g_004c6538;
    s->f324[slot] = g_004c6538;
    s->f32c[slot] = g_004c6538;
    s->f334[slot] = g_004c6538;
    s->f290[slot] = 0;
    bflags = b->field08;
    s->f294[slot] = bflags;
    s->flags248 &= ~0x20u;
    fn_410b30(s);

    s->field2f0 = 8;
    e = fn_409e80(b, 0x23);
    if (e < 0x7fff)
        s->field2f0 = (unsigned char)e;

    s->f270[slot] = 0xc8;
    if (bflags & 0x400) {
        e = fn_409e80(b, 0x38);
        if (e < 0x7fff)
            s->f270[slot] = e;
    }

    if (bflags & 0x2000) {
        s->flags248 |= 0x2000;
        e = fn_409e80(b, 0x39);
        if (e < 0x7fff)
            s->field2a2 = (short)e;
        e = fn_409e80(b, 0x3a);
        if (e < 0x7fff)
            s->field2a4 = (short)e;
    }

    if (b->field02 && b->field1c) {
        int base = b->field10;
        if ((unsigned char)b->field08 & 0x80)
            v10 = ((short *)base)[*(unsigned char *)b->field1c[0] * 3];
        else
            v10 = ((short *)base)[*(short *)b->field1c[0] * 3];
    }

    if (s->field309 != 0x35) {
        if (s->field236 == 2)
            s->field236 = 0;
    }

    if (s->field20 == 0)
        return;

    if (v14 & 2)
        s->field20->field44 += (short)v10;
    s->field20->field04->field40 = (short)v10;

    {
        B409 *cur = s->slots[slot];
        if (cur->field0c[cur->field02 - 1] == 0) {
            s->f294[slot] |= 0x2000000;
            s->f270[slot] = 0;
            fn_40d030(s->slots[slot], 0);
            fn_40d350(s, 0, 0, slot);
        }
    }

    if (!(s->flags248 & 1))
        return;

    {
        int edx = s->field1e8;
        fn_40c380(s, (void *)edx, &out.x);
        fn_40c3f0(s, (Vec3I *)&out);
    }

    s->field220 = (short)out.x;
    s->field224 = (short)out.z;
    if (v18) {
        if (fn_40d730(s, b, 0x72, -1, -1) != 0)
            return;
    }

    if (g_00a366d5 && s->field305 == 1)
        fn_40d730(s, b, 3, 4, 5);
    g_00a366d5 = 0;

    if (s->field305 == 6 || s->field305 == 7) {
        s->field200 = ((short)s->field29c) << 8;
        s->field208 = ((short)s->field29e) << 8;
    }
}
