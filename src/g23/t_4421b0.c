/*
 * src/g23/t_4421b0.c -- language-specific world text file loader (381 B code / 384 B span).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004421b0..0x00442330 (TU 23, GAME).
 * - Semantics: selects language suffix by g_004b5c58->language, builds localized
 *   text file path, loads buffer into g_004b33d0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <stdio.h>
#include <string.h>

typedef struct GameState {
    unsigned char pad[0x61];
    unsigned char language;
} GameState;

extern GameState *g_004b5c58;
extern char *g_004b33d0;
extern const char g_004c62d4[];
extern unsigned int g_004c64ac;
extern const char g_004ad070[];

extern const char g_004b5b3c[];
extern const char g_004b5b40[];
extern const char g_004b5b44[];
extern const char g_004b5b48[];
extern short g_004b5b4c;

extern const char g_004b5b28[];
extern const char g_004b5b2c[];
extern const char g_004b5b30[];
extern const char g_004b5b34[];
extern short g_004b5b38;

extern const char g_004b5b14[];
extern const char g_004b5b18[];
extern const char g_004b5b1c[];
extern const char g_004b5b20[];
extern short g_004b5b24;

extern const char g_004b5b00[];
extern const char g_004b5b04[];
extern const char g_004b5b08[];
extern const char g_004b5b0c[];
extern short g_004b5b10;

extern const char g_004b5aec[];
extern const char g_004b5af0[];
extern const char g_004b5af4[];
extern const char g_004b5af8[];
extern short g_004b5afc;

extern void * __fastcall fn_42d0b0(const char *name, int *outSize);
extern void __fastcall fn_42ded0(void);

void __fastcall t_4421b0(void)
{
    char fileName[0x20];
    int outSize;
    char fullPath[0x80];
    const char *prefix;

    if (g_004c64ac != 0)
        return;

    if (g_004b5c58->language == 0)
        memcpy(fileName, g_004b5b3c, 18);
    if (g_004b5c58->language == 1)
        memcpy(fileName, g_004b5b28, 18);
    if (g_004b5c58->language == 2)
        memcpy(fileName, g_004b5b14, 18);
    if (g_004b5c58->language == 3)
        memcpy(fileName, g_004b5b00, 18);
    if (g_004b5c58->language == 4)
        memcpy(fileName, g_004b5aec, 18);

    prefix = g_004b33d0;
    if (prefix == 0)
        prefix = g_004c62d4;

    sprintf(fullPath, g_004ad070, prefix, fileName);

    g_004c64ac = (unsigned int)fn_42d0b0(fullPath, &outSize);
    fn_42ded0();
}
