/*
 * probes/r_498520/READABLE.c -- Clean C reconstruction of 0x00498520 (53 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498520 (TU 101, GAME region).
 * - __fastcall(this=ecx, index=edx, subindex=stack); 1 stack arg, ret $4.
 * - If this->field_0c != 0: increment dword at this->arr5c[index][subindex].
 * - Else: load record pointer p = this->arr4c[index], sign-extend byte at
 *   p+subindex+0x400 as third arg, pass dword p[subindex] as second arg,
 *   and call fn_498410(this, ..., ...).
 * - Callee: fn_498410 at 0x00498410.
 * - Verification: screen.py RESULT PASS (built=64 target_code=53 target_span=64
 *   differing=0), lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj498520 {
    char pad0[0x0c];
    int field_0c;
    char pad10[0x3c];
    int *arr4c[4]; /* 0x4c */
    int *arr5c[4]; /* 0x5c */
} Obj498520;

extern void __fastcall fn_498410(Obj498520 *obj, int a, int b);

void __fastcall t_498520(Obj498520 *obj, int index, int subindex)
{
    if (obj->field_0c != 0) {
        obj->arr5c[index][subindex]++;
        return;
    }
    {
        int *p = obj->arr4c[index];
        fn_498410(obj, p[subindex], (char)((char *)p)[subindex + 0x400]);
    }
}
