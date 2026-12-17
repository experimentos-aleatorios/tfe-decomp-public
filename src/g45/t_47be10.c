/*
 * probes/r_47be10/cand.c -- Clean C reconstruction of 0x0047be10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047be10 (327 B, TU 45, GAME).
 * - Semantics: Parses a WAVE "fmt " chunk from the global stream cursor
 *   g_00a7b3d8 into a wave format struct. Validates RIFF/WAVE and fmt
 *   markers (accepting byte-swapped variants), reads PCM fields, rejects
 *   non-PCM format with error 0x13, skips extra fmt bytes, then calls
 *   fn_47bd70 to parse the data chunk.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct WaveFmt {
    int sampleRate;         /* +0x00 */
    char pad04[8];
    int blockAlign;         /* +0x0c */
    int formatTag;          /* +0x10 */
    int channels;           /* +0x14 */
    char pad18[4];
    int byteRate;           /* +0x1c */
    int bitsPerSample;      /* +0x20 */
} WaveFmt;

extern unsigned char *g_00a7b3d8;
extern const char g_004c02b8[]; /* "Unrecognized wave format %d" */

extern unsigned int __fastcall fn_47e060(unsigned char *p);
extern unsigned short __fastcall fn_47e050(unsigned char *p);
extern void __cdecl fn_45b2b0(int code, const char *fmt, ...);
extern short __fastcall fn_47bd70(WaveFmt *fmt);

short __fastcall t_47be10(WaveFmt *wf)
{
    unsigned int tag;
    int chunkSize;
    int fmtTag;
    unsigned char *p;

    tag = fn_47e060(g_00a7b3d8);
    g_00a7b3d8 += 4;
    if (tag == 0x45564157u) {
    } else if (tag != 0x57415645u) {
        return 0;
    }
    {
        tag = fn_47e060(g_00a7b3d8);
        g_00a7b3d8 += 4;
        if (tag == 0x20746d66u || tag == 0x666d7420u) {
            chunkSize = (int)fn_47e060(g_00a7b3d8);
            g_00a7b3d8 += 4;
            if (chunkSize >= 16) {
                fmtTag = (short)fn_47e050(g_00a7b3d8);
                wf->formatTag = fmtTag;
                if (fmtTag != 1) {
                    fn_45b2b0(0x13, g_004c02b8, fmtTag);
                    return 0;
                }

                g_00a7b3d8 += 2;
                wf->channels = (short)fn_47e050(g_00a7b3d8);
                g_00a7b3d8 += 2;

                wf->sampleRate = (short)fn_47e060(g_00a7b3d8);
                g_00a7b3d8 += 4;

                wf->byteRate = (int)fn_47e060(g_00a7b3d8);
                g_00a7b3d8 += 4;

                wf->blockAlign = (short)fn_47e050(g_00a7b3d8);
                g_00a7b3d8 += 2;

                wf->bitsPerSample = (short)fn_47e050(g_00a7b3d8);
                ++g_00a7b3d8;
                ++g_00a7b3d8;
                g_00a7b3d8 += chunkSize - 16;
                return fn_47bd70(wf);
            }
        }
    }
    return 0;
}
