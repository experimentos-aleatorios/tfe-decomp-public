/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418c10..0x00418d30 (TU 11, 288 B code / 288 B span).
 * - Semantics: Dispatches queued action entries in g_00a60120[0..g_004c63dc-1] in 4 flag passes
 *   (0x20, 0x100, 0x200, 0x80) and resets g_004c63dc to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Entry418ae0 {
    void *obj;
    int flags;
    int extra;
} Entry418ae0;

extern int g_004c63dc;
extern Entry418ae0 g_00a60120[];
extern short g_00a5f640;
extern short g_00a5f642;
extern short g_00a5f644;

extern void __fastcall fn_415290(void *obj, int flags);
extern void __fastcall fn_418b80(Entry418ae0 *self);
extern void __fastcall fn_418e20(int a, int b, int c, int d, int e);
extern void __fastcall fn_417cf0(void *obj, int extra, int flags);
extern void __fastcall fn_418f20(void *obj, int flags);

void __fastcall t_418c10(void)
{
    int i;

    for (i = 0; i < g_004c63dc; i++) {
        if (g_00a60120[i].flags & 0x20) {
            *((unsigned char *)g_00a60120[i].obj + 0x2c) &= 0xbf;
            fn_415290(g_00a60120[i].obj, g_00a60120[i].flags);
            fn_418b80(&g_00a60120[i]);
        }
    }

    for (i = 0; i < g_004c63dc; i++) {
        if (g_00a60120[i].flags & 0x100) {
            fn_418e20(
                (int)g_00a60120[i].obj >> 16,
                (int)g_00a60120[i].obj & 0xffff,
                g_00a60120[i].extra >> 16,
                g_00a60120[i].flags >> 16,
                g_00a60120[i].extra & 0xffff
            );
        }
    }

    for (i = 0; i < g_004c63dc; i++) {
        if (g_00a60120[i].flags & 0x200) {
            fn_417cf0(g_00a60120[i].obj, g_00a60120[i].extra, g_00a60120[i].flags);
        }
    }

    for (i = 0; i < g_004c63dc; i++) {
        int flags = g_00a60120[i].flags;
        if (flags & 0x80) {
            if (flags & 0x02) {
                short *p = (short *)g_00a60120[i].extra;
                g_00a5f640 = p[0];
                g_00a5f642 = p[1];
                g_00a5f644 = p[2];
            } else if (g_00a60120[i].extra != 0) {
                g_00a5f642 = (short)g_00a60120[i].extra;
            }
            fn_418f20(g_00a60120[i].obj, flags);
        }
    }

    g_004c63dc = 0;
}
