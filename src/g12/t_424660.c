/*
 * probes/r_424660/cand.c -- Candidate for PC.EXE 0x00424660 (276 B)
 *
 * PORT NOTES:
 * - __fastcall(ecx=a1, edx=s), ret 0x8 (2 stack args: a3, a4).
 * - If a1->flags & 0x20000: s->word0 = 0, return.
 * - Else init from g_00a319ec: OR 0x60 into the tagged byte of two arrays
 *   (20-byte and 24-byte element strides), set flag 0x20000, init fields,
 *   fn_44f5c0 lookup -> word36, handle a3/a4.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Inner {
    u8 count0;
    u8 count1;
    u8 pad2[0x12];
    u8 *arr0;
    u8 *arr1;
} Inner;

typedef struct ObjNode {
    u8 pad0[0x38];
    Inner *inner;
} ObjNode;

typedef struct Glob {
    u8 pad0[4];
    ObjNode *obj;
} Glob;

typedef struct Arg1 {
    u8 pad0[0x24c];
    u32 flags;
} Arg1;

typedef struct State {
    u16 word0;
    u16 pad2;
    u16 word4;
    u16 word6;
    Arg1 *arg1;
    u8 pad0c[4];
    Glob *global;
    u8 pad14[8];
    u16 word1c;
    u16 word1e;
    u16 word20;
    u8 pad22[0x0a];
    u16 word2c;
    u16 word2e;
    u16 word30;
    u8 pad32[4];
    u16 word36;
    u16 word38;
    u8 pad3a[4];
    u16 word3e;
    u8 pad40[4];
    u32 dword44;
} State;

extern Glob *g_00a319ec;
extern u16 g_00a31f94[][8];

extern short __fastcall fn_44f5c0(void *obj);

void __fastcall t_424660(Arg1 *a1, State *s, int a3, int a4)
{
    Inner *inner;
    u8 *p;
    u8 *q;
    int i;
    int zero;

    s->arg1 = a1;
    if (a1->flags & 0x20000) {
        s->word0 = 0;
        return;
    }

    zero = 0;
    s->global = g_00a319ec;
    if (g_00a319ec == 0) {
        goto check_a4;
    }

    inner = s->global->obj->inner;
    q = inner->arr1;
    p = inner->arr0;
    i = 0;
    if (inner->count0 > (u8)zero) {
        p = p + 10;
        do {
            *(u16 *)p |= 0x60;
            i++;
            p += 0x14;
        } while (i < (int)(u8)inner->count0);
    }
    i = 0;
    if (inner->count1 > (u8)zero) {
        p = q + 10;
        do {
            *(u16 *)p |= 0x60;
            i++;
            p += 0x18;
        } while (i < (int)(u8)inner->count1);
    }

    s->arg1->flags |= 0x20000;
    s->word30 = 4;
    s->word2e = 4;
    s->word2c = 4;
    s->word0 = 0x27;
    s->word1e = (u16)zero;
    s->word1c = (u16)zero;
    s->word20 = 0x400;
    s->dword44 = zero;
    s->word38 = (u16)zero;
    s->word6 = (u16)zero;
    s->word4 = (u16)zero;

    {
        u32 idx = (u16)fn_44f5c0(s->global->obj);
        s->word36 = g_00a31f94[idx][0];
    }
    s->word3e = (u16)zero;
    if (a3 != 0) {
        s->word3e = (u16)a3;
    }

check_a4:
    if (a4 != 0) {
        s->dword44 = 0x00f7f7f7;
        s->word38 = 0x19;
        s->word4 = 3;
    }
}
