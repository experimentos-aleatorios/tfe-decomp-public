#include <stdio.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00470ef0 (TU 30, GAME).
 * Fast-file open: normalize path separators, lookup via fn_470e70, claim handle slot.
 */
#include <string.h>
#pragma intrinsic(memcpy, strcpy)

typedef struct FastFileEntry {
    int field_00;
    int field_04;
    int field_08;
    void *field_0c;
} FastFileEntry;

typedef struct FastFileLookup {
    char pad_00[0x78];
    int field_78;
    char pad_7c[0x7c];
    int field_f8;
} FastFileLookup;

extern unsigned int g_007a09c0;
extern void *g_007a09c4;
extern FastFileEntry *g_007a09c8;
extern int g_007a09e0;

extern int __cdecl fn_45b2b0(int a1, const char *a2, ...);
extern FastFileLookup *__fastcall fn_470e70(const char *name, void *ctx, int param);

extern const char g_004b8d20[];
extern const char g_004b8d54[];

unsigned int __fastcall t_470ef0(const char *name)
{
    char buf[128];
    int len;
    int i;
    FastFileLookup *lookup;
    unsigned int count;

    if (g_007a09c4 != 0 && name != 0 && *name != '\0') {
        len = (int)strlen(name);
        if (len > 0x77)
            fn_45b2b0(0, g_004b8d54, name);
        strcpy(buf, name);
        for (i = 0; i < len; i++) {
            if (buf[i] == '>' || buf[i] == '\\')
                buf[i] = '/';
        }
        lookup = fn_470e70(buf, g_007a09c4, g_007a09e0);
        if (lookup != 0) {
            count = g_007a09c0;
            for (i = 0; (unsigned int)i < count; i++) {
                if (g_007a09c8[i].field_00 == 0) {
                    g_007a09c8[i].field_00 = 1;
                    g_007a09c8[i].field_04 = lookup->field_78;
                    g_007a09c8[i].field_08 = lookup->field_f8 - lookup->field_78;
                    g_007a09c8[i].field_0c = lookup;
                    return (unsigned int)&g_007a09c8[i];
                }
            }
            fn_45b2b0(0, g_004b8d20);
        }
    }
    return 0;
}
