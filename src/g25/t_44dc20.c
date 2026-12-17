/*
 * probes/r_44dc20/cand.c -- Clean C reconstruction of 0x0044dc20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044dc20..0x0044dc95 (117 B code / 128 B span), TU 25.
 * - Semantics: Walks a stream of 4-byte command entries at g_004c652c[] using the read
 *   cursor g_004c6530. The repeat countdown g_00a2d4a4 is decremented while an entry is
 *   still being repeated; once it hits zero the cursor advances and fn_44db90() validates
 *   the new entry - on success the countdown is seeded from entry.b2 - 1 (the entry
 *   repeats) and the FOLLOWING entry's b3 byte is published to g_00a2d384, on failure the
 *   countdown stays as fn_44db90() left it and entry.b3 is published.
 * - Returns the entry's 16-bit command word (entry.w0), or 0 when the stream is absent.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct CmdEntry {
    unsigned short w0;
    unsigned char b2;
    unsigned char b3;
} CmdEntry; /* sizeof == 4 */

extern CmdEntry *g_004c652c;
extern int g_004c6530;
extern unsigned char g_00a2d4a4;
extern int g_00a2d384;

extern int __fastcall fn_44db90(void);

unsigned short __fastcall t_44dc20(void)
{
    CmdEntry *base;
    CmdEntry *entry;

    base = g_004c652c;
    if (base != 0) {
        if (g_00a2d4a4 == 0) {
            int idx;

            idx = g_004c6530 + 1;
            g_004c6530 = idx;
            entry = base + idx;
            if (fn_44db90() == 0) {
                g_00a2d4a4 = (unsigned char)(entry->b2 - 1);
            }
        } else {
            g_00a2d4a4 = (unsigned char)(g_00a2d4a4 - 1);
            entry = base + g_004c6530;
        }

        if (g_00a2d4a4 == 0) {
            g_00a2d384 = (unsigned int)entry[1].b3;
        } else {
            g_00a2d384 = (unsigned int)entry->b3;
        }
        return entry->w0;
    }

    return 0;
}
