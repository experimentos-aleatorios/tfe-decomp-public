/*
 * probes/r_454cc0/READABLE.c -- Clean C reconstruction of 0x00454cc0 (41 B + 7 B nop = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454cc0..0x00454cf0 (TU 26, GAME).
 * - Semantics: Initializes a singly-linked free list in an array of 4-byte slots.
 *   For i in [0, count-2], slot[i] = ((unsigned int)&slot[i+1]) | 3.
 *   slot[count-1] = 0x00FFFFFF (sentinel). Returns the array pointer.
 * - Calling convention: __fastcall (ECX=arr, EDX=count).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

unsigned int *__fastcall t_454cc0(unsigned int *arr, int count)
{
    int i;
    int n;

    n = count - 1;
    if (n > 0) {
        for (i = 0; i < n; i++) {
            arr[i] = ((unsigned int)&arr[i + 1]) | 3;
        }
    }
    arr[count - 1] = 0x00FFFFFF;
    return arr;
}
