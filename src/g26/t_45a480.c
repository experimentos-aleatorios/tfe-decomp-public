/*
 * probes/r_45a480/cand.c -- Clean C reconstruction of 0x0045a480
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a480..0x0045a550 (205 B code / 208 B span)
 * - Semantics: Enumerates display devices, picks highest-scoring device,
 *   selects a mode with width <= 640 (0x280) and applies it.
 * - Frame: 0xC8 bytes; device iterator overlaps ModeInfo at +4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ModeEntry {
    int width;
    int field4;
    int field8;
} ModeEntry; /* sizeof == 0x0c */

typedef struct ModeInfo {
    int count;
    ModeEntry entries[6];
} ModeInfo; /* sizeof == 0x4c */

typedef struct Frame {
    int first;
    ModeInfo info;
    char pad[0xC8 - 4 - 0x4C];
} Frame; /* sizeof == 0xC8 */

extern int g_00546af4;

extern int __fastcall fn_459e80(void *buf);
extern int __fastcall fn_459e90(void *buf);
extern int __fastcall fn_459ea0(int dev);
extern int __fastcall fn_459ec0(int dev);
extern void __fastcall fn_459f00(int dev, ModeEntry *entries, ModeInfo *info, int maxCount);
extern void __fastcall fn_459f40(int dev, int index);

int __fastcall t_45a480(void)
{
    Frame frame;
    int best;
    int dev;

    best = -1;
    dev = fn_459e80(&frame);
    fn_459ec0(frame.first);
    g_00546af4 = frame.first;
    if (dev != 0) {
        do {
            int score = fn_459ec0(frame.first);
            if (score > best) {
                g_00546af4 = frame.first;
            }
            best = score;
        } while (fn_459e90(&frame));
    }

    if (fn_459ea0(g_00546af4) == 0) {
        return 0;
    }

    fn_459f00(g_00546af4, frame.info.entries, &frame.info, 6);

    best = 0;
    if (fn_459ec0(g_00546af4) != 1) {
        int count = frame.info.count;
        int j;
        for (j = 0; j < count; j++) {
            if (frame.info.entries[j].width <= 0x280) {
                best = j;
            }
        }
    }

    fn_459f40(g_00546af4, best);
    return 1;
}
