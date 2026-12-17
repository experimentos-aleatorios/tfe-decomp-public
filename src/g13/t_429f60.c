/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00429f60 (168 B code / 176 B span), TU 13, GAME.
 */
typedef struct T429f60Child {
    char pad00[0x248];
    unsigned int flags;
} T429f60Child;

typedef struct T429f60Obj {
    short alive;            /* +0x00 */
    char pad02[6];
    T429f60Child *child;    /* +0x08 */
    char pad0c[0x32];
    short life;             /* +0x3e */
} T429f60Obj;

extern unsigned int *g_004b5c58;
extern unsigned char *g_00a2d7cc;
extern int g_00a2d7e4;
extern unsigned int g_00a2d7e8;

extern void __fastcall fn_4359d0(void *p, unsigned int a, int b);
extern void __fastcall fn_458ac0(int a, int b);
extern void __fastcall fn_412500(short index, short param2, int flag);

void __fastcall t_429f60(T429f60Obj *s)
{
    if (s->life == 0) {
        if (*g_004b5c58 & 0x600) {
            s->alive = 0;
            *g_004b5c58 |= 0x800;
        }
        return;
    }

    if (s->child != 0 && !(s->child->flags & 0x780000)) {
        if (*g_004b5c58 & 0x600) {
            s->alive = 0;
            *g_004b5c58 |= 0x800;
        }
        return;
    }
    if (g_00a2d7e4 != 0x310) {
        unsigned char *p = g_00a2d7cc;
        g_00a2d7cc += 0x28;
        fn_4359d0(p, g_00a2d7e8 + 0x2110, 0);
        g_00a2d7e4++;
    }
    fn_458ac0(0xa0, 0xb4);
    {
        int life = s->life;
        life += 2;
        fn_412500(0x1e, (short)(life << 5), 0);
        s->life--;
    }
}
