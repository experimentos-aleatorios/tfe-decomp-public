/*
 * probes/r_423560/cand.c -- Clean C reconstruction of 0x00423560 (131 B / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423560..0x004235f0 (TU 12, 131 B code / 144 B span).
 * - Semantics: If g_00a31a08 is non-null, initialize dst object fields from src
 *   vec3, call fn_44f5c0 on g_00a31a08->field4, and set default scales/type/flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py
 */

typedef struct Obj10 {
    char pad0[4];
    void *field4;
} Obj10;

typedef struct Obj {
    short type;             /* 0x00 */
    char pad2[2];           /* 0x02 */
    short field4;           /* 0x04 */
    char pad6[10];          /* 0x06 */
    Obj10 *field10;         /* 0x10 */
    short v14;              /* 0x14 */
    short v16;              /* 0x16 */
    short v18;              /* 0x18 */
    char pad1a[2];          /* 0x1a */
    short v1c;              /* 0x1c */
    short v1e;              /* 0x1e */
    short v20;              /* 0x20 */
    char pad22[10];         /* 0x22 */
    short v2c;              /* 0x2c */
    short v2e;              /* 0x2e */
    short v30;              /* 0x30 */
    char pad32[4];          /* 0x32 */
    short v36;              /* 0x36 */
    char pad38[4];          /* 0x38 */
    short v3c;              /* 0x3c */
    char pad3e[2];          /* 0x3e */
    int v40;                /* 0x40 */
} Obj;

typedef struct Src {
    short x;
    short y;
    short z;
} Src;

extern Obj10 *g_00a31a08;
extern short __fastcall fn_44f5c0(void *obj);

void __fastcall t_423560(Src *src, Obj *dst, int unused, int param)
{
    short hi;

    (void)unused;
    hi = (short)(param >> 16);
    dst->field10 = g_00a31a08;
    if (g_00a31a08 != 0) {
        dst->type = 0x16;
        dst->v36 = fn_44f5c0(dst->field10->field4);
        dst->v14 = src->x;
        dst->v16 = src->y;
        dst->v18 = src->z;
        dst->v20 = 0;
        dst->v1e = 0;
        dst->v1c = 0;
        dst->v30 = 0x100;
        dst->v2e = 0x100;
        dst->v2c = 0x100;
        dst->v40 = (int)hi;
        dst->v3c = (short)param;
        dst->field4 = 0x80;
    }
}
