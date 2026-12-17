extern unsigned char g_00a366d7;
extern unsigned char g_00a366d8;
extern short g_00a371dc;
extern int g_004c6538;
extern int g_004c63cc;
extern unsigned short g_00a5c7b4;
extern short g_00a68fc4;
extern unsigned short g_00a68fc5;

extern int __fastcall fn_448a30(int id);

typedef struct Obj40a760 {
    unsigned char pad0[0x302];
    unsigned char f302;
    unsigned char pad303[2];
    unsigned char f305;
    unsigned char pad306[3];
    unsigned char f309;
    unsigned char f30a;
} Obj40a760;

unsigned char __fastcall t_40a760(Obj40a760 *obj)
{
    unsigned char a;
    short v;

    a = obj->f305;
    if (a != 0 && a != 0x14)
        return 0;
    if (obj->f309 != 0)
        return 0;
    if (obj->f302 != 0)
        return 0;
    if (obj->f30a != 0)
        return 0;
    if (g_00a366d8 != 0)
        return 0;
    if (fn_448a30(0x22) == 0)
        return 0;

    {
        int t = g_004c6538;
        g_00a68fc5 |= 0x40;
        g_004c63cc = t;
    }

    v = g_00a371dc;
    if (v == 1 || v == 0x83) {
        g_00a366d7 = (unsigned char)(g_00a366d7 ^ 1);
        g_00a5c7b4 |= 8;
        return 0;
    }
    g_00a68fc4 |= 0x8000;
    return 0;
}
