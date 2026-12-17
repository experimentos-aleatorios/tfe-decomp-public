#include <stdlib.h>
#include <string.h>
/*
 * probes/r_454a60/cand.c -- Clean C reconstruction of 0x00454a60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454a60..0x00454aec (140 B, TU 26, GAME).
 * - Semantics: Computes palette key ((a2>>4)&0x3f)|(a3<<6), evicts existing
 *   slot via fn_454a00 if keyTable[key] != -1, scans 8-byte slots at self+8
 *   for a free entry (ptr==0, max 5000), reports "Trop de palettes" via
 *   fn_45b2b0 on overflow, calls g_005ea754 vtable+0x130 with a1, stores
 *   result/key, increments count, returns key.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Slot {
    void *ptr;
    int key;
} Slot;

typedef struct PaletteObj {
    char pad0[4];
    int count;
    Slot slots[5000];
    int keyTable[4096];
} PaletteObj;

typedef struct Vtbl130 {
    char pad0[0x130];
    void *(__fastcall *m130)(void *arg);
} Vtbl130;

extern void __stdcall fn_454a00(int key);
extern void __cdecl fn_45b2b0(int a, const char *msg);
extern const char g_004b5cb4[];
extern Vtbl130 *g_005ea754;

int __fastcall t_454a60(PaletteObj *self, void *edx, int a1, int a2, int a3)
{
    int key;
    int i;
    Slot *s;

    key = a3;
    i = a2;
    i = i >> 4;
    key = key << 6;
    i = i & 0x3f;
    key = key | i;
    if (self->keyTable[key] != -1) {
        fn_454a00(key);
    }

    s = self->slots;
    i = 0;
    if (s->ptr != 0) {
        while (s->ptr != 0) {
            if (i >= 5000) {
                goto overflow;
            }
            s++;
            i++;
        }
    }
    if (i < 5000) {
        goto cont;
    }
overflow:
    fn_45b2b0(0, g_004b5cb4);
cont:

    self->keyTable[key] = i;
    self->slots[i].ptr = g_005ea754->m130((void *)a1);
    self->slots[i].key = key;
    self->count++;
    return key;
}
