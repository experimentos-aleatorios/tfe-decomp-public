/*
 * PORT NOTES:
 * - Function: t_477910 @ 0x00477910 (PC.EXE), __fastcall, ecx = object pointer.
 * - Returns 0 if obj+0x18 already set, otherwise releases cached texture slot and returns 1.
 * - g_007a1888 is stride-7 DWORD table. fn_4790e0 takes ecx + 2 stack args (ret 0x8).
 */
typedef struct Obj {
    int field_00;
    void *field_04;
    int field_08;
    int pad0c;
    int pad10;
    int pad14;
    int field_18;
    int pad1c;
    int pad20;
    int field_24;
} Obj;

extern int g_007a1884;
extern int g_007a1888[];
extern int g_007a18ac[];
extern int g_005db3e8;
extern Obj *g_005d9428[];
extern int g_007af360;
extern char g_004b6df4[];

extern void __cdecl fn_45b2b0(int a, char *s);
extern int __fastcall fn_458340(void);
extern void __cdecl fn_47b500(int a);
extern void __fastcall fn_4790e0(int *base, int nextVal, int saved, int nextVal2);
extern void __cdecl fn_47b540(int *p);

int __fastcall t_477910(Obj *obj)
{
    int idx;
    int *slot;
    int one;

    if (obj->field_18 != 0) {
        return 0;
    }

    if (obj->field_04 != 0) {
        void (__fastcall **vtable)(void *) = *(void (__fastcall ***)(void *))obj->field_04;
        vtable[7](obj->field_04);
    }

    idx = obj->field_08;
    slot = &g_007a1888[idx * 7];
    if (slot[9] != 0) {
        fn_45b2b0(0, g_004b6df4);
    }

    if (slot[6] != 0) {
        g_007a1884 = g_007a1884 - slot[12];
        fn_47b500(slot[6]);
        fn_458340();
        if (g_007a1888[0] != 0) {
            int n = idx;
            n++;
            fn_4790e0(g_007a1888, g_007a1888[n * 7], slot[6], g_007a1888[n * 7]);
        }
        slot[6] = 0;
    }

    one = 1;
    *(__int64 *)&slot[9] = (__int64)one;
    g_007af360 = g_007af360 - 1;
    fn_47b540(&obj->field_24);
    obj->field_18 = one;
    obj->field_04 = 0;

    {
        int c = g_005db3e8;
        if (c > 0) {
            Obj **p = g_005d9428;
            do {
                if (*p == obj) {
                    *p = 0;
                }
                p++;
                c--;
            } while (c != 0);
        }
    }

    return one;
}
