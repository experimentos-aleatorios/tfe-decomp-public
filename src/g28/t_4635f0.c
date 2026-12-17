/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004635f0..0x00463646 (87 B code / 96 B span, TU 28).
 * - Semantics: __fastcall void/BOOL-like unlock on object `p` (this in ECX).
 *   If global g_005e8ee0 points to p, clear it. Clears p->field_0c, then calls
 *   vtbl slot 0x80 on p->field_14 with (obj, 0). On failure (nonzero), resolves
 *   error string via fn_00471770, logs " : unlock bmap (%s)" via fn_0045b2b0(8,...),
 *   returns 0. On success, sets p->field_00 = 0x01000000 and returns 1.
 * - Globals: g_005e8ee0 (current/unlocked object ptr), g_004b72e8 format string.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct S4635f0 {
    unsigned long field_00;
    char pad04[8];
    unsigned long field_0c;
    char pad10[4];
    void *field_14;
} S4635f0;

typedef int (__stdcall *S4635f0Vfn)(void *obj, int arg);

extern unsigned long g_005e8ee0;
extern const char g_004b72e8[];

extern void *__fastcall fn_00471770(void *p);
extern int __cdecl fn_0045b2b0(int level, const char *fmt, void *arg);

int __fastcall t_4635f0(S4635f0 *p)
{
    void *v;
    int res;

    if (g_005e8ee0 == (unsigned long)p) {
        g_005e8ee0 = 0;
    }

    v = p->field_14;
    p->field_0c = 0;

    {
        S4635f0Vfn *vtbl = *(S4635f0Vfn **)v;
        res = vtbl[0x80 / 4](v, 0);
    }

    if (res != 0) {
        void *s = fn_00471770((void *)res);
        fn_0045b2b0(8, g_004b72e8, s);
        return 0;
    }

    p->field_00 = 0x01000000;
    return 1;
}
