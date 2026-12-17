/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0045e770 (TU 27, GAME).
 * __fastcall(ecx=self). Returns self or 0.
 */
typedef struct Obj45e770 {
    unsigned char pad0[0x10];
    unsigned int field10;
    unsigned char pad14[0x0C];
    int field20;
} Obj45e770;

extern int g_00a866c4;
extern int g_00a89300;
extern char g_004b6aa8;

extern int __cdecl fn_45b2b0(int a1, int a2);
extern Obj45e770 *__fastcall fn_4635d0(Obj45e770 *self);

Obj45e770 *__fastcall t_45e770(Obj45e770 *self)
{
    unsigned int type;
    Obj45e770 *ret;

    if (self == 0) {
        return 0;
    }

    type = self->field10;
    if (type > 8) {
        return 0;
    }

    if (self->field20 == 0) {
        if (g_00a866c4 != 0 && type == 1) {
            fn_45b2b0(8, (int)&g_004b6aa8);
            return 0;
        }
        ret = fn_4635d0(self);
        goto merge;
    }
    /* ret intentionally uninitialized: target leaves eax as-is in this path */
merge:
    self->field20++;
    g_00a89300++;
    return ret;
}
