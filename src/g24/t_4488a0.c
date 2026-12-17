/* PORT NOTES */
typedef struct Node {
    struct Node *f0;
    struct Node *next;
    char pad8[4];
    struct Node *child;
    char pad10[0x36];
    unsigned char id;
} Node;

typedef struct Table { Node **entries; } Table;
typedef struct Obj { char pad0[8]; Table *table; } Obj;
typedef struct Arg { Obj *obj; Node *cur; } Arg;

void __fastcall t_4488a0(Arg *arg)
{
    Node *cur;
    Obj *obj;
    Table *tbl;
    Node *stk[16];
    int sp;
    int i;

    cur = arg->cur;
    obj = arg->obj;
    sp = 0;

    if (obj != 0) {
        tbl = obj->table;
        if (tbl != 0) {
            if (tbl->entries != 0) {
                i = 0;
                do {
                    tbl->entries[i] = 0;
                    i = i + 1;
                } while (i < 48);

                for (;;) {
                    if (sp != 0) {
                        cur = stk[sp - 1];
                        sp = sp - 1;
                    }
                    for (;;) {
                        if (cur->id != 0) {
                            tbl->entries[cur->id - 1] = cur;
                        }
                        if (cur->child != 0) {
                            stk[sp] = cur->child;
                            sp = sp + 1;
                        }
                        cur = cur->next;
                        if (cur == 0) {
                            break;
                        }
                    }
                    if (sp == 0) {
                        break;
                    }
                }
            }
        }
    }
}
