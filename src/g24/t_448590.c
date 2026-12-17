typedef struct Node {
    struct Node* pad0;
    struct Node* next;
    unsigned char pad08[4];
    struct Node* child;
    unsigned char pad10[0x30];
    unsigned short f40;
    unsigned short f42;
    unsigned short f44;
    unsigned char pad46;
    unsigned char f47;
} Node;

void __fastcall t_448590(Node* arg)
{
    Node* cur;
    Node* stack[16];
    int depth;
    int z;
    Node** sp;
    unsigned char mask;

    depth = 0;
    cur = arg->next;
    z = 0;
    if (cur == (Node*)z) {
        return;
    }

    do {
        mask = 0xFE;
        if (depth != z) {
            depth--;
            cur = stack[depth];
        }
        sp = &stack[depth];
        do {
            cur->f47 &= mask;
            cur->f44 = 0;
            cur->f42 = 0;
            cur->f40 = 0;
            if (cur->child != (Node*)z) {
                *sp = cur->child;
                depth++;
                sp++;
            }
            cur = cur->next;
        } while (cur != (Node*)z);
    } while (depth != z);
}