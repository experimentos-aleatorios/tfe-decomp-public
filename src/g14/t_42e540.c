/*
 * probes/r_42e540/cand.c -- Clean C reconstruction of 0x0042e540
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e540..0x0042e5b3 (115 B code / 128 B span).
 * - Semantics: builds a 0x40-byte VoiceArg on stack from a 0x14-stride voice
 *   table at 0x00a37260 indexed by sign-extended CX, then calls fn_457f30.
 * - Table entry (0x14): +0x00 int* dereferenced for ptr_1c, +0x0a short for
 *   field_14. Disasm uses i*20 base-offset addressing from g_00a37260.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct VoiceArg {
    unsigned int mask;          /* 0x00 */
    unsigned int flags;         /* 0x04 */
    short field_08;             /* 0x08 */
    short field_0a;             /* 0x0a */
    unsigned char pad_0c[0x08]; /* 0x0c */
    short field_14;             /* 0x14 */
    short field_16;             /* 0x16 */
    unsigned char pad_18[4];    /* 0x18 */
    void *ptr_1c;               /* 0x1c */
    int field_20_pad;           /* 0x20 */
    int field_24;               /* 0x24 */
    int field_28;               /* 0x28 */
    int field_2c;               /* 0x2c */
    short field_30;             /* 0x30 */
    short field_32;             /* 0x32 */
    short field_34;             /* 0x34 */
    short field_36;             /* 0x36 */
    short field_38;             /* 0x38 */
    short field_3a;             /* 0x3a */
    unsigned char pad_3c[4];    /* 0x3c */
} VoiceArg;

typedef struct VoiceEntry {
    int *a;                 /* 0x00 */
    int b;                  /* 0x04 */
    short field8;           /* 0x08 */
    short s58;              /* 0x0a */
    unsigned char pad0c[8]; /* 0x0c */
} VoiceEntry; /* sizeof == 0x14 */

extern VoiceEntry g_00a37260[];
extern void __fastcall fn_457f30(VoiceArg *arg);

void __fastcall t_42e540(short idx)
{
    VoiceArg arg;
    int i;
    int one;

    i = (int)idx;
    one = 1;
    arg.flags = 0xff90u;
    arg.mask = (unsigned int)one << i;
    arg.field_14 = g_00a37260[i].s58;
    arg.ptr_1c = (void *)*g_00a37260[i].a;
    arg.field_24 = one;
    arg.field_28 = one;
    arg.field_2c = 3;
    arg.field_30 = 0;
    arg.field_32 = 0;
    arg.field_34 = 0;
    arg.field_36 = 0;
    arg.field_38 = 0xf;
    fn_457f30(&arg);
}
