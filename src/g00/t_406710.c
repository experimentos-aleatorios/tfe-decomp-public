/*
 * probes/r_406710/READABLE.c -- Clean C reconstruction of 0x00406710 (619 B code / 624 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406710..0x00406980 (TU 0, GAME).
 * - Semantics: Calls the frame/setup helper, selects one of two parameter blocks
 *   according to g_004c63ac, emits the two mode-dependent header records, then
 *   emits the common configuration records through fn_459cb0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 624/624 span (619 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant OK.
 */

typedef struct ConfigBlock {
    int value00;
    int value04;
    int value08;
    int value0c;
    int value10;
    int value14;
    int value18;
    int value1c;
    int value20;
    int value24;
    int value28;
    int value2c;
    int value30;
    int value34;
    int value38;
    int value3c;
    int value40;
    int value44;
    int value48;
    int value4c;
    int value50;
    int value54;
    int value58;
    int value5c;
    int value60;
    int value64;
    int value68;
    int value6c;
    int value70;
    int value74;
} ConfigBlock;

extern int g_004c63ac;
extern ConfigBlock g_00a6a320;
extern ConfigBlock g_00a6a6a0;

extern void __fastcall fn_459ca0(void);
extern void __cdecl fn_459cb0(int a, int b, int c, ...);

void __fastcall t_406710(void)
{
    ConfigBlock *cfg;

    fn_459ca0();

    if (!(g_004c63ac)) {
        cfg = &g_00a6a6a0;
        fn_459cb0(0, 8, 2, cfg->value44, cfg->value3c);
        fn_459cb0(0, 4, 2, cfg->value44, cfg->value38);
    } else {
        cfg = &g_00a6a320;
        fn_459cb0(0, 8, 1, cfg->value2c);
        fn_459cb0(0, 4, 1, cfg->value28);
    }

    fn_459cb0(1, 0x20, 1, cfg->value40);
    fn_459cb0(0, 2, 1, cfg->value1c);
    fn_459cb0(0, 1, 1, cfg->value20);
    fn_459cb0(0, 1, 1, cfg->value48);
    fn_459cb0(0, 3, 1, cfg->value24);
    fn_459cb0(0x10, 0, 1, cfg->value4c);
    fn_459cb0(0x10, 0, 1, cfg->value30);
    fn_459cb0(0x40, 0, 1, cfg->value50);
    fn_459cb0(0x40, 0, 1, cfg->value34);
    fn_459cb0(0x20, 0, 1, cfg->value58);
    fn_459cb0(0x20, 0, 1, cfg->value3c);
    fn_459cb0(0x80, 0, 1, cfg->value54);
    fn_459cb0(0x80, 0, 1, cfg->value38);
    fn_459cb0(0, 0x10, 1, cfg->value0c);
    fn_459cb0(0, 0x10, 1, cfg->value5c);
    fn_459cb0(0, 0x80, 1, cfg->value00);
    fn_459cb0(0, 0x40, 1, cfg->value04);
    fn_459cb0(0, 0x20, 1, cfg->value08);
    fn_459cb0(0, 0x20, 1, cfg->value10);
    fn_459cb0(1, 4, 1, cfg->value60);
    fn_459cb0(1, 8, 1, cfg->value64);
    fn_459cb0(1, 1, 1, cfg->value68);
    fn_459cb0(1, 2, 1, cfg->value6c);
    fn_459cb0(1, 0x40, 1, cfg->value18);
    fn_459cb0(0, 0x0c, 1, cfg->value14);
    fn_459cb0(8, 0, 1, cfg->value74);
    fn_459cb0(1, 0, 1, cfg->value70);
}
