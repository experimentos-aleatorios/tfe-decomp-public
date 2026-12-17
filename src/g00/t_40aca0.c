/*
 * probes/r_40aca0/cand.c -- Clean C reconstruction of 0x0040aca0 (256 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040aca0..0x0040ada0 (TU 0, GAME).
 * - Dispatches on g_00a68fc2. Case 0: g_00a69008=10, g_004c6560 fields 30b/30a.
 * - Cases 1/2: if g_004b5c58->field_48/46 nonzero, write 0x7F/0x35, subtract 30
 *   with clamp and accumulate remainder into g_00a6900b/g_00a6900a.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj4B5C58 {
    unsigned char pad[0x46];
    short field_46;
    short field_48;
} Obj4B5C58;

typedef struct Obj4C6560 {
    unsigned char pad[0x30a];
    unsigned char field_30a;
    unsigned char field_30b;
} Obj4C6560;

extern short g_00a68fc2;
extern Obj4B5C58 *g_004b5c58;
extern Obj4C6560 *g_004c6560;
extern unsigned char g_00a69008;
extern unsigned char g_00a6900a;
extern unsigned char g_00a6900b;

void __fastcall t_40aca0(void)
{
    short val;
    int rem;

    switch (g_00a68fc2) {
    case 0:
        g_00a69008 = 10;
        g_004c6560->field_30b = 0x7f;
        g_004c6560->field_30a = 0x35;
        return;
    case 2:
        if (g_004b5c58->field_46 == 0)
            return;
        g_004c6560->field_30b = 0x7f;
        g_004c6560->field_30a = 0x35;
        val = g_004b5c58->field_46;
        rem = (int)val - 30;
        if (rem >= 0) {
            g_004b5c58->field_46 = (short)(val - 30);
            g_00a6900a = 30;
        } else {
            g_00a6900a += (unsigned char)g_004b5c58->field_46;
            g_004b5c58->field_46 = 0;
        }
        return;
    case 1:
        if (g_004b5c58->field_48 == 0)
            return;
        g_004c6560->field_30b = 0x7f;
        g_004c6560->field_30a = 0x35;
        val = g_004b5c58->field_48;
        rem = (int)val - 30;
        if (rem >= 0) {
            g_004b5c58->field_48 = (short)(val - 30);
            g_00a6900b = 30;
        } else {
            g_00a6900b += (unsigned char)g_004b5c58->field_48;
            g_004b5c58->field_48 = 0;
        }
        return;
    default:
        return;
    }
}
