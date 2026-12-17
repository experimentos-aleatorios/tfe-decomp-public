/*
 * src/game/t_41ad30.c -- Clean C reconstruction of 0x0041ad30 (217 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ad30..0x0041ae0f (TU 11, GAME).
 * - Semantics: Transforms two tracked nodes of an object into shared scratch points,
 *   derives planar deltas and a scaled depth delta, then encodes a two-word tilt
 *   value.  With no tracked nodes it inherits the parent node's angle instead.
 * - The fastcall ABI passes `self` in ECX, `out1` in EDX, and `out2` on the stack.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Node Node;

struct Node {
    char pad0[4];
    Node *parent;
    char pad8[0x38];
    short baseAngle;
    short pad42;
    short angle;
};

typedef struct Object Object;

struct Object {
    char pad0[0x20];
    Node *node;
    char pad24[0x30];
    void *node54;
    void *node58;
};

extern int g_00a5c7f0;
extern int g_00a5c7f4;
extern int g_00a5c7f8;
extern int g_00a5c800;
extern int g_00a5c804;
extern int g_00a5c808;

extern void __fastcall fn_40be20(Object *self, void *node, int *out);
extern int __fastcall fn_41ae40(int sum, int baseZ);
extern int __fastcall fn_41ae90(int x, int y);

void __fastcall t_41ad30(Object *self, short *out1, short *out2)
{
    void *a = self->node54;
    void *b = self->node58;

    if (a != 0 && b != 0) {
        int x, y, z, dist, angle;

        fn_40be20(self, a, &g_00a5c7f0);
        fn_40be20(self, b, &g_00a5c800);

        y = g_00a5c808;
        x = g_00a5c800 - g_00a5c7f0;
        y = g_00a5c7f8 - y;
        z = (g_00a5c7f4 - g_00a5c804) >> 4;
        dist = fn_41ae40(x * x + y * y, g_00a5c804);
        angle = fn_41ae90(x, y) << 4;
        *out1 = (short)angle;
        if (out2 != 0) {
            *out2 = (short)(fn_41ae90(z, dist) << 4);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
    } else {
        Node *node = self->node;
        short value = node->angle + node->parent->baseAngle;

        *out1 = value;
        if (out2 != 0) {
            *out2 = 0;
        }
    }
}
