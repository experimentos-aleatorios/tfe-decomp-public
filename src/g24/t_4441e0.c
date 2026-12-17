/*
 * probes/r_4441e0/cand.c -- Clean C reconstruction of 0x004441e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004441e0..0x0044430f (295 B code / 304 B span, TU 24).
 * - Semantics: per-frame pad/action bitmask builder.
 *     1. The pad mask is discarded (forced to 0) while the game mode is
 *        0x24 or 0x25 (attract/demo modes).
 *     2. If the global status word has the 0x40000 "input locked" flag, the
 *        mask is returned untouched.
 *     3. Otherwise the cancel/accept keys are polled. When the status word
 *        has any of the 0x14042610 group set, mode 0x22 maps ESC onto the
 *        0x8 cancel bit, every other mode maps ESC onto a tentative 0x1000
 *        bit and may abort the whole frame by returning 0 when the
 *        secondary check fn_441fd0() succeeds. Without those status bits,
 *        ESC simply sets the 0x8 cancel bit.
 *     4. A fixed table of keys is then polled, each one OR-ing its own bit.
 *     5. Finally the tentative 0x1000 bit is cleared again if ESC is no
 *        longer held.
 * - Globals: g_004c64a8 = current game mode, g_004b5c58 = -> status flags.
 * - Callees: fn_4582e0(key) held-key test, fn_441fd0() mode/state check.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 295/295 code bytes, 0 differing bytes, lawcheck CLEAN.
 */

extern int g_004c64a8;
extern unsigned int *g_004b5c58;

extern int __fastcall fn_4582e0(int key);
extern int __fastcall fn_441fd0(void);

/* virtual key codes probed below */
#define KEY_CANCEL 0x1b
#define KEY_ENTER  0x0d
#define KEY_SPACE  0x20
#define KEY_KEYPAD_ENTER 0x22

/* result bits */
#define PAD_CANCEL   0x00000008u
#define PAD_SPECIAL  0x00001000u
#define PAD_CONFIRM  0x00004000u
#define PAD_START    0x00000080u
#define PAD_UP       0x00000020u
#define PAD_DOWN     0x00000400u
#define PAD_LEFT     0x00000800u
#define PAD_RIGHT    0x00000010u
#define PAD_SELECT   0x00000040u

/* bits of the global status word */
#define STATUS_INPUT_LOCK   0x00040000u
#define STATUS_ACTION_GROUP 0x14042610u

/* game modes */
#define MODE_DEMO_A    0x24
#define MODE_DEMO_B    0x25
#define MODE_INGAME    0x22

int __fastcall t_4441e0(int bits)
{
    unsigned int flags;

    if (g_004c64a8 == MODE_DEMO_A || g_004c64a8 == MODE_DEMO_B)
        bits = 0;

    flags = *g_004b5c58;
    if (flags & STATUS_INPUT_LOCK)
        return bits;

    if (flags & STATUS_ACTION_GROUP) {
        if (g_004c64a8 == MODE_INGAME) {
            if (fn_4582e0(KEY_CANCEL))
                bits |= PAD_CANCEL;
        } else {
            if (fn_4582e0(KEY_CANCEL))
                bits |= PAD_SPECIAL;
            if (fn_441fd0())
                return 0;
        }
    } else {
        if (fn_4582e0(KEY_CANCEL))
            bits |= PAD_CANCEL;
    }

    if (fn_4582e0(KEY_ENTER))
        bits |= PAD_CONFIRM;
    if (fn_4582e0(KEY_SPACE))
        bits |= PAD_CONFIRM;
    if (fn_4582e0(0x25))
        bits |= PAD_START;
    if (fn_4582e0(0x27))
        bits |= PAD_UP;
    if (fn_4582e0(0x21))
        bits |= PAD_DOWN;
    if (fn_4582e0(KEY_KEYPAD_ENTER))
        bits |= PAD_LEFT;
    if (fn_4582e0(0x26))
        bits |= PAD_RIGHT;
    if (fn_4582e0(0x28))
        bits |= PAD_SELECT;

    if (bits & PAD_SPECIAL) {
        if (!fn_4582e0(KEY_CANCEL))
            bits &= ~PAD_SPECIAL;
    }

    return bits;
}
