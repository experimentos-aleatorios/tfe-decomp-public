/* PORT NOTES:
 * Target: PC.EXE VA 0x0040ba10..0x0040bb70 (TU 0, GAME).
 * Semantics: Per-tick node update: computes a pending flag from node state
 *   and globals, iterates 48 slot entries copying saved position words and
 *   clearing a flag bit, dispatches fn_4338e0 on field_68/6c based on
 *   field_2f2, stores arg2/arg3 into indexed arrays, and sets field_270
 *   from flags/threshold checks.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Flags {
    unsigned int reserved0 : 6;
    unsigned int pending : 1;
    unsigned int done : 1;
    unsigned int reserved1 : 24;
} Flags;

typedef struct SlotNode {
    unsigned char pad0[0x40];
    short field_40;
    short field_42;
    short field_44;
    unsigned char pad46[2];
    short field_48;
    short field_4a;
    short field_4c;
} SlotNode;

typedef struct SlotFlag {
    __int16 reserved0 : 5;
    __int16 active : 1;
    __int16 reserved1 : 10;
} SlotFlag;

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;                  /* 0x18 */
    unsigned char pad1c[0x4];           /* 0x1c */
    struct Node *field_20;              /* 0x20 */
    unsigned int field_24;              /* 0x24 */
    unsigned char pad28[0x8];            /* 0x28 */
    SlotNode *slots[0x30];              /* 0x30 */
    unsigned char f0[0x114];            /* 0xf0 */
    int field_204;                      /* 0x204 */
    unsigned char pad208[0x40];         /* 0x208 */
    unsigned char field_248;            /* 0x248 */
    unsigned char pad249[0x77];         /* 0x249..0x2bf */
    short field_2c0;                    /* 0x2c0 */
    unsigned char pad2c2[0x30];         /* 0x2c2 */
    unsigned char field_2f2;            /* 0x2f2 */
    unsigned char pad2f3[0x12];         /* 0x2f3 */
    unsigned char field_305;            /* 0x305 */
    unsigned char pad306[0x4];          /* 0x306 */
    unsigned char field_30a;            /* 0x30a */
} Node;

extern short g_00a68fc2;
extern int g_004c63c8;
extern void __fastcall fn_4338e0(Flags *f, Node *n, int on, int clr, int test);

void __fastcall t_40ba10(Node *n, void *arg2, int arg3)
{
    int pending;
    unsigned char al;
    unsigned char *flagp;
    SlotNode **slotp;
    int i;
    Node *dispatch;
    unsigned int v;

    pending = 0;
    al = n->field_30a;
    if (al != 0) {
        short g = g_00a68fc2;
        if (g != 1 && al != 0x35 && g != 0) {
            goto set_pending;
        }
    }
    if (g_004c63c8) {
        if (n->field_248 & 1) {
            goto set_pending;
        }
    }
    if (n->field_248 & 1) {
        goto after_pending;
    }
set_pending:
    pending = 1;
after_pending:

    flagp = n->f0;
    slotp = n->slots;
    i = 0x30;
    while (i-- > 0) {
        SlotNode *s = *slotp;
        if (s && s != (SlotNode *)n->field_20 && (*flagp & 0x20) && pending) {
            s->field_48 = s->field_40;
            s->field_4a = s->field_42;
            s->field_4c = s->field_44;
        }
        ((SlotFlag *)flagp)->active = 0;
        slotp++;
        flagp += 2;
    }

    if (n->field_2f2 == 7 || n->field_2f2 == 8) {
        fn_4338e0((Flags *)n, *(Node **)((unsigned char *)n + 0x68), 0x20, 0, 0);
    } else {
        fn_4338e0((Flags *)n, *(Node **)((unsigned char *)n + 0x6c), 0x20, 0, 0);
    }

    *(void **)((unsigned char *)n + arg3 * 4 + 0x24) = arg2;

    v = *(unsigned int *)((unsigned char *)n + 0x334);
    *(unsigned int *)((unsigned char *)n + 0x32c) = v;
    *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x324) = v;
    v = *(unsigned int *)((unsigned char *)n + 0x32c);
    *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x32c) = v;
    v = *(unsigned int *)((unsigned char *)n + 0x32c);
    *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x334) = v;

    if (n->field_248 & 1) {
        if (g_00a68fc2 != 0 && n->field_2c0 > 0x32) {
            *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x270) = 100;
        } else {
            *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x270) = 200;
        }
    } else {
        *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x270) = 400;
    }

    *(unsigned short *)((unsigned char *)n + arg3 * 2 + 0x290) = 0;
    *(unsigned int *)((unsigned char *)n + arg3 * 4 + 0x294) =
        *(unsigned int *)((unsigned char *)arg2 + 8);
}
