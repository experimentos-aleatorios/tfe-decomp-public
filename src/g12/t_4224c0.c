/* PORT NOTES: r_4224c0 -- state-machine step for a Node.
   Tail uses an if/else so the "cold" arm is laid out after the shared
   epilogue; the arm re-reads the parent flag and rejoins the send path. */
typedef struct Node Node;
struct Node {
    unsigned char pad0[0x18];
    Node *parent18;
    unsigned char pad1c[0x2c - 0x1c];
    unsigned char *name2c;
    unsigned char pad30[0x24c - 0x30];
    unsigned int flags24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned char flag294;
    unsigned char pad295[0x2e8 - 0x295];
    unsigned short state2e8;
    unsigned char pad2ea[0x309 - 0x2ea];
    unsigned char flag309;
};

extern short g_004b3378[];

typedef struct Res { unsigned char pad0[6]; unsigned short field6; } Res;

extern unsigned char __fastcall fn_4212c0(Node *p, int v);
extern int __fastcall fn_421420(Node *p, int v);
extern int __fastcall fn_420510(Node *p);
extern void __fastcall fn_420cf0(Node *p);
extern int __fastcall fn_421790(Node *p);
extern int __fastcall fn_421900(Node *p, unsigned char arg);
extern void __fastcall fn_4210b0(Node *p, unsigned char arg);
extern int __fastcall fn_4213d0(Node *p);
extern int __fastcall fn_4201e0(int a);
extern void __fastcall fn_4206f0(Node *p);
extern int __fastcall fn_420ee0(Node *p, int v);
extern Res *__fastcall fn_409e00(Node *p, int c, int arg);
extern int __fastcall fn_421820(Node *p);
extern int __fastcall fn_4204e0(Node *p);
extern void __fastcall fn_420880(Node *p, short *table, short count);

void __fastcall t_4224c0(Node *p, int v)
{
    unsigned char first;
    short list[4];
    short n;
    int i;

    first = fn_4212c0(p, v);
    if (fn_421420(p, v))
        return;

    if (p->state2e8 & 0x800) {
        if (!(p->flag294 & 0x10)) {
            if (p->flag309 == 0) {
                if (fn_420510(p)) {
                    if (p->flags24c & 0x80000) {
                        if (fn_421790(p)) {
                            fn_420cf0(p);
                            return;
                        }
                    }
                }
                if (v > 250)
                    return;
                if (fn_421900(p, 0))
                    return;
            } else {
                return;
            }
        }
    }

    p->state2e8 |= 0x800;

    if (p->state2e8 & 0x100) {
        if (!(p->flags24c & 0x100))
            fn_4210b0(p, 1);
        else
            fn_420cf0(p);
        p->state2e8 = (p->state2e8 & 0xFEFF) | 0x200;
        return;
    }

    if (p->state2e8 & 0x200) {
        if (!(p->flags24c & 0x100))
            fn_4210b0(p, 1);
        else
            fn_420cf0(p);
        p->state2e8 = (p->state2e8 & 0xFDFF) | 0x400;
        return;
    }

    if (p->state2e8 & 0x400) {
        if (!(p->flags24c & 0x100))
            fn_4210b0(p, 1);
        else
            fn_420cf0(p);
        fn_4210b0(p, 1);
        p->state2e8 &= 0xFBFF;
        return;
    }

    n = 0;
    for (i = 0; i < 4; i++) {
        Res *r;
        r = fn_409e00(p, (unsigned char)p->name2c[g_004b3378[i]], 0);
        if (r) {
            if (v > 250) {
                if ((int)r->field6 > v) {
                    list[n] = g_004b3378[i];
                    n++;
                }
            } else {
                list[n] = g_004b3378[i];
                n++;
            }
        }
    }

    if (n == 0) {
        int q;
        q = (first & 0xFF) / fn_4213d0(p);
        if (fn_4201e0(0xff) > q) {
            fn_4206f0(p);
            return;
        }
        if (fn_420ee0(p, v)) {
            p->state2e8 |= 0x100;
        }
        return;
    }

    if (p->state2e8 & 0x20) {
        if (fn_421820(p))
            goto send;
        if (fn_421900(p, 0))
            return;
        fn_4210b0(p, 0);
        return;
    }

    if ((!(p->state2e8 & 0x1F) && !(p->state2e8 & 0x80)) ||
        ((p->state2e8 & 0x1F) && !(p->parent18->state2e8 & 0x20))) {
        if (fn_4204e0(p)) {
            fn_4210b0(p, 1);
            return;
        }
        if (fn_421900(p, 0))
            return;
    } else if ((p->state2e8 & 0x1F) && (p->parent18->state2e8 & 0x20)) {
        if (fn_4204e0(p)) {
            fn_4210b0(p, 1);
            return;
        }
    } else {
        return;
    }
send:
    fn_420880(p, list, n);
    return;
}
