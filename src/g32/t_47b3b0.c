typedef struct Obj { unsigned char pad[0x20]; unsigned int flags; } Obj;
extern int (__fastcall *g_007bce50)(Obj *ecx, Obj *edx, Obj *a4, unsigned int bit, void *a1, void *a2);
int __fastcall t_47b3b0(void *a1, void *a2, Obj *a3, Obj *a4)
{
    unsigned int a3f;
    int bit;
    a3f = a3->flags;
    if (a4->flags & a3f)
        return 0;
    bit = 1;
    do {
        unsigned int a4f;
        a3f = a3->flags;
        a4f = a4->flags;
        if (bit & (a4f ^ a3f)) {
            if (a3f & bit)
                g_007bce50(a3, a3, a4, bit, a1, a2);
            else
                g_007bce50(a4, a3, a4, bit, a1, a2);
        }
        bit <<= 1;
    } while (bit <= 8);
    return 1;
}
