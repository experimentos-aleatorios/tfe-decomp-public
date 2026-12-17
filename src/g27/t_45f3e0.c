/*
 * src/g27/t_45f3e0.c -- Clean C++ reconstruction of 0x0045f3e0 (152 B / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f3e0..0x0045f480 (TU 27, Libsys3D, GAME).
 * - Semantics: Allocates 32 TexBank objects (0x2c5f0 B each, holding 300
 *   C_460000_460170 surface-bank elements, count = 0, and 0x8acf index entries
 *   initialized to -1) into g_005db368[32].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /GX /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /GX /c
 */

struct C_460000_460170 {
    int data[0x21];
    C_460000_460170();
    ~C_460000_460170();
};

struct TexBank {
    C_460000_460170 entries[300];
    int count;
    int table[0x8acf];

    TexBank() {
        int i;
        count = 0;
        for (i = 0; i < 0x8acf; i++) {
            table[i] = -1;
        }
    }
};

extern "C" {
extern TexBank *g_005db368[32];

void __fastcall t_45f3e0(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        g_005db368[i] = new TexBank;
    }
}
}
