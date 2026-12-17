/*
 * probes/r_464200/READABLE.c -- Clean C reconstruction of PC.EXE 0x00464200 (16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464200..0x00464210 (region GAME / TU 28, 16 B code).
 * - Semantics: Virtual-slot tail call. The global g_005ea754 holds an object
 *   pointer. If it is NULL the function returns immediately; otherwise it jumps
 *   (tail call, no arguments) to the function pointer stored at offset 0x100
 *   inside that object -- i.e. the handler of the vtable slot #64.
 * - Inputs/outputs: none (leaf, no stack arguments, no return value).
 * - Globals: g_005ea754 (GameObj *).
 * - Structs: GameObj -- 64 opaque vtable slots (0x000..0x0FF) followed by the
 *   tail-called handler pointer at 0x100 (sizeof == 0x104).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct GameObj {
    void *vslots[64];                     /* 0x000..0x0FF: earlier vtable slots */
    void (__fastcall *slot_100)(void);    /* 0x100: the tail-called handler     */
} GameObj;                               /* sizeof == 0x104 */

extern GameObj *g_005ea754;

void __fastcall t_464200(void)
{
    GameObj *obj = g_005ea754;

    if (obj != 0) {
        obj->slot_100();
    }
}
