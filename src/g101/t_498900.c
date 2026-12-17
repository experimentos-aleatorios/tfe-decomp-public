/*
 * probes/r_498900/READABLE.c -- Clean C reconstruction of 0x00498900 (508 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498900..0x00498b00 (TU 101, GAME).
 * - Semantics: encode_mcu_AC_refine (IJG libjpeg jcphuff). Syncs output
 *   cursor/count from cinfo->dest (+0x14) into entropy (+0x164), emits
 *   restart marker if due via fn_498560, pre-computes |coeff| >> Al into
 *   absvalues[64] while tracking last non-zero index EOB, then emits
 *   ZRL/EOBRUN/correction bits via fn_498620/fn_498520/fn_498410/fn_498680.
 *   Updates EOBRUN/BE and restart countdown on exit.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 512/512 B (508 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Dest498900 {
    int next_output_byte;
    int free_in_buffer;
} Dest498900;

typedef struct Buf498900 {
    char pad0[0x10];
    int  field_10;      /* 0x10 */
    int  field_14;      /* 0x14 */
    char pad18[0x1c];
    int  field_34;      /* 0x34 */
    int  field_38;      /* 0x38 */
    int  field_3c;      /* 0x3c */
    char *buf;          /* 0x40 */
    int  field_44;      /* 0x44 */
    int  field_48;      /* 0x48 */
} Buf498900;

typedef struct Ctx498900 {
    char pad0[0x14];
    Dest498900 *dest;   /* 0x14 */
    char pad18[0xa8];
    int  restart_interval; /* 0xc0 */
    char padc4[0x70];
    int  Ss;            /* 0x134 */
    int  Se;            /* 0x138 */
    char pad13c[4];
    int  Al;            /* 0x140 */
    char pad144[0x20];
    Buf498900 *entropy; /* 0x164 */
} Ctx498900;

extern int g_004aad98[64];

extern void __fastcall fn_498410(Buf498900 *s, int flag, int param);
extern void __fastcall fn_498520(Buf498900 *obj, int index, int subindex);
extern void __fastcall fn_498560(Buf498900 *s, int param);
extern void __fastcall fn_498620(Buf498900 *s);
extern void __fastcall fn_498680(Buf498900 *obj, const char *str, unsigned int len);

int __fastcall t_498900(Ctx498900 *cinfo, short **MCU_data)
{
    int Se = cinfo->Se;
    Buf498900 *entropy = cinfo->entropy;
    int Al = cinfo->Al;
    short *block;
    int absvalues[64];
    int EOB;
    int k;
    int temp;
    char *BR_buffer;
    int r;
    unsigned int BR;

    entropy->field_10 = cinfo->dest->next_output_byte;
    entropy->field_14 = cinfo->dest->free_in_buffer;

    if (cinfo->restart_interval != 0 && entropy->field_44 == 0)
        fn_498560(entropy, entropy->field_48);

    block = *MCU_data;
    EOB = 0;

    for (k = cinfo->Ss; k <= Se; k++) {
        temp = block[g_004aad98[k]];
        if (temp < 0)
            temp = -temp;
        temp >>= Al;
        absvalues[k] = temp;
        if (temp == 1)
            EOB = k;
    }

    r = 0;
    BR = 0;
    {
        int be = entropy->field_3c;
        BR_buffer = entropy->buf + be;
    }

    for (k = cinfo->Ss; k <= Se; k++) {
        if ((temp = absvalues[k]) == 0) {
            r++;
            continue;
        }

        while (r > 15 && k <= EOB) {
            fn_498620(entropy);
            fn_498520(entropy, entropy->field_34, 0xf0);
            r -= 16;
            fn_498680(entropy, BR_buffer, BR);
            BR_buffer = entropy->buf;
            BR = 0;
        }

        if (temp > 1) {
            BR_buffer[BR++] = (char)(temp & 1);
            continue;
        }

        fn_498620(entropy);
        fn_498520(entropy, entropy->field_34, (r << 4) + 1);
        fn_498410(entropy, (block[g_004aad98[k]] >= 0) ? 1 : 0, 1);
        fn_498680(entropy, BR_buffer, BR);
        BR_buffer = entropy->buf;
        BR = 0;
        r = 0;
    }

    if (r > 0 || BR > 0) {
        entropy->field_38++;
        entropy->field_3c += BR;
        if (entropy->field_38 == 0x7fff || (unsigned int)entropy->field_3c > 0x3a9)
            fn_498620(entropy);
    }

    cinfo->dest->next_output_byte = entropy->field_10;
    cinfo->dest->free_in_buffer = entropy->field_14;

    if (cinfo->restart_interval != 0) {
        if (entropy->field_44 == 0) {
            entropy->field_44 = cinfo->restart_interval;
            entropy->field_48 = (entropy->field_48 + 1) & 7;
        }
        entropy->field_44--;
    }

    return 1;
}
