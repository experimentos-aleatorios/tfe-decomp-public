/*
 * probes/r_41e6e0/cand.c  -- PORT NOTES
 * 5-block CFG: flag test, common call gate, "live" branch, restore branch.
 * live is a 16-bit flag (target compares bp,bx); zero is an int kept in ebx.
 */
typedef struct Object {
    char pad000[0x200];
    int pos0;                   /* 0x200 */
    char pad204[4];
    int pos2;                   /* 0x208 */
    char pad20C[0xC];
    short screenX;              /* 0x218 */
    short screenY;              /* 0x21A */
    short screenZ;              /* 0x21C */
    char pad21E[0x2A];
    int drawFlags;              /* 0x248 */
    int stateFlags;             /* 0x24C */
    char pad250[0x44];
    int controlFlags;           /* 0x294 */
    char pad298[4];
    short savedX;               /* 0x29C */
    short savedZ;               /* 0x29E */
    char pad2A0[8];
    short range5;               /* 0x2A8 */
    char pad2AA[0xC];
    short deltaDist;            /* 0x2B6 */
    short deltaPad;             /* 0x2B8 */
    char pad2BA[6];
    short baseDist;             /* 0x2C0 */
    char pad2C2[0x2F];
    unsigned char state;        /* 0x2F1 */
    unsigned char level;        /* 0x2F2 */
    char pad2F3[0x12];
    unsigned char phase;        /* 0x305 */
    char pad306[3];
    unsigned char model;        /* 0x309 */
} Object;

typedef struct Group {
    unsigned char flags;        /* 0x00 */
    char pad01[5];
    short axis;                 /* 0x06 */
} Group;

extern int g_00a69288;
extern int __fastcall fn_41e620(Object *self, Group *group);
extern int __fastcall fn_448a30(int index);
extern void __fastcall fn_409ca0(Object *self, int mode);

void __fastcall t_41e6e0(Object *self, Group *group)
{
    int zero;
    short live;

    zero = 0;

    if (group->flags & 1) {
        live = 1;
    } else {
        live = 0;
        if (self->state & 3) {
            g_00a69288 = 1;
            self->state = 0;
            self->phase = 0x1a;
            self->controlFlags &= ~8;
            return;
        }
    }

    if (fn_41e620(self, group) == 0) return;
    if (self->level < 2) return;

    if (live) {
        if (self->state != 0) return;
        if (self->phase == 0x1a) return;
        {
            unsigned char model = self->model;
            if (model == 0x35) return;
            if (model == 0x37) return;
            if (model == 0x34) return;
            if (model == 0x36) return;
        }
        if (fn_448a30(0x13) == 0) return;

        g_00a69288 = zero;
        self->savedX = (short)(self->pos0 >> 8);
        self->savedZ = (short)(self->pos2 >> 8);
        self->screenX = (short)zero;
        self->screenZ = (short)zero;
        self->screenY = (short)zero;
        self->state = 1;
        fn_409ca0(self, 0x17);
        self->stateFlags |= 0x1000;
        if (self->state & 3) {
            self->controlFlags &= ~0x1800;
            self->drawFlags &= ~0x20;
            self->screenY = (short)zero;
            self->deltaDist = (short)(group->axis - self->baseDist);
            self->deltaPad = (short)zero;
            self->range5 = (short)(group->axis - 5);
        }
    } else {
        if (self->state & 3) {
            self->pos0 = (int)self->savedX << 8;
            self->pos2 = (int)self->savedZ << 8;
            self->screenX = (short)zero;
            self->screenZ = (short)zero;
            self->screenY = (short)zero;
        }
    }
}
