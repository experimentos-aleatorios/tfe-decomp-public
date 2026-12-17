/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004707f0..0x00470850 (TU 30, 86 B code / 96 B span).
 * - Semantics: Records 16-bpp 4:3 display modes into g_007a0888[0..15] and increments g_007a0948.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Obj { char pad0[4]; int field_04; int field_08; char pad0c[16]; int field_1c; } Obj;
extern int g_007a0888[];
extern int g_007a0948;
int __fastcall t_4707f0(Obj *this) {
    int val = (this->field_04 << 8) / this->field_08;
    if (this->field_1c == 0x10 && val > 0x153 && val < 0x156) {
        int idx = g_007a0948;
        if (idx < 0x10) {
            char *base = (char*)g_007a0888;
            int off = idx * 12;
            *(int*)(base + off) = this->field_04;
            *(int*)(base + off + 4) = this->field_08;
            *(int*)(base + off + 8) = this->field_1c;
            idx = g_007a0948;
            idx++;
            g_007a0948 = idx;
            return idx;
        }
        return idx;
    }
    return val;
}
