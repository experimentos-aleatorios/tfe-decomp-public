typedef struct Actor {
    unsigned char pad_000[0x248];
    unsigned int flags;
    unsigned int flags2;
    unsigned char pad_250[0x20];
    unsigned int timer;
    unsigned char pad_274[0x20];
    unsigned int flagsA;
    unsigned char pad_298[0x2a];
    short counter;
    unsigned char pad_2c4[0x28];
    unsigned char trigger;
    unsigned char pad_2ed[6];
    unsigned char level;
    unsigned char pad_2f4[0x11];
    unsigned char mode1;
    unsigned char mode2;
    unsigned char pad_307;
    unsigned char mode8;
    unsigned char mode9;
} Actor;

extern int g_00a69288;
extern short g_00a366d0;
extern short g_00a366d2;
extern unsigned char g_00a366d4;
extern unsigned char g_00a366d5;
extern short g_00a37cd2;

extern void __fastcall fn_409ca0(Actor *actor, int anim);
extern void __fastcall fn_40cf80(int a, int b);
extern void __fastcall fn_41ae10(int a);
extern void __fastcall fn_424b60(int a, int b, int c, int d);
extern void __fastcall fn_42f560(Actor *actor, int a, int b);
extern int __fastcall fn_42f7e0(Actor *actor);
extern void __fastcall fn_430580(Actor *actor);
extern void __fastcall fn_4305e0(Actor *actor, int d);
extern int __fastcall fn_448a30(int a);

int __fastcall t_4098b0(Actor *actor)
{
    unsigned int flags;
    int anim;

    flags = actor->flags;
    if (flags & 0x780000U) {
        if (flags & 1U)
            g_00a69288 = 0;
        return 0;
    }

    if (flags & 1U) {
        if (actor->trigger != 0 || (flags & 0x20U)) {
            if (g_00a366d0 != 0) {
                fn_4305e0(actor, (int)g_00a366d0);
                fn_41ae10(0);
                fn_424b60(0, 0x29, 0, (int)actor->level + 1);
                g_00a366d0 = 0;
                g_00a366d2 = 0;
                fn_430580(actor);
                anim = 0x1d;
                fn_409ca0(actor, anim);
                actor->mode2 = (unsigned char)anim;
                actor->mode1 = (unsigned char)anim;
                actor->flags2 |= 0x1000U;
                if (actor->counter > 0) {
                } else {
                    actor->counter = 0;
                    fn_42f560(actor, 0x12, 0x100000);
                }
            } else if (g_00a366d2 != 0) {
                fn_424b60(0, 0x29, 0, (int)actor->level + 1);
                anim = 0x1c;
                fn_409ca0(actor, anim);
                actor->mode2 = (unsigned char)anim;
                actor->mode1 = (unsigned char)anim;
                if (actor->flags & 1U)
                    g_00a366d2 = 0;
            } else {
                unsigned char mode;

                mode = actor->mode9;
                if ((mode == 0 || mode == 0x7f) && g_00a69288 == 0 && fn_448a30(0)) {
                    actor->mode1 = 1;
                    actor->flagsA &= ~8U;
                    actor->mode2 = 0x7f;
                    actor->mode9 = 0;
                    actor->mode8 = 0;
                    g_00a366d5 = 1;
                    fn_40cf80((int)actor, (int)g_00a37cd2 - 1);
                } else {
                    mode = actor->mode9;
                    if (mode != 0x38 && mode != 0x39 && actor->mode1 != 4 && !fn_42f7e0(actor)) {
                        anim = 0x1b;
                        fn_409ca0(actor, anim);
                        actor->mode2 = (unsigned char)anim;
                        actor->mode1 = (unsigned char)anim;
                        if (actor->flags & 1U) {
                            if (g_00a69288 != 0)
                                actor->flagsA &= ~8U;
                        }
                        if (g_00a366d4 != 0)
                            actor->flags2 |= 0x1000U;
                        else
                            actor->timer = 0x190;
                    }
                }
            }
        }
    }

    if (actor->flags & 1U)
        g_00a69288 = 0;
    return 0;
}
