/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043af40..0x0043af90 (TU 20, GAME, 74 B code / 80 B span)
 * - Semantics: Computes g_00a2f270 = g_00a371c0 + g_004b5c58->byte15 (zero-extended),
 *   then initializes two 3-field config blocks at 0x00a2f420 and 0x00a2f760 with
 *   {field0=1, field4=0x140, field8=0xF0}.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct ConfigBlock {
    int field0; /* +0x00 */
    int field4; /* +0x04 */
    int field8; /* +0x08 */
} ConfigBlock;

typedef struct Global43af40 {
    unsigned char pad[0x15];
    unsigned char byte15;
} Global43af40;

extern Global43af40 *g_004b5c58;
extern int g_00a371c0;
extern int g_00a2f270;
extern ConfigBlock g_00a2f420;
extern ConfigBlock g_00a2f760;

void __fastcall t_43af40(void)
{
    int v140;
    int vF0;
    int v1;

    v140 = 0x140;
    g_00a2f270 = g_00a371c0 + g_004b5c58->byte15;
    vF0 = 0xF0;
    v1 = 1;

    g_00a2f420.field4 = v140;
    g_00a2f420.field8 = vF0;
    g_00a2f420.field0 = v1;

    g_00a2f760.field4 = v140;
    g_00a2f760.field8 = vF0;
    g_00a2f760.field0 = v1;
}
