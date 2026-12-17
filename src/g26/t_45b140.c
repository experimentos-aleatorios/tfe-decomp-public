/*
 * probes/r_45b140/cand.c - reconstructed candidate for 0x0045b140 (t_45b140)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b140..0x0045b17f (62 bytes code, span 64)
 * - Signature: __fastcall t_45b140(void *a, void *b, unsigned int arg3)
 *   ecx=a, edx=b, arg3 on stack; function cleans 4 bytes (ret 4).
 * - Logic: if (g_00546AF8 != 0 && fn_470ec0(a) != 0) call fn_471040(a,b,arg3)
 *   else call fn_471270(a,b,arg3).
 */

extern int g_00546af8;
extern int __fastcall fn_470ec0(unsigned int arg);
extern void __fastcall fn_471040(void *a, void *b, unsigned int size);
extern int __fastcall fn_471270(void *stream, void *dst, unsigned int size);

void __fastcall t_45b140(void *a, void *b, unsigned int arg3)
{
    if (g_00546af8 != 0 && fn_470ec0((unsigned int)a) != 0) {
        fn_471040(a, b, arg3);
    } else {
        fn_471270(a, b, arg3);
    }
}