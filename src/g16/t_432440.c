/* PORT NOTES:
 * Target: PC.EXE VA 0x00432440..0x00432530 (230 B code / 240 B span, TU 16 GAME).
 * MSVC 5.0 SP3 (/nologo /Gr /O2 /c).
 * Entity state transition dispatcher (redeemed cleanly from HELD_BACK.md).
 */
typedef struct Ent {
    unsigned char pad0[0x1C];
    int field_1C;
    unsigned char pad20[0x274];
    unsigned int flags_294;
    unsigned char pad298[0x6C];
    unsigned char state_304;
    unsigned char state_305;
    unsigned char field_306;
    unsigned char pad307[1];
    unsigned char field_308;
    unsigned char field_309;
} Ent;

extern int __fastcall fn_4323e0(Ent *ent, int mode);

void __fastcall t_432440(Ent *ent, unsigned int param)
{
    unsigned int flags;
    unsigned int f100;

    flags = ent->flags_294;
    f100 = flags & 0x100;
    if (f100 == 0) {
        unsigned int cur = ent->state_304;
        if (cur == param) {
            return;
        }
    }

    if (param == 9) {
        unsigned char cur = ent->state_304;
        if (cur == 2 || cur == 3) {
            if ((flags & 0x8000u) == 0) {
                return;
            }
        }
        flags &= ~0x18u;
        ent->field_309 = 0;
        ent->flags_294 = flags;
        ent->field_308 = 0;
        ent->field_306 = 0x7f;
        ent->state_305 = 9;
        return;
    }

    if (param == 6 || param == 7) {
        if ((flags & 8) && f100 == 0) {
            return;
        }
    } else if (param == 2 || param == 3 || param == 0x22 || param == 0x23 ||
               param == 0x24 || param == 0x25 || param == 4) {
        if ((flags & 8) && f100 == 0) {
            return;
        }
        ent->field_1C = fn_4323e0(ent, 9);
        flags = ent->flags_294;
    } else {
        return;
    }

    flags &= ~0x18u;
    ent->field_309 = 0;
    ent->flags_294 = flags;
    ent->field_308 = 0;
    ent->field_306 = 0x7f;
    ent->state_305 = (unsigned char)param;
}
