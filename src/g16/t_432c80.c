/*
 * probes/r_432c80/READABLE.c -- Clean C reconstruction of 0x00432c80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00432c80..0x00432d70 (230 B code, TU 16).
 * - Semantics: Target validation/update helper. Returns early if entity flags
 *   have 0x780000 set, fn_42f870 is true, or type2 is '+'. If fn_42f7e0(self)
 *   is true, calls fn_432d70(self, self->target). Validates current target:
 *   if distance from fn_42f060 exceeds g_00a371d0, or target flags have
 *   0x12000000, clears target and sets g_00a37210 = 2. If target exists and
 *   fn_42f7e0(target) is true, returns. Finally, for specific type bytes
 *   (0/./</=/8/9/>/?/:/;/A-P/R/S) calls fn_432d70.
 * - Globals: g_00a371d0 (distance threshold), g_00a37210 (state flag).
 * - Callees: fn_42f870, fn_42f7e0, fn_42f060, fn_432d70.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 230/230 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity {
    char pad0[0x18];
    struct Entity *target;      /* +0x18 */
    char pad1c[0x248 - 0x1c];
    unsigned int flags;         /* +0x248 */
    char pad24c[0x309 - 0x24c];
    unsigned char type;         /* +0x309 */
    unsigned char type2;        /* +0x30a */
} Entity;

extern int g_00a371d0;
extern int g_00a37210;

extern int __fastcall fn_42f870(Entity *self);
extern int __fastcall fn_42f7e0(Entity *self);
extern int __fastcall fn_42f060(Entity *self, Entity *target);
extern void __fastcall fn_432d70(Entity *self, Entity *target);

void __fastcall t_432c80(Entity *self)
{
    Entity *tgt;
    unsigned char c;

    if (self->flags & 0x780000)
        return;
    if (fn_42f870(self))
        return;
    if (self->type2 == '+')
        return;

    if (fn_42f7e0(self))
        fn_432d70(self, self->target);

    tgt = self->target;
    if (tgt != 0) {
        int dist;

        dist = fn_42f060(self, tgt);
        if (dist > g_00a371d0) {
            self->target = 0;
            g_00a37210 = 2;
        }

        tgt = self->target;
        if (tgt != 0) {
            if (tgt->flags & 0x12000000) {
                self->target = 0;
                g_00a37210 = 2;
            }
        }
    }

    tgt = self->target;
    if (tgt != 0) {
        if (fn_42f7e0(tgt))
            return;
    }

    c = self->type;
    if (c == '0' || c == '.' || c == '<' || c == '=' ||
        c == '8' || c == '9' || c == '>' || c == '?' ||
        c == ':' || c == ';' || (c >= 'A' && c <= 'P') ||
        c == 'R' || c == 'S') {
        fn_432d70(self, self->target);
    }
}
