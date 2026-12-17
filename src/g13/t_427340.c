/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00427340..0x004273d3 (TU 13, 147 B code / 160 B span)
 * - Signature: unsigned char __fastcall t_427340(Dst *dst, Src *src, int lo, int hi)
 * - Checks two axis thresholds from src (negated w8/wA) against [lo, hi] (either order);
 *   on match writes threshold to dst+0x16/+0x3A and returns 1 or 2 based on src flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct { int flags; int pad4; short w8; short wA; } Src;
typedef struct { char pad[0x16]; short f16; char pad2[0x22]; short f3a; } Dst;

unsigned char __fastcall t_427340(Dst *dst, Src *src, int lo, int hi)
{
    short ax;
    int flags;
    short si;

    ax = src->w8;
    flags = src->flags;
    si = src->wA;
    ax = (short)-ax;
    si = (short)-si;

    if (flags & 0x4000) {
        int edi = (short)ax;
        if ((lo >= edi && hi <= edi) || (lo <= edi && hi >= edi)) {
            dst->f16 = ax;
            dst->f3a = ax;
            if (src->flags & 0x80000000)
                return 2;
            return 1;
        }
    }

    if (flags & 0x1000) {
        int eax = (short)si;
        if ((lo >= eax && hi <= eax) || (lo <= eax && hi >= eax)) {
            dst->f16 = si;
            dst->f3a = si;
            if (src->flags & 0x10000000)
                return 2;
            return 1;
        }
    }
    return 0;
}
