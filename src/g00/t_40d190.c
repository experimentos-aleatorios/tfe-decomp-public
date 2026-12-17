/*
 * src/g00/t_40d190.c -- Clean C reconstruction of 0x0040d190 (223 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d190..0x0040d270 (TU 0, GAME).
 * - Semantics: Linearly interpolates obj->count 3-component short vectors indexed
 *   by idxA[i] and idxB[i] with fixed-point factor (>> 10) into g_00a69160[].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj40d190 {
    unsigned char pad0[4];
    unsigned char count;
    unsigned char pad5[11];
    short *table;
} Obj40d190;

extern short g_00a69160[];

void __fastcall t_40d190(Obj40d190 *obj, unsigned char *idxA,
                         unsigned char *idxB, int factor)
{
    short *tbl;
    int i;
    short *dst;

    tbl = obj->table;
    dst = g_00a69160;
    for (i = 0; i < (int)obj->count; i++, dst += 3) {
        unsigned int ia = (unsigned int)idxA[i] * 3;
        unsigned int ib = (unsigned int)idxB[i] * 3;
        int ax = tbl[ia];
        int ay = tbl[ia + 1];
        int az = tbl[ia + 2];
        int bx = tbl[ib];
        int by = tbl[ib + 1];
        int bz = tbl[ib + 2];

        dst[0] = (short)(ax + ((short)(bx - ax) * factor >> 10));
        dst[1] = (short)(ay + ((short)(by - ay) * factor >> 10));
        dst[2] = (short)(az + ((short)(bz - az) * factor >> 10));
    }
}
