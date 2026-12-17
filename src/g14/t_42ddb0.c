/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ddb0 (17 B code, 32 B span)
 * - Simple wrapper: saves arg, calls fn_409050(key), then fn_408fa0(key).
 * - Compiler: MSVC 5.0 SP3 /Gr /O2.
 */

extern int __fastcall fn_409050(int key);
extern void __fastcall fn_408fa0(int key);

void __fastcall t_42ddb0(int key)
{
    fn_409050(key);
    fn_408fa0(key);
}
