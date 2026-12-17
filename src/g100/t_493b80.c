/*
 * probes/r_493b80/READABLE.c -- Clean C reconstruction of 0x00493b80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493b80..0x00493c27 (GAME / TU 100, 167 B code / 176 B span).
 * - Semantics: Emits a fixed tag header into the stream object -- 0xEE, 0x0E, the literal
 *   bytes "Adobe", 0x64 and two zero bytes -- then emits one mode byte selected by
 *   this->field_38: 3 -> 1, 5 -> 2, any other value -> 0.
 * - Inputs:  ECX = stream/tag object (kept in ESI across the __fastcall calls, whose
 *   second argument travels in EDX).
 * - Outputs: side effects only, through fn_493a40 / fn_493a60 / fn_493a00; returns void.
 * - Layout:  the tag values are written in emission order; the trailing switch is the only
 *   control flow (MSVC builds it as the sub $3 / sub $2 compare chain).
 * - Verification: RESULT: PASS, differing=0 (176 B span, 13 relocs), lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct TagStream {
    char pad0[0x38];
    int field_38; /* tag mode selector: 3 or 5 select an explicit mode, others select 0 */
} TagStream;      /* sizeof == 0x3c */

extern void __fastcall fn_493a40(TagStream *stream, int value);
extern void __fastcall fn_493a60(TagStream *stream, int value);
extern void __fastcall fn_493a00(TagStream *stream, int value);

void __fastcall t_493b80(TagStream *stream)
{
    fn_493a40(stream, 0xee);
    fn_493a60(stream, 0x0e);

    fn_493a00(stream, 'A');
    fn_493a00(stream, 'd');
    fn_493a00(stream, 'o');
    fn_493a00(stream, 'b');
    fn_493a00(stream, 'e');

    fn_493a60(stream, 0x64);
    fn_493a60(stream, 0);
    fn_493a60(stream, 0);

    switch (stream->field_38) {
    case 3:
        fn_493a00(stream, 1);
        break;
    case 5:
        fn_493a00(stream, 2);
        break;
    default:
        fn_493a00(stream, 0);
        break;
    }
}
