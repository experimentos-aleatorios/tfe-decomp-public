/*
 * probes/r_458330/cand.c -- candidate for PC.EXE VA 0x00458330 (5 B code / 16 B span)
 *
 * Semantics: trivial constant accessor / stub returning 0. The target epilogue is
 * `ret $4`, i.e. exactly one 4-byte stack argument, which MSVC 5.0 /O2 emits for a
 * __stdcall routine taking a single int. Region padded to 16 B by linker alignment.
 */

int __stdcall t_458330(int index)
{
    return 0;
}
