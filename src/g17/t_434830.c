/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434830..0x00434923 (243 B code / 256 B span, TU 17 / GAME).
 * - Semantics: Validates current slot index in g_00a68fc0 against short table at
 *   g_004b5c58+0x18. If valid, stores index into self->field_2f4. When g_00a68fc4
 *   bit 1 is set, advances (bit 2 set) or retreats (bit 2 clear) through [0,0x21]
 *   wrapping at ends, skipping empty slots. Returns 1 on success, 0 if initial slot
 *   is missing or empty.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct T434830Obj {
    unsigned char pad[0x2f4];
    unsigned char field_2f4;
} T434830Obj;

extern unsigned int *g_004b5c58;
extern unsigned short g_00a68fc0;
extern unsigned short g_00a68fc4;

int __fastcall t_434830(T434830Obj *self)
{
    short cur;
    unsigned char flags;
    int idx;

    cur = (short)g_00a68fc0;
    if (cur != 0) {
        if (((short *)((char *)g_004b5c58 + 0x18))[cur] != 0) {
            self->field_2f4 = (unsigned char)cur;
            flags = (unsigned char)g_00a68fc4;
            if (flags & 2) {
                if (flags & 4) {
                    idx = (short)g_00a68fc0;
                    self->field_2f4 = (unsigned char)(((idx + 1) >= 0x22) ? 0 : idx + 1);
                    if (((short *)((char *)g_004b5c58 + 0x18))[self->field_2f4] == 0) {
                        do {
                            idx = self->field_2f4;
                            idx++;
                            if (idx >= 0x22) {
                                idx = 0;
                            }
                            self->field_2f4 = (unsigned char)idx;
                        } while (((short *)((char *)g_004b5c58 + 0x18))[idx & 0xff] == 0);
                    }
                } else {
                    idx = (short)g_00a68fc0;
                    self->field_2f4 = (unsigned char)((idx - 1) < 0 ? 0x21 : idx - 1);
                    if (((short *)((char *)g_004b5c58 + 0x18))[self->field_2f4] == 0) {
                        do {
                            idx = self->field_2f4;
                            self->field_2f4 = (unsigned char)((idx - 1) < 0 ? 0x21 : idx - 1);
                        } while (((short *)((char *)g_004b5c58 + 0x18))[self->field_2f4] == 0);
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
