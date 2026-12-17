/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464550..0x004645C4 (117 B code, 128 B span) in GAME/TU28.
 * - __fastcall method (this in ECX): int __fastcall t_464550(void *self, int edx, int a, int b)
 * - Validates index a against count at self+0x3C8, computes a 59-dword slot at self+0x2C,
 *   loads node pointer, validates b against node count at node+0xE8.
 * - On success, copies a 12-byte triplet (node+0x28 + b*12: three dwords) into
 *   self+0x3BC, self+0x3C0, self+0x3C4 and returns 1. Returns 0 on any bounds failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c), wibo 1.2.0.
 * - Verification: screen differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_464550(void *self, int edx_unused, int a, int b)
{
    unsigned char *base = (unsigned char *)self;
    int *slot;
    unsigned char *node;

    (void)edx_unused;

    if (a >= 0 && a < *(int *)(base + 0x3C8)) {
        if (b >= 0) {
            slot = (int *)(base + 0x2C + a * 59 * 4);
            node = (unsigned char *)*slot;
            if (b < *(int *)(node + 0xE8)) {
                int b12 = b * 12;
                *(int *)(base + 0x3BC) = *(int *)(node + 0x28 + b12);
                *(int *)(base + 0x3C0) = *(int *)((unsigned char *)(*(int *)slot) + 0x2C + b12);
                *(int *)(base + 0x3C4) = *(int *)((unsigned char *)(*(int *)slot) + 12 * (b + 4));
                return 1;
            }
        }
    }
    return 0;
}
