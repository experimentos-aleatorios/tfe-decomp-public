/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424780..0x00424860 (TU 12, GAME).
 * - Semantics: If g_00a319bc is nonzero, initializes a sprite/object record from
 *   a source record: sets type 0x2b, copies/negates position fields, calls
 *   fn_440f70 to query terrain/collision, conditionally adjusts Y based on flags,
 *   then sets random color/intensity fields via fn_418dd0.
 * - __fastcall (Src424780 *src=ecx, Dst424780 *dst=edx, int arg3, int arg4).
 * - Globals: g_00a319bc. Callees: fn_440f70, fn_418dd0.
 */

typedef struct Src424780 {
    char pad0[0x0c];
    short f0c;
    short f0e;
    short f10;
    char pad12[0x12];
    int f24;
} Src424780;

typedef struct Dst424780 {
    short f00;
    char pad02[0x0e];
    int f10;
    short f14;
    short f16;
    short f18;
    char pad1a[0x12];
    short f2c;
    short f2e;
    short f30;
    char pad32[0x12];
    int f44;
} Dst424780;

typedef struct Local424780 {
    int flags;
    char pad4[4];
    short f0c;
    short f0e;
} Local424780;

extern int g_00a319bc;
extern int __fastcall fn_440f70(int zero, int x, int y, Local424780 *out);
extern int __fastcall fn_418dd0(void);

void __fastcall t_424780(Src424780 *src, Dst424780 *dst, int arg3, int arg4)
{
    Local424780 local;
    int srcFlags;
    int v;
    int r;
    short fix;

    dst->f10 = g_00a319bc;
    if (g_00a319bc == 0) {
        return;
    }

    dst->f00 = 0x2b;
    dst->f14 = (short)-src->f0c;
    dst->f16 = src->f0e;
    dst->f18 = src->f10;

    if (fn_440f70(0, (int)src->f0c, (int)src->f10, &local) != 0) {
        v = -(int)src->f0e;
        srcFlags = src->f24;
        if (!(srcFlags & 0x20) && (local.flags & 0x1000)) {
            short dy = local.f0e;
            if (v > (int)dy) {
                fix = (short)(-16 - dy);
                goto store_fix;
            }
        }
        if (!(srcFlags & 0x10) && (local.flags & 0x4000)) {
            short cx = local.f0c;
            if (cx != 0) {
                if (v > (int)cx) {
                    fix = (short)(-16 - cx);
store_fix:
                    dst->f16 = fix;
                }
            }
        }
    }

    r = fn_418dd0();
    r = (r & 0x1f) + 0x80;
    dst->f44 = 0x00808080;
    dst->f30 = (short)r;
    dst->f2e = (short)r;
    dst->f2c = (short)r;
}
