/* PORT NOTES */
#include <stddef.h>
#include <stdlib.h>

typedef struct MenuEntry { unsigned int flags; unsigned char pad4[6]; unsigned short mode; short field_c; unsigned char pad_e[14]; } MenuEntry;
typedef struct MenuObj { unsigned int unknown0; MenuEntry entries[1]; } MenuObj;
typedef struct Entry16 { void *ptr; unsigned char b4,b5,b6,b7,b8,flags9; unsigned char pad_a[2]; short s_c,s_e; } Entry16;
typedef struct Settings { unsigned int flags0; char field_4, field_5; unsigned char pad6[2]; short field_8,field_a; unsigned char pad_c[9]; unsigned char field_15; unsigned char pad16[0x4c]; unsigned char field_62; unsigned char pad63[5]; short field_68; } Settings;
typedef struct VideoModeOut { short modeIndex,modeCount,width,height; } VideoModeOut;

extern int g_004c64a8,g_004c64b4;
extern Entry16 g_004b5728[];
extern unsigned char g_004b582f,g_004b5838[];
extern Settings *g_004b5c58;
extern unsigned char g_00a5c340;
extern short g_00a37c94,g_00a37c96,g_00a2d864,g_00a2d866,g_00a2d868,g_00a2d86a,g_00a2d86c;
extern Entry16 *g_004b5958;
extern int __fastcall fn_406980(void); extern void __fastcall fn_406990(int); extern void __fastcall fn_422bb0(void); extern void __fastcall fn_42e740(int,int,int,int); extern void __fastcall fn_435900(void); extern void __fastcall fn_441f60(int,int); extern void __fastcall fn_4423d0(void*,int); extern int __fastcall fn_459b70(VideoModeOut*); extern void __fastcall fn_459c00(int);

