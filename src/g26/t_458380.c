/*
 * probes/r_458380/cand.c -- Clean C reconstruction of 0x00458380 (211 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458380..0x00458460 (TU 26, GAME).
 * - Semantics: If g_00534a18 is set, calls fn_45d400/fn_46ca50, queries two
 *   byte flags via fn_459d50, inverts them, then if both g_00534a08 and
 *   g_00534a04 are set, writes a 4-byte packet to each buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00534a18;
extern unsigned char *g_00534a08;
extern unsigned char *g_00534a04;

extern void __fastcall fn_45d400(void);
extern void __fastcall fn_46ca50(void);
extern void __fastcall fn_459d50(unsigned char *a, unsigned char *b);

void __fastcall t_458380(void)
{
    unsigned char b0;
    unsigned char b1;

    b0 = 0;
    b1 = 0;
    if (g_00534a18 == 0) {
        return;
    }

    fn_45d400();
    fn_46ca50();
    fn_459d50(&b0, &b1);

    b0 = (unsigned char)~b0;
    b1 = (unsigned char)~b1;

    if (g_00534a08 == 0) {
        return;
    }
    if (g_00534a04 == 0) {
        return;
    }

    g_00534a04[0] = 0;
    g_00534a08[0] = 0;
    g_00534a04[1] = 0x40;
    g_00534a08[1] = 0x40;
    g_00534a04[0] = 0xFF;
    g_00534a04[0] = 0xFF;
    g_00534a04[1] = 0x40;
    g_00534a04[1] = 0x40;
    g_00534a08[2] = b0;
    g_00534a04[2] = b0;
    g_00534a08[3] = b1;
    g_00534a04[3] = b1;
}
