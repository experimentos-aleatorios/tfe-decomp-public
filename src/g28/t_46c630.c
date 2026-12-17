/*
 * probes/r_46c630/READABLE.c -- Clean C reconstruction of PC.EXE 0x0046c630
 * (12 B code / 16 B span; 4 trailing nops are section-alignment padding)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046c630..0x0046c63c (region GAME, TU 28).
 * - Semantics: one-argument __fastcall predicate. The index arrives in ECX;
 *   it reads the byte at g_0079ef00[id] and returns that byte's high bit as
 *   an int in EAX ((unsigned byte >> 7) -> 0 or 1), i.e. an "is slot <id>
 *   flagged?" query on a byte-sized flag table.
 * - Codegen match: /O2 zero-extends the unsigned char load with the
 *   xor eax,eax + mov al idiom, then shr eax,7, reproducing exactly
 *   33 c0 | 8a 81 00 ef 79 00 | c1 e8 07 | c3.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B built, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 * - Callees: none; no IAT imports; no string references.
 */

extern unsigned char g_0079ef00[];

int __fastcall t_46c630(int id)
{
    return g_0079ef00[id] >> 7;
}
