/*
 * src/g18/t_435530.c -- Clean A+ C reconstruction of 0x00435530 (624 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435530..0x004357a0 (TU 18, GAME, 622 B code / 624 B span).
 * - __fastcall(Obj435530 *obj<ecx>), returns short (1 if obj->f309 is active, else 0).
 * - Updates combo/input state machine in ComboState g_00a37220 (0x00a37220..0x00a37239)
 *   and advances/clears active combo entries in T435450Entry g_004b36e8[] (two 18-entry
 *   banks selected by obj->f2f2 >= 2).
 * - BREAKTHROUGH: Wrapping 0x00a37220..0x00a37238 in a typed ComboState struct avoids
 *   MSVC 5.0 CSE across the word compare and byte load of g_00a37220.next_move (+0x10).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct Obj435530 {
    unsigned char pad0[0x248];
    unsigned char f248;
    unsigned char pad249[0x4b];
    unsigned int  flags294;
    unsigned char pad298[0x50];
    unsigned char f2e8;
    unsigned char pad2e9[0x09];
    unsigned char f2f2;
    unsigned char pad2f3[0x15];
    unsigned char f308;
    unsigned char f309;
} Obj435530;

typedef struct T435450Entry {
    short w0;
    short w2;
    int   slots[3];
    short w10;
    short w12;
} T435450Entry;

typedef struct ComboState {
    int   buttons;    /* +0x00 (0x00a37220) */
    short bit_count;  /* +0x04 (0x00a37224) */
    short active;     /* +0x06 (0x00a37226) */
    short pending;    /* +0x08 (0x00a37228) */
    short cur_idx;    /* +0x0a (0x00a3722a) */
    short match_idx;  /* +0x0c (0x00a3722c) */
    short prev_move;  /* +0x0e (0x00a3722e) */
    short next_move;  /* +0x10 (0x00a37230) */
    short step;       /* +0x12 (0x00a37232) */
    short ready;      /* +0x14 (0x00a37234) */
    short state;      /* +0x16 (0x00a37236) */
    short count;      /* +0x18 (0x00a37238) */
} ComboState;

extern int          g_004c64c0;
extern ComboState   g_00a37220;
extern T435450Entry g_004b36e8[];

extern int  __fastcall fn_4354f0(unsigned int flags);
extern int  __fastcall fn_435450(Obj435530 *obj, int edx, int arg);
extern void __fastcall fn_4353c0(void);
extern void __fastcall fn_435220(unsigned char cl, unsigned char dl);

short __fastcall t_435530(Obj435530 *obj)
{
    short axv;
    int edi;
    int ebx;
    unsigned char al;
    unsigned int flags;

    edi = 0;
    if (!(obj->f2e8 & 0x80)) {
        al = obj->f309;
        if (al != 0x35 && al != 0x37 && al != 0x34 && al != 0x36) {
            flags = obj->flags294;
            if (!(flags & 0x1000) && !(obj->f248 & 0x20)) {
                axv = (short)fn_4354f0((unsigned int)g_004c64c0);
                if (axv >= g_00a37220.bit_count) {
                    if (g_00a37220.active != 0) {
                        g_00a37220.pending = 1;
                        g_00a37220.buttons = g_004c64c0;
                    }
                } else {
                    edi = 1;
                    g_00a37220.active = (short)edi;
                }

                g_00a37220.bit_count = axv;
                if (axv <= 0)
                    g_00a37220.bit_count = 1;

                ebx = 2;
                if ((short)edi != 0) {
                    if (g_00a37220.pending != 0) {
                        short a36 = g_00a37220.state;
                        if (a36 != (short)ebx) {
                            if (a36 == 0) {
                                g_00a37220.prev_move = (short)(unsigned short)(unsigned char)obj->f309;
                            }
                            if (g_00a37220.step != 0) {
                                short res = (short)fn_435450(obj, g_00a37220.buttons, (int)g_00a37220.cur_idx);
                                if (res == 0) {
                                    if (g_00a37220.state == 1) {
                                        g_00a37220.state = (short)ebx;
                                    }
                                }
                            } else {
                                short i;
                                short res;
                                i = 0;
                                while (1) {
                                    res = (short)fn_435450(obj, g_00a37220.buttons, (int)i);
                                    if (res != 0)
                                        break;
                                    i++;
                                    if (i >= 0x12)
                                        break;
                                }
                                if (i == 0x12) {
                                    if (g_00a37220.state == 1) {
                                        g_00a37220.state = (short)ebx;
                                    }
                                }
                            }
                        }
                        g_00a37220.pending = 0;
                    }
                }

                flags = obj->flags294;
                if ((flags & 0x8000) || (flags & 0x10)) {
                    if (g_00a37220.next_move != 0) {
                        unsigned char al2;
                        int t;
                        int idx;

                        al2 = obj->f2f2;
                        obj->f309 = (unsigned char)g_00a37220.next_move;
                        t = (al2 < 2) ? 0 : 1;
                        idx = (int)g_00a37220.match_idx + t * 18;
                        g_004b36e8[idx].w12 = 0;
                        flags = obj->flags294;
                        flags &= 0xFFFFFFE7;
                        obj->f308 = 0x7f;
                        obj->flags294 = flags;
                        g_00a37220.count = (short)(g_00a37220.count + 1);
                    } else {
                        fn_4353c0();
                    }
                }

                {
                    unsigned char dl2 = obj->f2f2;
                    int baseIdx = (dl2 < 2) ? 0 : 1;
                    unsigned short target;
                    T435450Entry *p;
                    short i;

                    g_00a37220.next_move = 0;
                    target = (unsigned short)(unsigned char)obj->f309;
                    p = &g_004b36e8[baseIdx * 18];
                    for (i = 0; i < 0x12; i++, p++) {
                        if (p->w0 == (short)target || p->w2 == (short)target) {
                            if (p->w12 != 0) {
                                g_00a37220.next_move = p->w10;
                                g_00a37220.match_idx = (short)i;
                                g_00a37220.ready = 1;
                                fn_435220(obj->f309, (unsigned char)g_00a37220.count);
                                fn_435220((unsigned char)g_00a37220.next_move, (unsigned char)((unsigned char)g_00a37220.count + 1));
                                break;
                            }
                        }
                    }
                }

                al = obj->f309;
                return (al != 0 && al != 0x7f);
            }
        }
    }
    return 0;
}
