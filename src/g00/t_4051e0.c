/*
 * probes/r_4051e0/cand.c -- Clean C reconstruction of 0x004051e0 (132 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004051e0 (TU 0, GAME).
 * - Semantics: Loads a 0x400-byte buffer from "BESCES-01285" via fn_41b2a0/fn_45a0b0,
 *   validates a simple byte-sum checksum over the first 0x3fc bytes against the dword
 *   at offset 0x3fc, sets g_004c6334 to 6 on success or 11 on failure, then calls
 *   fn_403a90, fn_403b90, fn_406450(g_004c6348).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern char g_004ad0e8[];
extern int g_004c6334;
extern int g_004c6348;
extern unsigned char g_00a6a9c0[0x400];

extern int __fastcall fn_41b2a0(int a, const char *name, void *buf, unsigned int size);
extern int __fastcall fn_45a0b0(void *dst, int size);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);
extern void __fastcall fn_406450(int a);

void __fastcall t_4051e0(void)
{
    unsigned char ok;
    int sum;
    int i;

    sum = 0;
    ok = (unsigned char)fn_41b2a0(0, g_004ad0e8, g_00a6a9c0, 0x400);
    fn_45a0b0(g_00a6a9c0, 0x400);

    if (!ok) {
        g_004c6334 = 11;
    } else {
        for (i = 0; i < 0x3fc; i++) {
            sum += g_00a6a9c0[i];
        }
        g_004c6334 = 11;
        if ((unsigned int)sum == *(unsigned int *)(g_00a6a9c0 + 0x3fc)) {
            g_004c6334 = 6;
        }
    }

    fn_403a90();
    fn_403b90();
    fn_406450(g_004c6348);
}
