/* cand */
#include <stddef.h>

extern unsigned int *g_004b5c58;
extern unsigned int g_004c64c4;
extern int g_004c64c8;
extern int g_004c6538;
extern short g_004c6558;
extern int g_004c6560;
extern short g_00a366cc;
extern short g_00a366ce;
extern unsigned char g_00a5c7b4;
extern int g_00a3601c;
extern unsigned short g_00a5c660;
extern int g_00a371c0;
extern short g_00a371e0;
extern int g_00a371a4;

extern int __fastcall fn_448d60(void *a, int b);
extern int __fastcall fn_4441e0(int a);
extern void __fastcall fn_442460(int a);
extern int __fastcall fn_4582e0(int a);
extern int __fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_436590(void);
extern int __fastcall fn_44db90(void);
extern void __fastcall fn_41aaa0(void *obj, int value);
extern void __fastcall fn_41aaa0_void(void *obj, int value);

int __fastcall t_448af0(void)
{
    int flags = *g_004b5c58;
    if (!(flags & 8)) {
        int res = fn_4441e0(fn_448d60(&g_00a371c0, 1));
        int low = res & 1;
        if (low && (res & 8)) {
            if (g_004c64c8 == 0) {
                g_004c64c8 = g_004c6538;
            }
            {
                int start = g_004c64c8;
                int now = g_004c6538;
                if (now - start > 2000) {
                    if (!(*g_004b5c58 & 0x200000)) {
                        *g_004b5c58 |= 0x200000;
                        g_00a371e0 = 30;
                        g_00a371a4 = 1;
                    }
                }
            }
        } else {
            g_004c64c8 = 0;
        }
        if (g_004c6558 == 13 && (*g_004b5c58 & 0x10)) {
            if (fn_4582e0(0x65)) {
                if (g_00a366ce == 0) {
                    g_00a366ce = 1;
                    *g_004b5c58 &= ~0x10u;
                    fn_424b60((void *)g_004c6560, 0x27, g_00a366cc, 0);
                }
            }
        }
        if (res == 8) {
            if (!(g_004c64c4 & 8)) {
                if (g_004b5c58 != 0) {
                    if (!(*g_004b5c58 & 0x308010u)) {
                        if (!(g_00a5c7b4 & 0x50)) {
                            fn_436590();
                        }
                    }
                }
            }
        }
        if (*g_004b5c58 & 0x10) {
            g_004c64c4 = (unsigned int)res;
            return 1;
        }
        if (g_00a3601c != 0 && (g_00a5c7b4 & 4)) {
            fn_41aaa0(&g_00a5c660, g_00a3601c);
            return 1;
        }
        if (low) {
            return -1;
        }
        g_004c64c4 = (unsigned int)res;
        return -1;
    }
    if (!(*g_004b5c58 & 0x2000)) {
        fn_442460(0x12);
    }
    if (fn_448d60(0, 1) != 0 || fn_44db90() != 0) {
        if (!(*g_004b5c58 & 0x200000)) {
            *g_004b5c58 |= 0x200000;
            g_00a371e0 = 30;
            g_00a371a4 = 5;
        }
    }
    return 1;
}
