/*
 * probes/r_457ce0/READABLE.c -- Clean C reconstruction of 0x00457ce0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457ce0..0x00457d50 (TU 26, GAME).
 * - Semantics: If a global count (g_005349ec) is nonzero and a dirty flag
 *   (g_005349e8) is set, clears the dirty flag and iterates over an array of
 *   0x114-byte entries at g_005106b0. For each non-null handle, calls
 *   fn_46b440(handle, 0) then fn_46b360(handle), clears the slot, decrements
 *   g_005349f4, and reloads count from g_005349ec. Returns 0 when count is
 *   zero, 1 otherwise.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 106 B code, 0 differing bytes, PASS.
 */

typedef struct Entry114 {
    void *handle;
    char pad[0x110];
} Entry114; /* sizeof == 0x114 */

extern int g_005349ec;
extern int g_005349e8;
extern int g_005349f4;
extern Entry114 g_005106b0[];

extern void __fastcall fn_46b440(void *handle, int arg);
extern void __fastcall fn_46b360(void *handle);

int __fastcall t_457ce0(void)
{
    int count;
    int i;
    Entry114 *p;

    count = g_005349ec;
    if (count == 0) {
        return 0;
    }

    if (g_005349e8 == 0) {
        return 1;
    }

    g_005349e8 = 0;
    i = 0;
    if (count > 0) {
        p = g_005106b0;
        do {
            if (p->handle != 0) {
                fn_46b440(p->handle, 0);
                fn_46b360(p->handle);
                g_005349f4--;
                p->handle = 0;
                count = g_005349ec;
            }
            i++;
            p++;
        } while (i < count);
    }

    return 1;
}
