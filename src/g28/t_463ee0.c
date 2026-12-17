/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463ee0..0x00463f4b (TU 28, GAME)
 * - Semantics: cleanup loop over object array, then branch on g_005e8edc
 *   to call either fn_462200 or fn_4615e0+fn_461650, then fn_466280/fn_4661b0
 *   on g_005e96e8 and return 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

typedef struct Obj4661b0 {
    void *field0;
    char pad4[0x5ac];
    void *field5b0;
} Obj4661b0;

extern int g_005ea36c;
extern Obj45d840 *g_005e8ee8[];
extern int g_005e8edc;
extern unsigned char g_005e96e8[];

extern void __fastcall fn_45d840(Obj45d840 *obj);
extern void __fastcall fn_4615e0(void);
extern void __fastcall fn_461650(void);
extern void __fastcall fn_462200(void);
extern void __fastcall fn_466280(Obj4661b0 *obj);
extern void __fastcall fn_4661b0(Obj4661b0 *obj, int arg);

int __fastcall t_463ee0(void)
{
    int i;
    int count;

    count = g_005ea36c;
    if (count > 0) {
        for (i = 0; i < count; i++) {
            fn_45d840(g_005e8ee8[i]);
            count = g_005ea36c;
            g_005e8ee8[i] = 0;
        }
    }

    if (g_005e8edc != 1) {
        fn_462200();
    } else {
        fn_4615e0();
        fn_461650();
    }

    fn_466280((Obj4661b0 *)g_005e96e8);
    fn_4661b0((Obj4661b0 *)g_005e96e8, 1);
    return 1;
}
