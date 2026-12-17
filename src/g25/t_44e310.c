/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0044e310 (394 B code / 400 B span, 13 relocs), TU 25, GAME.
 * Compiler: MSVC 5.0 SP3 (CL 11.00.7022), /nologo /Gr /O2 /c.
 * Semantics: Loads a VRAM texture/CLUT pack. Copies the 64-byte page table
 * into g_00a2d460, marks referenced texture pages via fn_44e260, uploads CLUT
 * rows in chunks of up to 1024 entries (4 tiles per VRAM row, 32 B each) into
 * slots allocated by fn_44e270(0), uploads 4bpp/8bpp texture pages via
 * fn_4574f0, and releases the source buffer via fn_42ddb0.
 */
#include <string.h>
#pragma intrinsic(memcpy)

extern unsigned int g_00a2d460[16];
extern void __fastcall fn_42ddb0(int key);
extern void __fastcall fn_44e260(unsigned int idx);
extern int __fastcall fn_44e270(int arg);
extern int __fastcall fn_4575d0(int a, int b, int c);
extern void __fastcall fn_4574f0(int ecx, int edx, int a0, int a1, int a2, int a3, int a4);

void __fastcall t_44e310(void *argp)
{
    unsigned char *clutCur;
    unsigned int clutRem;
    unsigned int chunkCount;
    unsigned char *buf;
    unsigned char *clutBase;
    unsigned char *pageTbl;

    buf = (unsigned char *)argp;
    memcpy(g_00a2d460, buf + 4, 0x40);
    clutRem = *(unsigned int *)buf;
    clutBase = buf + 0x44;
    clutCur = clutBase;

    pageTbl = (unsigned char *)g_00a2d460 + 1;
    while (pageTbl < (unsigned char *)g_00a2d460 + 0x41) {
        unsigned int pageId = (unsigned int)pageTbl[-1];
        if (pageId) {
            fn_44e260(pageId - 1);
            if (pageTbl[0]) {
                fn_44e260(pageId);
            }
        }
        pageTbl += 2;
    }

    {
        unsigned int chunks = (clutRem + 0x3FFu) >> 10;
        if (chunks) {
            chunkCount = chunks;
            do {
                unsigned int packed;
                unsigned int vramX;
                unsigned int vramY;
                unsigned int ecount;
                unsigned int col;

                packed = (unsigned int)fn_44e270(0);
                vramX = packed;
                do {
                    packed &= 0xFFFFu;
                } while (0);
                vramY = packed;
                packed = vramX >> 16;
                vramX = packed;
                packed >>= 6;
                fn_44e260(packed + (vramY >> 4));

                if (clutRem > 0x400u) {
                    ecount = 0x400u;
                } else {
                    ecount = clutRem;
                }
                col = 0;
                if (ecount > 0) {
                    for (; ecount; ecount--) {
                        fn_4575d0((int)clutCur, (int)((col << 4) + vramX), (int)vramY);
                        if (col == 3) {
                            vramY++;
                            col = 0;
                        } else {
                            col++;
                        }
                        clutCur += 0x20;
                    }
                }
                if (clutRem > 0x400u) {
                    clutRem -= 0x400u;
                }
                chunkCount--;
            } while (chunkCount);
        }
    }

    {
        unsigned char *texPtr = clutBase + (*(unsigned int *)buf << 5);
        unsigned char *entry = (unsigned char *)g_00a2d460 + 1;
        while (entry < (unsigned char *)g_00a2d460 + 0x41) {
            unsigned int pageId = (unsigned int)entry[-1];
            if (pageId) {
                unsigned int pageIdx = pageId - 1;
                if (entry[0]) {
                    fn_4574f0((int)texPtr, 1, 0,
                              (int)((pageIdx & 0xFu) << 6),
                              (int)((pageIdx & 0x10u) << 4),
                              0x100, 0x100);
                    texPtr += 0x10000;
                } else {
                    fn_4574f0((int)texPtr, 0, 0,
                              (int)((pageIdx & 0xFu) << 6),
                              (int)((pageIdx & 0x10u) << 4),
                              0x100, 0x100);
                    texPtr += 0x8000;
                }
            }
            entry += 2;
        }
    }

    fn_42ddb0((int)argp);
}
