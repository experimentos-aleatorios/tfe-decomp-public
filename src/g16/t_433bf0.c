/*
 * src/game/t_433bf0.c -- Clean C reconstruction of 0x00433bf0 (15 B + 1 B align)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00433bf0..0x00433bff (TU 16), __fastcall receiver in ECX.
 * - Semantics: returns the `alt` field when it is non-NULL; otherwise returns
 *   the `head` field. The original compiler emits a test of `tail` on the
 *   fallback path even though both outcomes load `head`, so the two-way
 *   fallback is spelled out here to reproduce that instruction sequence.
 * - Struct: pointer at +0x00 (head), padding at +0x04, pointer at +0x08 (alt),
 *   pointer at +0x0c (tail). No globals, calls or imports are referenced.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B object, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Node {
    struct Node *head;
    int reserved;
    struct Node *alt;
    struct Node *tail;
} Node;

void *__fastcall t_433bf0(Node *this)
{
    if (this->alt != 0)
        return this->alt;
    if (this->tail != 0)
        return this->head;
    return this->head;
}
