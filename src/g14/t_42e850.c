/*
 * src/g14/t_42e850.c -- Clean C reconstruction of 0x0042e850
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e850..0x0042e8e1 (145 B code / 160 B span, TU 14).
 * - Signature: int __fastcall t_42e850(Entry *entry, short param, short a3, short a4, int a5)
 * - Semantics: Allocates a 20-byte VoiceSlot in g_00a37260[idx], fills entry/params/timestamp,
 *   calls fn_42e540(idx), sets slot flag (+0x0c) to 0xFF, returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Entry {
    int a;
    int b;
    unsigned char flags8;
    unsigned char pad09[0x47];
    int buf0;
    int buf1;
    short s58;
    short s5a;
    short s5c;
    short s5e;
    short s60;
    short s62;
} Entry;

typedef struct VoiceSlot {
    Entry *entry;    /* +0x00 */
    int a5;          /* +0x04 */
    short a3;        /* +0x08 */
    short param;     /* +0x0a */
    short flag;      /* +0x0c */
    short a4;        /* +0x0e */
    int timestamp;   /* +0x10 */
} VoiceSlot;         /* sizeof == 0x14 */

extern int g_004c6538;
extern VoiceSlot g_00a37260[24];
extern int __fastcall fn_42e460(void);
extern void __fastcall fn_42e540(int idx);

int __fastcall t_42e850(Entry *entry, short param, short a3, short a4, int a5)
{
    int idx;

    if (entry->a == 0) {
        return 1;
    }

    idx = fn_42e460();
    if (idx == -1) {
        return 0;
    }

    if (entry->flags8 & 0x10) {
        param = 0x2e7;
    }

    g_00a37260[idx].param = param;
    g_00a37260[idx].timestamp = g_004c6538;
    g_00a37260[idx].a4 = a4;
    g_00a37260[idx].a5 = a5;
    g_00a37260[idx].a3 = a3;
    g_00a37260[idx].entry = entry;
    fn_42e540(idx);
    g_00a37260[idx].flag = 0xFF;

    return 1;
}