void __fastcall t_442670(Entry16 *obj, unsigned int flags)
{
    int savedFlags = flags;
    Entry16 *savedObj = obj;
    MenuObj *menu = (MenuObj *)obj->ptr;
    if (menu == 0) return;
    if (g_004c64a8 == 0x28 && obj->b7 == 1) {
        VideoModeOut vm;
        int mc;
        fn_459b70(&vm);
        mc = vm.modeCount;
        if (savedFlags & 0x80) {
            if (menu->entries[0].field_c > 0) menu->entries[0].field_c--;
        } else if (savedFlags & 0x40) {
            short mode = menu->entries[0].field_c;
            if (mode < mc - 1) { mode++; menu->entries[0].field_c = mode; }
        }
        fn_459c00(menu->entries[0].field_c);
    }
    if (menu->entries[0].flags & 0x4000) {
        if (!(savedFlags & 0x20) && (savedFlags & 0x10)) {
            if (g_004c64a8 == 0x23 && obj->b7 == 0) {
                fn_406990(fn_406980() ^ 1);
                if (fn_406980() != 0) { *(short *)((char *)g_004b5958 + 0x2a) = 0x25; return; }
                *(short *)((char *)g_004b5958 + 0x2a) = 0x24; return;
            }
            if (g_004c64a8 == 0x24 || g_004c64a8 == 0x25) {
                if (g_004c64b4 != 0) return;
                fn_441f60(0,0); return;
            }
        }
    }
    if (savedFlags & 4) {
        if (g_004c64a8 == 0x20) {

            if (g_004b5c58->field_5 != 0) { g_004b5c58->field_5--; fn_422bb0(); }
        }
    }

    if (savedFlags & 8) {
        if (g_004c64a8 == 0x20) {
            if (g_004b5c58->field_5 < 0x28) { g_004b5c58->field_5++; fn_422bb0();  }
        }
    }
    if (savedFlags & 0x80) {
        if (menu->entries[obj->b7].flags & 0x800000) {
            if (g_004b5c58->flags0 & 0x800000) { g_004b5c58->flags0 &= 0xff7fffff; g_004b5c58->flags0 |= 0x02000000; }
            else if (g_004b5c58->flags0 & 0x02000000) { g_004b5c58->flags0 &= 0xff7fffff; g_004b5c58->flags0 &= 0xfdffffff; }

        }
        if (menu->entries[obj->b7].flags & 0x400000) { g_004b5c58->field_62 &= 0xfe;  }
        if (menu->entries[obj->b7].flags & 0x200000) { g_004b5c58->field_62 &= 0xfd;  }
        if (menu->entries[obj->b7].flags & 0x1000000) { if (g_004b5c58->field_15*10/100 != 0) { g_004b5c58->field_15 -= 10;  } }
        if (menu->entries[obj->b7].flags & 0x100000) { if (g_004b5c58->field_8 >= 4) g_004b5c58->field_8 -= 4; else g_004b5c58->field_8=0; fn_435900();  }
        if (menu->entries[obj->b7].flags & 0x40000) { if (g_004b5c58->field_68 >= 4) g_004b5c58->field_68 -= 4; else g_004b5c58->field_68=0;  }
        if (menu->entries[obj->b7].flags & 0x80000) { if (g_004b5c58->field_a >= 4) { g_004b5c58->field_a -= 4;  if (g_004b5c58->field_a%16==0 || g_004b5c58->field_a%16==2) fn_42e740(g_00a37c96,0x2666,2,0); } else g_004b5c58->field_a=0;  }
        if (g_004c64a8 == 0x20 && g_004b5c58->field_4 > -10) { g_004b5c58->field_4--; fn_422bb0();  }
    }
    if (savedFlags & 0x40) {
        if (menu->entries[savedObj->b7].flags & 0x800000) {
            if (!(g_004b5c58->flags0 & 0x800000) && !(g_004b5c58->flags0 & 0x02000000)) { g_004b5c58->flags0 &= 0xff7fffff; g_004b5c58->flags0 |= 0x02000000; }
            else if (!(g_004b5c58->flags0 & 0x800000)) { g_004b5c58->flags0 &= 0xfdffffff; g_004b5c58->flags0 |= 0x00800000; }

        }
        if (menu->entries[savedObj->b7].flags & 0x400000) { g_004b5c58->field_62 |= 1;  }
        if (menu->entries[savedObj->b7].flags & 0x200000) { g_004b5c58->field_62 |= 2;  }
        if (menu->entries[savedObj->b7].flags & 0x1000000) { if (g_004b5c58->field_15*10/100 < 10) { g_004b5c58->field_15 += 10;  } }
        if (menu->entries[savedObj->b7].flags & 0x100000) { if (g_004b5c58->field_8 <= 0x7c) g_004b5c58->field_8 += 4; else g_004b5c58->field_8=0x80; fn_435900();  }
        if (menu->entries[savedObj->b7].flags & 0x40000) { if (g_004b5c58->field_68 <= 0x7c) g_004b5c58->field_68 += 4; else g_004b5c58->field_68=0x80;  }
        if (menu->entries[savedObj->b7].flags & 0x80000) { if (g_004b5c58->field_a <= 0x7c) { g_004b5c58->field_a += 4;  if (g_004b5c58->field_a%16==0 || g_004b5c58->field_a%16==2) fn_42e740(g_00a37c96,0x2666,2,0); } else if (g_004b5c58->field_a!=0x80) { g_004b5c58->field_a=0x80; fn_42e740(g_00a37c96,0x2666,2,0); }  }
        if (g_004c64a8 == 0x20 && g_004b5c58->field_4 < 0x14) { g_004b5c58->field_4++; fn_422bb0();  }
    }
    if (savedFlags & 0x10) {
        if (g_004c64a8 == 0x10 && ((1 << (g_004b582f - 2)) & g_00a5c340) != 0) { g_004c64a8 = 0x11; fn_4423d0(g_004b5838,8); return; }
        if (menu->entries[savedObj->b7].flags & 4) {
            fn_42e740(g_00a37c94,0x2666,2,0);
            g_004c64a8 = menu->entries[savedObj->b7].mode;
            if (g_004c64a8 < 0x3a) {
                fn_4423d0(&g_004b5728[g_004c64a8],8);
                if (g_004b5728[g_004c64a8].flags9 & 4) { g_004b5728[g_004c64a8].s_c = 0; g_004b5728[g_004c64a8].s_e = 0; }
            }

            if (g_004c64a8 == 0x20) { g_00a2d868 = (short)g_004b5c58->field_4; g_00a2d86c = (short)g_004b5c58->field_5; }
            if (g_004c64a8 == 0x29) { g_00a2d866 = g_004b5c58->field_8; g_00a2d864 = g_004b5c58->field_a; g_00a2d86a = g_004b5c58->field_68; }
        }
    }
    if (!(savedFlags & 0x20)) return;
    g_004c64b4 = 0;
    if (g_004c64a8 == 0x29) { g_004b5c58->field_8 = g_00a2d866; g_004b5c58->field_a = g_00a2d864; g_004b5c58->field_68 = g_00a2d86a; }
    if (g_004c64a8 == 0x20) { g_004b5c58->field_4 = (unsigned char)g_00a2d868; g_004b5c58->field_5 = (unsigned char)g_00a2d86c; fn_422bb0(); }
    if (savedObj->b5 == 0xff) return;
    fn_42e740(g_00a37c94,0x2666,2,0);
    fn_4423d0(&g_004b5728[g_004c64a8],8);
    g_004c64a8 = savedObj->b5;
    if (g_004c64a8 < 0x3a) {
        fn_4423d0(&g_004b5728[g_004c64a8],8);
        if (g_004b5728[g_004c64a8].flags9 & 4) { g_004b5728[g_004c64a8].s_c = 0; g_004b5728[g_004c64a8].s_e = 0; }
    }
}
