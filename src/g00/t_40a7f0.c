/*
 * probes/r_40a7f0/cand.c -- Clean C reconstruction of 0x0040a7f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a7f0 (258 B code / 272 B span, TU 0, GAME).
 * - Semantics: Decides whether the actor's pending action/anim state must be
 *   released, then clears the input-related fields of the actor.
 *   Returns 1 when the state was handled, 0 when a global input flag forbids it.
 * - Globals: g_00a5c7b4 (byte mode flags), g_004c6560 (player object),
 *   g_004b5c58 (input/state block).
 * - Callee: fn_40bb70 (fastcall, ecx = actor).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Actor {
    unsigned char pad0[0x218];
    unsigned short w218;
    unsigned short w21a;
    unsigned short w21c;
    unsigned char pad21e[0x24c - 0x21e];
    unsigned int f24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned int dw294;
    unsigned char pad298[0x302 - 0x298];
    unsigned char b302;
    unsigned char b303;
    unsigned char b304;
    unsigned char b305;
    unsigned char b306;
    unsigned char pad307[1];
    unsigned char b308;
    unsigned char b309;
    unsigned char b30a;
} Actor;

typedef struct Player {
    unsigned char pad0[0x248];
    unsigned char f248;
    unsigned char pad249[0x294 - 0x249];
    unsigned int dw294;
    unsigned char pad298[0x2ec - 0x298];
    unsigned char b2ec;
    unsigned char pad2ed[0x304 - 0x2ed];
    unsigned char b304;
} Player;

typedef struct InputState {
    unsigned int flags;
} InputState;

extern unsigned char g_00a5c7b4;
extern Player *g_004c6560;
extern InputState *g_004b5c58;
extern void __fastcall fn_40bb70(Actor *actor);

unsigned char __fastcall t_40a7f0(Actor *actor)
{
    unsigned int field294;

    if (!(actor->f24c & 0x20000)) {
        if (g_00a5c7b4 & 0x54) {
            Player *player = g_004c6560;
            if (player->b304 == 0x38) {
                goto handle;
            }
            if (player->b304 == 0x39) {
                goto handle;
            }
            if (player->dw294 & 0x1000) {
                goto handle;
            }
            if (player->f248 & 0x20) {
                goto handle;
            }
            if (player->b2ec == 0) {
                goto release;
            }
        }

handle:
        if (g_004b5c58->flags & 0x2600) {
            actor->w218 = 0;
            actor->w21a = 0;
            actor->w21c = 0;
            if (actor->b30a != 0) {
                fn_40bb70(actor);
            }
            actor->b302 = 0;
            actor->b309 = 0;
            if (g_004b5c58->flags & 0x200) {
                goto done;
            }
            actor->b305 = 0;
            return 1;
        }
        return 0;
    }

release:
    if (actor->b30a != 0) {
        fn_40bb70(actor);
    }
    if (actor->b304 != 0) {
        actor->b306 = 0x7f;
    } else {
        actor->b306 = 0;
    }
    field294 = actor->dw294;
    actor->b305 = 0;
    field294 &= ~8u;
    actor->b308 = 0;
    actor->b309 = 0;
    actor->b303 = 0;
    actor->b302 = 0;
    actor->dw294 = field294;

done:
    return 1;
}
