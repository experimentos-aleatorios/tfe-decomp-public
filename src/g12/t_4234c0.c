/*
 * probes/r_4234c0/READABLE.c -- Clean C reconstruction of 0x004234C0 (149 B + 11 B align = 160 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004234C0..0x00423555 (TU 12). Direct callers: 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 *
 * SEMANTICS:
 * - Builds a "spawn" record (0x3a bytes, `SpawnRec`) for scene entity
 *   `g_00a30b5c[idx]`. If the slot is NULL the record is left untouched.
 * - type = 0x17 (spawn kind), back-pointer to the entity, state = 0, and the
 *   record's 0x36 world (unscaled) coordinate is copied from g_00a365fe.
 * - Position triple (x, y, z at 0x14/0x16/0x18, 16-bit deltas) is derived from
 *   the entity's fixed-point position: x = -(ent->x >> 8), y = ent->y >> 4,
 *   z = ent->z >> 8, then jittered with three calls to the RNG fn_418dd0():
 *   y -= rand() & 0x3f, x += (rand() & 7) + 8, z += (rand() & 7) + 8.
 *   (The source order of the two `add` jitters and the following stores is what
 *   MSVC 5.0 reorders in the target build.)
 * - Finally the record's 0x38 halfword is set to 10 and the 0x06/0x04
 *   halfwords are cleared.
 * - Calling convention: callee (__fastcall); `out` arrives in EDX, `idx` is
 *   the 2nd stack argument (0x8(%esp) in the target).
 *
 * GLOBALS / STRUCTS:
 * - `Entity`: fixed-point position triple at +0x200/+0x204/+0x208.
 * - `g_00a30b5c[]`: table of Entity pointers indexed by `idx`.
 * - `g_00a365fe`: 16-bit world coordinate source.
 * - `fn_418dd0()`: verified RNG helper (0x00418DD0).
 */

typedef struct Entity {
    unsigned char pad00[0x200];
    int x;                          /* 0x200 */
    int y;                          /* 0x204 */
    int z;                          /* 0x208 */
} Entity;

typedef struct SpawnRec {
    short type;                     /* 0x00 */
    unsigned char pad02[2];
    short field04;                  /* 0x04 */
    short field06;                  /* 0x06 */
    Entity *ent;                    /* 0x08 */
    int state;                      /* 0x0c */
    int field10;                    /* 0x10 */
    short dx;                       /* 0x14 */
    short dy;                       /* 0x16 */
    short dz;                       /* 0x18 */
    unsigned char pad1a[0x36 - 0x1a];
    short worldCoord;               /* 0x36 */
    short field38;                  /* 0x38 */
} SpawnRec;

extern Entity *g_00a30b5c[];
extern short g_00a365fe;

extern int __fastcall fn_418dd0(void);

void __fastcall t_4234c0(int unused, SpawnRec *out, int unused2, int idx)
{
    Entity *ent;

    ent = g_00a30b5c[idx];
    if (ent == 0)
        return;

    out->type = 0x17;
    out->ent = ent;
    out->state = 0;
    out->worldCoord = g_00a365fe;
    out->dx = -(ent->x >> 8);
    out->dy = ent->y >> 4;
    out->dz = ent->z >> 8;
    out->dy -= fn_418dd0() & 0x3f;
    out->dx += (fn_418dd0() & 7) + 8;
    out->dz += (fn_418dd0() & 7) + 8;
    out->field38 = 0xa;
    out->field06 = 0;
    out->field04 = 0;
}
