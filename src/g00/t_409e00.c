/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409e00 (124 B code / 128 B span)
 * - __fastcall: ecx=obj, edx=param2, 3rd arg on stack (ret $0x4).
 * - Calls fn_409d60(__fastcall, ecx=param2/kind, edx=mode).
 * - g_00a68fc2 is a short (movsx). g_004c63c8 cleared to 0 before dispatch.
 */
typedef struct Entity409e00 {
    unsigned char pad000[0x2f2];
    unsigned char kind2f2;
    unsigned char pad2f3[0x30a - 0x2f3];
    unsigned char flag30a;
} Entity409e00;

typedef struct Obj409d60 {
    unsigned char kind;
    unsigned char pad[7];
    unsigned int flags;
} Obj409d60;

extern short g_00a68fc2;
extern int g_004c63c8;
extern Obj409d60 *__fastcall fn_409d60(int kind, int mode);

int __fastcall t_409e00(Entity409e00 *obj, int param2, int arg3)
{
    int mode;
    int v;

    mode = 0;
    if (obj == 0)
        goto tail;
    if (obj->kind2f2 >= 2)
        goto tail;

    v = g_00a68fc2;
    g_004c63c8 = 0;
    if (v != 1)
        goto not1;

    if (arg3 == 1)
        return (int)fn_409d60(param2, 2);
    if (obj->flag30a == 0) {
        Obj409d60 *r;
        r = fn_409d60(param2, 2);
        if (r != 0)
            g_004c63c8 = (int)r;
    }
    mode = 1;
    goto tail;

not1:
    if (v <= 1)
        goto tail;
    if (v <= 3) {
        mode = 1;
        goto tail;
    }
    return (int)fn_409d60(param2, 0);

tail:
    return (int)fn_409d60(param2, mode);
}
