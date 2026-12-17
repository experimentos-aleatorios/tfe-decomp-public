/*
 * probes/r_44d600/cand.c -- Clean C reconstruction of 0x0044d600
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d600..0x0044d644 (68 B code + 12 B align = 80 B span)
 * - Semantics: Scans a global array of 40 object pointers at 0x00a30b5c.
 *   For each non-null entry whose flags at +0x250 have bit 5 set and whose
 *   short id at +0x2bc matches the argument (ecx, fastcall), calls
 *   fn_449170(entry); if it returns nonzero, calls fn_44d650(entry).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj44d600 {
    unsigned char pad0[0x250];
    unsigned int flags250;
    unsigned char pad254[0x2bc - 0x254];
    short id2bc;
} Obj44d600;

extern Obj44d600 *g_00a30b5c[40];
extern int __fastcall fn_449170(Obj44d600 *obj);
extern void __fastcall fn_44d650(Obj44d600 *obj);

void __fastcall t_44d600(int id)
{
    Obj44d600 **p;
    Obj44d600 *obj;
    int objId;

    for (p = g_00a30b5c; (int)p < (int)(g_00a30b5c + 40); p++) {
        obj = *p;
        if (obj != 0 && (obj->flags250 & 0x20) != 0) {
            objId = obj->id2bc;
            if (objId == id) {
                if (fn_449170(obj))
                    fn_44d650(obj);
                return;
            }
        }
    }
}
