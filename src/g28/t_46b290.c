/*
 * src/.../t_46b290.c -- Clean C reconstruction of PC.EXE 0x0046b290
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b290 (196 B of code, 208 B span incl. tail nops).
 * - Signature: Sound *__fastcall t_46b290(char *name, int param)  (fastcall:
 *   ecx = name, edx = param). Returns the loaded sound, or NULL.
 * - Semantics:
 *     * When g_00a89300 is set, initialises the sound subsystem through
 *       fn_45b2b0(8, g_004b7eb4, "LS_LoadSound"); a zero result aborts with
 *       NULL. When g_00a89300 is clear the init step is skipped entirely
 *       (the original still checks the flag's "1" value afterwards).
 *     * A NULL name also aborts with NULL.
 *     * The name is copied into a 256-byte stack buffer, fn_471180(buf, "WAV")
 *       stamps the extension, and fn_47bf60(buf) loads the sample.
 *     * The incoming param is stored at sound+0x44 unconditionally. If the
 *       load produced a sound and param differs from the sentinel
 *       g_004b6ae0, fn_46b930(sound, param) runs, sound+0x38 is cleared,
 *       sound+0x00 is snapshotted into sound+0x34 and g_00a86734 is bumped.
 * - Globals: g_00a89300 (sound init flag), g_004b6ae0 (sentinel param),
 *   g_00a86734 (load counter).
 * - Data: g_004b7eb0 = "WAV", g_004b7eb4 (library name), g_004b7ee8 =
 *   "LS_LoadSound" (referenced by address so .data stays byte-identical).
 * - Callees: fn_45b2b0, fn_471180, fn_47bf60, fn_46b930.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 196/196 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 * - Porting note: the name copy must be spelled as a single strcpy() call;
 *   an explicit strlen()+memcpy() pair makes MSVC 5.0 pick a different
 *   register allocation for the inline expansion and breaks the byte match.
 */

typedef struct Sound {
    int field_00;       /* +0x00 source handle, snapshotted into +0x34 */
    char pad_04[0x30];
    int field_34;       /* +0x34 */
    int field_38;       /* +0x38, cleared on a fresh load */
    char pad_3c[8];
    int field_44;       /* +0x44 caller-supplied parameter */
} Sound;

extern int g_00a89300;
extern int g_004b6ae0;
extern int g_00a86734;
extern const char g_004b7eb0[]; /* "WAV" */
extern const char g_004b7eb4[];
extern const char g_004b7ee8[]; /* "LS_LoadSound" */

extern int __cdecl fn_45b2b0(int a, const char *b, const char *c);
extern void __fastcall fn_471180(char *buf, const char *ext);
extern Sound *__fastcall fn_47bf60(char *buf);
extern void __fastcall fn_46b930(Sound *s, int param);

char *__cdecl strcpy(char *dst, const char *src);

Sound *__fastcall t_46b290(char *name, int param)
{
    char buf[256];
    Sound *s;
    int ok;

    if (g_00a89300) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7ee8);
    } else {
        ok = 1;
    }
    if (ok == 0) {
        return 0;
    }

    if (name == 0) {
        return 0;
    }

    strcpy(buf, name);

    fn_471180(buf, g_004b7eb0);
    s = fn_47bf60(buf);
    s->field_44 = param;
    if (s != 0 && param != g_004b6ae0) {
        fn_46b930(s, param);
        s->field_38 = 0;
        s->field_34 = s->field_00;
        g_00a86734++;
    }
    return s;
}
