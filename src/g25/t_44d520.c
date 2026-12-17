/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d520..0x0044d580 (TU 25, 87 B code / 96 B span).
 * - Semantics: Walks an indexed variable-length u16 list table at self->lists
 *   (+0x238) and returns 1 if `val` appears in list `idx`, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef unsigned short u16;

typedef struct Obj44d520 {
    unsigned char pad[0x238];
    u16 *lists;
} Obj44d520;

int __fastcall t_44d520(Obj44d520 *self, int val, int idx)
{
    u16 *p;

    p = self->lists;
    if (p != 0) {
        int k;
        for (k = 0; k < idx; k++) {
            unsigned int n = *p;
            p += n + 1;
        }
        {
            int count = *p++;
            int i;
            for (i = 0; i < count; i++) {
                if (val == *p++)
                    return 1;
            }
        }
    }
    return 0;
}
