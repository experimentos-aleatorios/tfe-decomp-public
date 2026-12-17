/*
 * probes/r_40d270/READABLE.c -- Clean C reconstruction of 0x0040d270
 * PORT NOTES: __fastcall(obj=ecx, idxA=edx, idxB=[esp+4], factor=[esp+8]);
 * Interpolate short-indexed vertex triplets into g_00a69160[].
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
typedef struct Obj40d270 {
    unsigned char pad0[4];
    unsigned char count;
    unsigned char pad5[11];
    short *table;
} Obj40d270;

extern short g_00a69160[];

void __fastcall t_40d270(Obj40d270 *obj, short *idxA, short *idxB, int factor)
{
    short *tbl;
    short *dst;
    int i;

    tbl = obj->table;
    dst = g_00a69160;
    for (i = 0; i < (int)obj->count; i++, dst += 3) {
        int ia = idxA[i] * 3;
        int ib = idxB[i] * 3;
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
