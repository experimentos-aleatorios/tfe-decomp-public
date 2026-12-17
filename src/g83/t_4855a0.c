/*
 * src/game/t_4855a0.c -- Clean C reconstruction of 0x004855a0 (169 B code + 7 B align)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004855a0..0x00485650, TU 83 (GAME).
 * - Semantics: selects a message/format string by index from one of two tables,
 *   falls back to table[0] (recording the requested index), then emits it via
 *   fn_49c8f0(arg, fmt, ...).  If the format contains "%s" only the address of
 *   the argument area is forwarded; otherwise all eight argument slots are.
 * - The incoming ECX is a handle whose first field points at the message state.
 * - Fields mirror the offsets used by the original: index 0x14, args 0x18..0x34,
 *   primary table 0x70/0x74, secondary table 0x78/0x7c/0x80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct MsgState {
    char       reserved[0x14];     /* 0x00 .. 0x13 */
    int        index;              /* 0x14 */
    int        args[8];            /* 0x18 .. 0x34 */
    char       pad38[0x70 - 0x38]; /* 0x38 .. 0x6f */
    const char **primary;          /* 0x70 */
    int        primary_count;      /* 0x74 */
    const char **secondary;        /* 0x78 */
    int        secondary_first;    /* 0x7c */
    int        secondary_last;     /* 0x80 */
} MsgState;

extern void fn_49c8f0(int arg, const char *fmt, ...);

void __fastcall t_4855a0(MsgState **handle, int arg)
{
    MsgState *state = *handle;
    const char *fmt = 0;
    int index = state->index;

    if (index > 0 && index <= state->primary_count)
        fmt = state->primary[index];
    else if (state->secondary != 0 &&
             index >= state->secondary_first &&
             index <= state->secondary_last)
        fmt = state->secondary[index - state->secondary_first];

    if (fmt == 0) {
        state->args[0] = index;
        fmt = state->primary[0];
    }

    {
        char c = *fmt;
        const char *p = fmt + 1;
        int has_string_arg = 0;

        while (c) {
            if (c == '%') {
                if (*p == 's')
                    has_string_arg = 1;
                break;
            }
            c = *p++;
        }

        if (has_string_arg)
            fn_49c8f0(arg, fmt, &state->args[0]);
        else
            fn_49c8f0(arg, fmt,
                      state->args[0], state->args[1],
                      state->args[2], state->args[3],
                      state->args[4], state->args[5],
                      state->args[6], state->args[7]);
    }
}
