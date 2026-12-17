/*
 * probes/r_47bd70/READABLE.c -- Clean C reconstruction of 0x0047bd70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047bd70 (159 B, TU 45, GAME)
 * - Semantics: Scans WAV chunks via byte cursor g_00a7b3d8, looking for
 *   'data'/'atad' tags (0x61746164/0x64617461). Unknown chunks are skipped;
 *   after more than 3 unknown chunks, reports "Wave Format Error " and fails.
 *   On a valid data chunk with non-negative size, stores size at out+0x04 and
 *   the data pointer at out+0x24.
 * - Returns 1 on success, 0 on error.
 * - Globals: g_00a7b3d8 (byte cursor), g_004c02a4 (error string).
 * - Callees: fn_47e060 (read u32 at cursor), fn_47bd60 (report error).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct WaveOut {
    unsigned char pad0[4];
    int size;                 /* +0x04 */
    unsigned char pad8[0x1c];
    unsigned char *data;      /* +0x24 */
} WaveOut;

extern unsigned char *g_00a7b3d8;
extern const char g_004c02a4[];
extern unsigned int __fastcall fn_47e060(void *p);
extern void __fastcall fn_47bd60(const char *msg);

int __fastcall t_47bd70(WaveOut *out)
{
    int done;
    int err;
    int count;

    done = 0;
    err = 0;
    count = 0;
    for (;;) {
        unsigned int tag;

        tag = fn_47e060(g_00a7b3d8);
        g_00a7b3d8 += 4;
        if (tag == 0x61746164u || tag == 0x64617461u) {
            unsigned int size;

            size = fn_47e060(g_00a7b3d8);
            g_00a7b3d8 += 4;
            if ((int)size >= 0) {
                out->size = (int)size;
                out->data = g_00a7b3d8;
            }
            done = 1;
        } else {
            count++;
            if ((unsigned short)count > 3) {
                fn_47bd60(g_004c02a4);
                err = 1;
                done = 1;
            } else {
                unsigned int skip;

                skip = fn_47e060(g_00a7b3d8);
                g_00a7b3d8 += skip + 4;
            }
        }
        if (done)
            break;
    }
    return err == 0;
}
