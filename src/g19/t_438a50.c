/*
 * probes/r_438a50/READABLE.c -- clean C reconstruction of 0x00438a50
 * (429 B code / 432 B span, TU 19 GAME, PC.EXE)
 *
 * PORT NOTES:
 * - Target: VA 0x00438a50..0x00438bfd, MSVC 5.0 SP3 CL 11.00.7022
 *   (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Inputs:  ecx(idx) = slot index into the 256-entry object table,
 *            edx(value) = object id (also the final tag word),
 *            stack args: word at [esp+0x18] -> variant A, word at [esp+0x1a]
 *            -> variant B.  Returns 1 when the slot was populated, 0 when the
 *            record was rejected and the slot tagged with 0xffff.
 * - Semantics: samples the level-interpolation record via fn_43b0f0, inspects
 *   its flag word together with the global input/key word (*g_004b5c58) to
 *   pick a spawn variant (r.x or r.y) for the 16-byte slot, stamps the tag and
 *   a pseudo-random phase (rand % 450), optionally a secondary random word,
 *   and — when the "angle" key bit is live — a pair of velocity components
 *   derived from a random angle through sin/cos-ish lookups
 *   (fn_40d010 / fn_40cff0 scaled by 145 >> 14).  Finally the slot is handed
 *   to fn_4388b0 for further initialisation.
 * - Globals: g_004b5c58 (pointer to key-state dword), g_00a2e0c0[]
 *   (256 x 16-byte object records, reused Entry16 storage).
 * - Verification: differing=0 over 432 B (429 code + 3 pad), 25 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct OutRec {
    unsigned int flags;   /* +0x00 sampled record flag word */
    unsigned int pad04;   /* +0x04 */
    short x;              /* +0x08 variant A */
    short y;              /* +0x0a variant B */
    unsigned int pad0c;   /* +0x0c */
} OutRec;                 /* sizeof == 0x10 */

typedef struct MoveRec {
    unsigned short tag;    /* +0x00 */
    unsigned short phase;  /* +0x02 */
    unsigned short kind;   /* +0x04 */
    unsigned short f06;    /* +0x06 */
    short dirX;            /* +0x08 */
    unsigned short f0a;    /* +0x0a */
    short dirY;            /* +0x0c */
    unsigned short f0e;    /* +0x0e */
} MoveRec;                 /* sizeof == 0x10 */

extern unsigned int *g_004b5c58;
extern MoveRec g_00a2e0c0[256];

extern void __fastcall fn_43b0f0(short value, OutRec *out);
extern int __fastcall fn_418d80(void);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern void __fastcall fn_4388b0(short idx);

short __fastcall t_438a50(short idx, short value)
{
    OutRec r;
    unsigned int keys;
    unsigned short angle;

    fn_43b0f0(value, &r);
    keys = *g_004b5c58;

    if (keys & 0x100) {
        if (!(r.flags & 0x200000)) {
            g_00a2e0c0[idx].tag = -1;
            return 0;
        }
        if (r.flags & 0x4000) {
            g_00a2e0c0[idx].kind = r.x;
        } else if (r.flags & 0x1000) {
            g_00a2e0c0[idx].kind = r.y;
        } else {
            g_00a2e0c0[idx].tag = -1;
            return 0;
        }
    } else {
        if (r.flags & 0x202000) {
            g_00a2e0c0[idx].tag = -1;
            return 0;
        }
        if (r.flags & 0x4000) {
            g_00a2e0c0[idx].kind = r.x;
        } else if (r.flags & 0x1000) {
            g_00a2e0c0[idx].kind = r.y;
        } else {
            g_00a2e0c0[idx].tag = -1;
            return 0;
        }
    }

    g_00a2e0c0[idx].tag = value;
    g_00a2e0c0[idx].phase = (unsigned short)(fn_418d80() % 450);

    if (*g_004b5c58 & 0xC0)
        g_00a2e0c0[idx].f06 = (unsigned short)fn_418d80();

    if (*g_004b5c58 & 0x20) {
        angle = (unsigned short)fn_418d80();
        g_00a2e0c0[idx].dirX = (short)((fn_40d010(angle) * 145) >> 14);
        g_00a2e0c0[idx].dirY = (short)((fn_40cff0(angle) * 145) >> 14);
        g_00a2e0c0[idx].f0a = 0;
        g_00a2e0c0[idx].f06 = 0;
    }

    fn_4388b0(idx);
    return 1;
}
