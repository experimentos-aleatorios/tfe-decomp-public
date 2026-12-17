/*
 * cand.c
 */
typedef struct GfxObj {
    char pad_00[0x118];
    void (__fastcall *fn118)(int x, int y, int z);
} GfxObj;

typedef struct ScreenObj {
    char pad_00[0x64];
    int field_64;
    char pad_68[4];
    int field_6c;
} ScreenObj;

extern int g_004c01c4;
extern int g_004c01c8;
extern int g_004c01cc;
extern ScreenObj *g_004c01bc;
extern GfxObj *g_005ea754;
extern void *g_006aebe8;
extern int g_006aebf0;
extern int g_006aec00;
extern unsigned char *volatile g_007bcee8;
extern int g_007bceec;
extern int g_00a866c8;
extern int g_00a866d4;

extern const char g_004b7520[];
extern const char g_004c022c[];
extern const char g_004c0240[];
extern const char g_004c0254[];

extern int __fastcall fn_4582e0(int key);
extern int __fastcall fn_45af10(char *path);
extern void __fastcall fn_45e7e0(void *arg);
extern int __fastcall fn_45e8a0(void);
extern void __fastcall fn_468e80(int *value, int max, int min, int step, int key, const char *label, int drawB, int drawA);
extern void __fastcall fn_46b280(void);
extern void __fastcall fn_46c6b0(void);
extern void __fastcall fn_46f150(char *dst, void *src, int a, int b);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

int __fastcall t_47ba60(void)
{
    char buf[0x200];
    int result;

    if (g_004c01c4 == 0) {
        g_007bceec = fn_45e8a0();
    }

    if (g_00a866c8 != 0) {
        while ((*g_007bcee8 & 1) == 0) {
        }
    }

    if (g_004c01c4 == 0) {
        g_007bceec = fn_45e8a0() - g_007bceec;
    }
    if (g_004c01c4 != 0) {
        g_004c01c4--;
    } else {
        g_004c01c4 = 5;
    }

    if (g_00a866c8 != 0) {
        fn_45e7e0(g_006aebe8);
        g_006aebf0 = 0;
    }

    g_005ea754->fn118(0, 0, 0);

    if (g_006aec00 != 0) {
        fn_49c8f0(buf + 0x100, g_004c0254, (long)g_007bceec);
        g_005ea754->fn118(buf + 0x100, 0x140, 0x28);
        if (g_006aec00 != 0) {
            fn_468e80(&g_004c01c8, -10, 10, 1, 0x4f, g_004c0240, 0x140, 0x46);
            fn_468e80(&g_004c01cc, 0, 3, 1, 0x54, g_004c022c, 0x140, 0x50);
        }
    }

    if (g_00a866d4 == 0 && fn_4582e0(0x2c) != 0) {
        int i = 0;

        while (1) {
            fn_49c8f0(buf, g_004b7520, i);
            if (fn_45af10(buf) == 0) {
                break;
            }
            i++;
        }
        fn_46f150(buf, g_006aebe8, 0, 0);
        fn_46b280();
        while (fn_4582e0(0x2c) != 0) {
            fn_46c6b0();
        }
    }

    result = g_004c01c8;
    g_004c01bc->field_64 = result;
    g_004c01bc->field_6c = g_004c01cc;
    return result;
}
