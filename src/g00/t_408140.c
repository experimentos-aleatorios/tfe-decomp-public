/*
 * probes/r_408140/READABLE.c -- clean C reconstruction of PC.EXE 0x00408140
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00408140..0x004081fd (TU 0; 190 B of code + 2 B of
 *   alignment padding).  Leaf function: no callees, no IAT imports, no strings.
 * - Semantics: appends one 10-byte record to each of two parallel record
 *   queues and advances the matching write cursor; always returns 1.
 * - Inputs: eight 16-bit values, __fastcall (a,b arrive in ECX/EDX, c..h are
 *   pushed, hence "ret $0x18"):
 *       a,b,c,d -> queue1 record fields v0..v3
 *       e,f,g,h -> queue2 record fields v0..v3
 * - Globals: g_00a69368 is the single state block at 0x00a69368:
 *       +0x0000  int  queue2Count (0x00a69368)
 *       +0x0004  int  queue1Count (0x00a6936c)
 *       +0x0008  Rec  queue2[200]  (0x00a69370)
 *       +0x07d8  Rec  queue1[1000] (0x00a69b40)
 *     A Rec is four 16-bit values plus two bytes of tail padding, i.e. a
 *     10-byte stride; only the four leading fields are ever written.  The
 *     extent of queue1 past the last observed byte is not derivable from this
 *     function and is modelled as 1000 records.
 *   The cursors live inside the same object as the queues, so a queue write
 *   may clobber them: MSVC re-reads a cursor after every store, exactly as
 *   the original does.  Splitting the cursors into standalone globals lets
 *   the optimizer hoist them and no longer matches the original bytes.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Rec {
    short v0;
    short v1;
    short v2;
    short v3;
    short pad; /* tail padding: record stride is 10 bytes */
} Rec; /* sizeof == 10 */

typedef struct State {
    int queue2Count;
    int queue1Count;
    Rec queue2[200];
    Rec queue1[1000];
} State;

extern State g_00a69368;

int __fastcall t_408140(short a, short b, short c, short d,
                        short e, short f, short g, short h)
{
    g_00a69368.queue1[g_00a69368.queue1Count].v0 = a;
    g_00a69368.queue1[g_00a69368.queue1Count].v1 = b;
    g_00a69368.queue1[g_00a69368.queue1Count].v2 = c;
    g_00a69368.queue1[g_00a69368.queue1Count].v3 = d;
    ++g_00a69368.queue1Count;

    g_00a69368.queue2[g_00a69368.queue2Count].v0 = e;
    g_00a69368.queue2[g_00a69368.queue2Count].v1 = f;
    g_00a69368.queue2[g_00a69368.queue2Count].v2 = g;
    g_00a69368.queue2[g_00a69368.queue2Count].v3 = h;
    ++g_00a69368.queue2Count;

    return 1;
}
