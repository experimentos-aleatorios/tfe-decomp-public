/*
 * src/g00/t_409e80.c -- Clean C reconstruction of 0x00409e80 (65 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409e80..0x00409ed0 (TU 0, GAME), __fastcall(obj, key).
 * - Semantics: Linearly scans obj->entries[0..obj->count-1] for matching short key;
 *   returns matching short value or 0x7fff if not found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry409e80 {
    short key;
    short pad2;
    short value;
    short pad6;
} Entry409e80;

typedef struct Obj409e80 {
    unsigned char pad0[3];
    unsigned char count;
    unsigned char pad4[16];
    Entry409e80 *entries;
} Obj409e80;

int __fastcall t_409e80(Obj409e80 *obj, int key)
{
    int i;
    int count;
    Entry409e80 *entries;
    Entry409e80 *p;

    i = 0;
    count = (unsigned char)obj->count;
    if (i < count) {
        entries = obj->entries;
        p = entries;
        while (i < count) {
            if ((int)p->key == key) {
                return entries[i].value;
            }
            i++;
            p++;
        }
    }
    return 0x7fff;
}
