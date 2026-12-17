/*
 * src/g83/t_483ac0.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00483ac0..0x00484080 (1463 B code / 1472 B span, TU 83).
 * - Calling convention: int __fastcall t_483ac0(int rowSize, int outPitch).
 * - Semantics: GIF LZW image decompressor (Steven A. Bennett 1987 structure).
 *   Reads min LZW code size from g_00a81c40, decodes variable-width bit codes
 *   using bit-reader state (g_008d2fdc/fd8/fc8/fbc) and LZW dictionary tables
 *   (g_008d2fd0/fcc/fc0/fd4/fb8/fc4, prefix g_00a7b420, suffix g_00a80c40,
 *   decode stack g_00a7fc40), and flushes each completed scanline from
 *   g_00a7f420 via fn_484080 (when g_00a7fc2c != 0) or inline memcpy into
 *   g_00a7b418 advancing by outPitch.
 * - Breakthrough: Using `size = *g_00a81c40++` and `g_008d2fd0 = size + 1` at
 *   both initialization and clear-code reset (instead of a separate `initBits`
 *   local) prevents Pass 06 (`0x42127d`) from copy-propagating a `sk=4` local
 *   into the clear-code bit-reader loop, keeping `g_008d2fd0` live as a global
 *   (`ebp` + `ds:0x8d2fd0`) and dropping the CSE temp `size + 1` to 2 Pass-27
 *   spill refs so Pass 28 (`0x43681d` small-frame solver) places all 8/8 stack
 *   slots identically (`128 -> 0`, 123/123 relocs, 0 `/W3` warnings).
 * - Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
#include <string.h>
#pragma intrinsic(memcpy)

extern unsigned char *g_00a81c40;
extern int g_008d2fb8;
extern unsigned int g_008d2fbc;
extern int g_008d2fc0;
extern int g_008d2fc4;
extern unsigned char *g_008d2fc8;
extern int g_008d2fcc;
extern int g_008d2fd0;
extern int g_008d2fd4;
extern int g_008d2fd8;
extern int g_008d2fdc;
extern unsigned char g_00a7f420[];
extern unsigned char g_00a7fc40[];
extern int g_00a7fc2c;
extern unsigned char *g_00a7b418;
extern unsigned int g_004c06a0[];
extern unsigned char g_00a80c40[];
extern int g_00a7b420[];

extern void __fastcall fn_484080(unsigned char *buf);

int __fastcall t_483ac0(int rowSize, int outPitch)
{
    unsigned char *sp;
    int remaining;
    unsigned char *outPtr;
    int oldCode;
    int lastChar;
    int size;
    int code;
    int j;

    size = *g_00a81c40++;
    if (size < 0)
        return size;
    if (size < 2 || size > 9)
        return -1;

    g_008d2fd0 = size + 1;
    g_008d2fcc = 1 << g_008d2fd0;
    g_008d2fc0 = 1 << size;
    g_008d2fd4 = g_008d2fc0 + 1;
    g_008d2fb8 = g_008d2fd4 + 1;
    g_008d2fc4 = g_008d2fb8;
    lastChar = 0;
    oldCode = 0;
    remaining = rowSize;
    sp = g_00a7fc40;
    outPtr = g_00a7f420;
    g_008d2fdc = 0;
    g_008d2fd8 = 0;

    for (;;)
    {
        if (g_008d2fdc == 0)
        {
            if (g_008d2fd8 <= 0)
            {
                g_008d2fd8 = *g_00a81c40++;
                if (g_008d2fd8 != 0)
                {
                    g_008d2fc8 = g_00a81c40;
                    g_00a81c40 += g_008d2fd8;
                }
            }
            g_008d2fbc = *(unsigned int *)g_008d2fc8;
            if (g_008d2fd8 >= 4)
            {
                g_008d2fdc = 32;
                g_008d2fd8 -= 4;
                g_008d2fc8 += 4;
            }
            else
            {
                g_008d2fdc = g_008d2fd8 << 3;
                g_008d2fbc <<= 32 - (g_008d2fd8 << 3);
                g_008d2fd8 = 0;
            }
        }

        code = g_008d2fbc >> (32 - g_008d2fdc);
        while (g_008d2fd0 > g_008d2fdc)
        {
            if (g_008d2fd8 <= 0)
            {
                g_008d2fd8 = *g_00a81c40++;
                if (g_008d2fd8 != 0)
                {
                    g_008d2fc8 = g_00a81c40;
                    g_00a81c40 += g_008d2fd8;
                }
            }
            g_008d2fbc = *(unsigned int *)g_008d2fc8;
            code |= g_008d2fbc << g_008d2fdc;
            if (g_008d2fd8 >= 4)
            {
                g_008d2fdc += 32;
                g_008d2fd8 -= 4;
                g_008d2fc8 += 4;
            }
            else
            {
                g_008d2fdc += g_008d2fd8 * 8;
                g_008d2fbc <<= 32 - g_008d2fd8 * 8;
                g_008d2fd8 = 0;
            }
        }
        g_008d2fdc -= g_008d2fd0;
        code &= g_004c06a0[g_008d2fd0];

        if (code == g_008d2fd4)
            break;
        if (code < 0)
            return 0;

        if (code == g_008d2fc0)
        {
            g_008d2fd0 = size + 1;
            g_008d2fc4 = g_008d2fb8;
            g_008d2fcc = 1 << g_008d2fd0;

            do
            {
                if (g_008d2fdc == 0)
                {
                    if (g_008d2fd8 <= 0)
                    {
                        g_008d2fd8 = *g_00a81c40++;
                        if (g_008d2fd8 != 0)
                        {
                            g_008d2fc8 = g_00a81c40;
                            g_00a81c40 += g_008d2fd8;
                        }
                    }
                    g_008d2fbc = *(unsigned int *)g_008d2fc8;
                    if (g_008d2fd8 >= 4)
                    {
                        g_008d2fdc = 32;
                        g_008d2fd8 -= 4;
                        g_008d2fc8 += 4;
                    }
                    else
                    {
                        g_008d2fdc = g_008d2fd8 * 8;
                        g_008d2fbc <<= 32 - g_008d2fdc;
                        g_008d2fd8 = 0;
                    }
                }
                code = g_008d2fbc >> (32 - g_008d2fdc);
                while (g_008d2fd0 > g_008d2fdc)
                {
                    if (g_008d2fd8 <= 0)
                    {
                        g_008d2fd8 = *g_00a81c40++;
                        if (g_008d2fd8 != 0)
                        {
                            g_008d2fc8 = g_00a81c40;
                            g_00a81c40 += g_008d2fd8;
                        }
                    }
                    g_008d2fbc = *(unsigned int *)g_008d2fc8;
                    code |= g_008d2fbc << g_008d2fdc;
                    if (g_008d2fd8 >= 4)
                    {
                        g_008d2fdc += 32;
                        g_008d2fd8 -= 4;
                        g_008d2fc8 += 4;
                    }
                    else
                    {
                        g_008d2fdc += g_008d2fd8 * 8;
                        g_008d2fbc <<= 32 - g_008d2fd8 * 8;
                        g_008d2fd8 = 0;
                    }
                }
                g_008d2fdc -= g_008d2fd0;
                code &= g_004c06a0[g_008d2fd0];
            } while (code == g_008d2fc0);

            if (code == g_008d2fd4)
                break;
            if (code >= g_008d2fb8)
                code = 0;
            lastChar = code;
            oldCode = code;
            *outPtr++ = (unsigned char)code;
            if (--remaining == 0)
            {
                if (g_00a7fc2c)
                    fn_484080(g_00a7f420);
                else
                    memcpy(g_00a7b418, g_00a7f420, rowSize);
                g_00a7b418 += outPitch;
                remaining = rowSize;
                outPtr = g_00a7f420;
            }
        }
        else
        {
            j = code;
            if (j >= g_008d2fc4)
            {
                j = oldCode;
                *sp++ = (unsigned char)lastChar;
            }
            while (j >= g_008d2fb8)
            {
                *sp++ = g_00a80c40[j];
                j = g_00a7b420[j];
            }
            *sp++ = (unsigned char)j;
            if (g_008d2fc4 < g_008d2fcc)
            {
                lastChar = j;
                g_00a80c40[g_008d2fc4] = (unsigned char)j;
                g_00a7b420[g_008d2fc4] = oldCode;
                oldCode = code;
                ++g_008d2fc4;
            }
            if (g_008d2fc4 >= g_008d2fcc && g_008d2fd0 < 12)
            {
                g_008d2fcc <<= 1;
                ++g_008d2fd0;
            }
            while (sp > g_00a7fc40)
            {
                --sp;
                *outPtr++ = *sp;
                if (--remaining == 0)
                {
                    if (g_00a7fc2c)
                        fn_484080(g_00a7f420);
                    else
                        memcpy(g_00a7b418, g_00a7f420, rowSize);
                    g_00a7b418 += outPitch;
                    outPtr = g_00a7f420;
                    remaining = rowSize;
                }
            }
        }
    }

    if (remaining != rowSize && g_00a7fc2c == 0)
        memcpy(g_00a7b418, g_00a7f420, rowSize - remaining);
    return 0;
}
