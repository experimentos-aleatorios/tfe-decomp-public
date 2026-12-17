/*
 * probes/r_4322a0/cand.c
 */
typedef struct Obj {
    char pad0[0x18];
    struct Obj *field18;
    char pad1c[0x248 - 0x1c];
    unsigned int flags248;
    char pad24c[0x294 - 0x24c];
    unsigned char byte294;
} Obj;

extern int g_00a37210;
extern int __fastcall fn_42f060(Obj *a, Obj *b);

void __fastcall t_4322a0(Obj *self, Obj *target, int msg)
{
    Obj *cur;

    if (msg == 4) { self->field18 = 0; g_00a37210 = 2; return; }
    if (msg == 8) { g_00a37210 = msg; self->field18 = target; }
    if (msg == 1) {
        cur = self->field18;
        if (cur == 0 || target == 0) { g_00a37210 = 1; self->field18 = target; }
        else if (g_00a37210 == 1) {
            if (cur->flags248 & 0x12080000) { g_00a37210 = 1; self->field18 = target; }
            else { int a = fn_42f060(target, self); int b = fn_42f060(self->field18, self); if (a < b) { g_00a37210 = 1; self->field18 = target; } }
        } else { g_00a37210 = 1; self->field18 = target; }
    }
    if (msg == 2) {
        cur = self->field18;
        if (cur == 0 || target == 0) { g_00a37210 = 2; self->field18 = target; }
        else if (g_00a37210 != 1) { g_00a37210 = 2; self->field18 = target; }
        else if (target == cur) { g_00a37210 = 2; return; }
        else if (cur->flags248 & 0x12080000) { if (cur->byte294 & 0x10) { self->field18 = 0; g_00a37210 = 2; return; } }
        else { int a = fn_42f060(target, self); int b = fn_42f060(self->field18, self); if (a < b) { g_00a37210 = 2; self->field18 = target; } }
    }
}
