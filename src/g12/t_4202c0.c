/*
 * probes/r_4202c0/READABLE.c -- Clean C reconstruction of 0x004202c0 (537 B code / 544 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004202c0..0x004204e0 (GAME, TU 12).
 * - Semantics: Updates a Node entity's target link and dispatches behavior by field_2f2:
 *   1) If (obj->field_24c & 0x20000), calls fn_40bb70(obj) and fn_420630(obj) and returns.
 *   2) Resolves target via fn_42f0a0 when fn_420200(obj) == 3, else falls back to g_004c6560
 *      (and falls back again if null), storing target in obj->next (+0x18).
 *   3) If (target->field_24c & 0x20000), calls fn_40bb70(obj) and fn_420630(obj) and returns.
 *   4) If abs(obj->field_204 - g_004c6560->field_204) > 0xc80, calls fn_4206f0(obj) and returns.
 *   5) Calls fn_432d70(obj, target), then switches on obj->field_2f2 (cases 4..40):
 *      dispatches to fn_422280 / fn_4224c0 / fn_4227c0 / fn_4219e0 / fn_421dd0, or for case 40
 *      checks field_294 & 0x10, field_305 == 4 && !(*g_004b5c58 & 0x2000) -> fn_434c90(g_004c6560),
 *      else fn_4201e0(0x10) ? fn_420630(obj) : fn_4206a0(obj).
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 544/544 B (537 code + 7 pad), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <stdlib.h>

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;          /* 0x18 */
    unsigned char pad1[0x204 - 0x1c];
    int field_204;              /* 0x204 */
    unsigned char pad2[0x24c - 0x208];
    unsigned int field_24c;     /* 0x24c */
    unsigned int flags;         /* 0x250 */
    unsigned char pad3[0x294 - 0x254];
    unsigned int field_294;     /* 0x294 */
    unsigned char pad4[0x2f2 - 0x298];
    unsigned char field_2f2;    /* 0x2f2 */
    unsigned char pad5[0x305 - 0x2f3];
    unsigned char field_305;    /* 0x305 */
} Node;

extern unsigned int *g_004b5c58;
extern Node *g_004c6560;

extern void __fastcall fn_40bb70(Node *obj);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_420200(Node *obj);
extern void __fastcall fn_420630(Node *obj);
extern void __fastcall fn_4206a0(Node *obj);
extern void __fastcall fn_4206f0(Node *obj);
extern void __fastcall fn_4219e0(Node *obj, int arg2);
extern void __fastcall fn_421dd0(Node *obj, int arg2);
extern void __fastcall fn_422280(Node *obj, int arg2);
extern void __fastcall fn_4224c0(Node *obj, int arg2);
extern void __fastcall fn_4227c0(Node *obj, int arg2);
extern Node *__fastcall fn_42f0a0(Node *obj, int *p1, int a, int b, int *p2);
extern void __fastcall fn_432d70(Node *obj, Node *target);
extern void __fastcall fn_434c90(Node *p);

void __fastcall t_4202c0(Node *obj, int arg2, int arg3)
{
    int a;
    int b;
    Node *target;

    if (obj->field_24c & 0x20000) {
        fn_40bb70(obj);
        fn_420630(obj);
        return;
    }

    {
        Node *t;
        if (fn_420200(obj) == 3) {
            t = fn_42f0a0(obj, &b, 0x42d8, 0, &a);
        } else {
            t = g_004c6560;
        }
        target = t ? t : g_004c6560;
    }
    obj->next = target;

    if (target->field_24c & 0x20000) {
        fn_40bb70(obj);
        fn_420630(obj);
        return;
    }

    if (abs(obj->field_204 - g_004c6560->field_204) > 0xc80) {
        fn_4206f0(obj);
        return;
    }

    fn_432d70(obj, target);

    switch (obj->field_2f2) {
    case 17:
        fn_422280(obj, arg2);
        break;
    case 20:
        fn_422280(obj, arg2);
        break;
    case 21:
        fn_4224c0(obj, arg2);
        break;
    case 22:
        fn_4227c0(obj, arg2);
        break;
    case 4:
        fn_4219e0(obj, arg2);
        break;
    case 9:
        fn_4219e0(obj, arg2);
        break;
    case 10:
        fn_4219e0(obj, arg2);
        break;
    case 11:
        fn_4219e0(obj, arg2);
        break;
    case 12:
        fn_4219e0(obj, arg2);
        break;
    case 23:
        fn_4219e0(obj, arg2);
        break;
    case 30:
        fn_4219e0(obj, arg2);
        break;
    case 32:
        fn_4219e0(obj, arg2);
        break;
    case 34:
        fn_4219e0(obj, arg2);
        break;
    case 35:
        fn_4219e0(obj, arg2);
        break;
    case 36:
        fn_4219e0(obj, arg2);
        break;
    case 5:
        fn_421dd0(obj, arg2);
        break;
    case 6:
        fn_421dd0(obj, arg2);
        break;
    case 7:
        fn_421dd0(obj, arg2);
        break;
    case 8:
        fn_421dd0(obj, arg2);
        break;
    case 14:
        fn_421dd0(obj, arg2);
        break;
    case 19:
        fn_421dd0(obj, arg2);
        break;
    case 33:
        fn_421dd0(obj, arg2);
        break;
    case 38:
        fn_421dd0(obj, arg2);
        break;
    case 40:
        if (obj->field_294 & 0x10) {
            if (obj->field_305 == 4 && !(*g_004b5c58 & 0x2000)) {
                fn_434c90(g_004c6560);
                return;
            }
            if (fn_4201e0(0x10)) {
                fn_420630(obj);
                return;
            }
            fn_4206a0(obj);
        }
        break;
    }
}
