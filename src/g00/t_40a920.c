/*
 * src/g00/t_40a920.c -- Clean C reconstruction of 0x0040a920 (895 B code / 896 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a920..0x0040ac9f (TU 0, GAME).
 * - __fastcall, takes Entity* in ecx, returns int. Callee-saved ebx, esi.
 * - Semantics: Complex entity state machine update; early-outs on null entity / zero g_00a371da / flagged entity; dispatches to several sibling helpers.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entity {
    char pad0[0x248];
    unsigned int flags248;
    unsigned int flags24c;
    char pad250[0x294 - 0x250];
    unsigned int flags294;
    char pad298[0x2c0 - 0x298];
    short counter2c0;
    char pad2c2[0x2e8 - 0x2c2];
    unsigned short flags2e8;
    char pad2ea[0x2ec - 0x2ea];
    unsigned char byte2ec;
    char pad2ed[0x2f1 - 0x2ed];
    unsigned char byte2f1;
    unsigned char byte2f2;
    char pad2f3[0x302 - 0x2f3];
    unsigned char byte302;
    unsigned char byte303;
    unsigned char byte304;
    unsigned char byte305;
    unsigned char byte306;
    unsigned char byte307;
    unsigned char byte308;
    unsigned char byte309;
    unsigned char byte30a;
} Entity;

extern int g_004c64c0;
extern unsigned char g_00a366d8;
extern short g_00a371da;

extern void __fastcall fn_4096c0(void *p);
extern int __fastcall fn_40a340(Entity *self);
extern int __fastcall fn_40a3f0(void *obj);
extern unsigned char __fastcall fn_40a5f0(Entity *self);
extern unsigned char __fastcall fn_40a760(Entity *self);
extern unsigned char __fastcall fn_40a7f0(Entity *self);
extern void __fastcall fn_40a900(void);
extern int __fastcall fn_415c60(void *self);
extern void __fastcall fn_4353c0(void);
extern int __fastcall fn_448a30(int ecx);
extern void __fastcall fn_44c210(void *self);
extern void __fastcall fn_44c2e0(void *self);
extern void __fastcall fn_44c400(Entity *self);
extern void __fastcall fn_44c520(Entity *self);
extern int __fastcall fn_44c5f0(void *self);
extern int __fastcall fn_44c730(void *self);

int __fastcall t_40a920(Entity *esi)
{
    unsigned char al, cl;

    if (esi == 0) return 1;
    if (g_00a371da == 0) return 1;

    if (esi->flags248 & 0x780000) {
        g_004c64c0 = 0;
        return 1;
    }

    if (fn_40a7f0(esi)) return 1;

    fn_40a900();

    if (!(esi->flags2e8 & 0x80)) {
        if (fn_448a30(0xd)) {
            esi->byte302 = 1;
        } else if (fn_448a30(0xe)) {
            esi->byte302 = 2;
        } else {
            esi->byte302 = 0;
            fn_4096c0(esi);
        }
    }

    if (fn_40a760(esi)) return 1;
    if (fn_40a5f0(esi)) return 1;

    if (esi->flags248 & 0x0200) {
        fn_44c210(esi);
    }
    if (esi->flags248 & 0x0100) {
        fn_44c2e0(esi);
    }
    if (esi->flags248 & 0x80) {
        fn_44c520(esi);
        g_004c64c0 = 0;
        return 1;
    }
    if (esi->flags24c & 0x10000000) {
        fn_44c400(esi);
        return 1;
    }

    al = esi->byte2ec;
    if (al != 0) {
        if (al < 4) return 1;
        if (fn_40a340(esi)) {
            esi->byte305 = 0x1e;
            esi->byte309 = 0;
            return 1;
        } else {
            esi->byte305 = 0x1f;
            esi->byte309 = 0;
            return 1;
        }
    }

    cl = esi->byte305;
    if (cl == 0x10 || cl == 0x11 || cl == 0x13 || cl == 0x1c || cl == 0x1d || cl == 0x22 || cl == 0x23) return 1;

    if (esi->byte2f2 < 2) {
        al = esi->byte309;
        if (al == 0x3c || al == 0x3d || al == 0x38 || al == 0x39 || al == 0x3e || al == 0x3f || al == 0x3a || al == 0x3b) return 1;
    }

    al = esi->byte309;
    if (al == 0x35 || al == 0x37 || al == 0x34 || al == 0x36) return 1;

    if (esi->byte2f1 == 0 && !(esi->flags294 & 0x1000) && !(esi->flags248 & 0x20) &&
        cl != 2 && cl != 3 && cl != 6 && cl != 7 && cl != 9 && cl != 0x1b) {
        if (fn_448a30(0x1e)) {
            if (!(esi->flags24c & 0x80400000)) {
                if (esi->byte309 != 0x49) {
                    esi->byte305 = 0;
                    esi->byte306 = 0x7f;
                    esi->byte309 = 0x49;
                    esi->byte308 = 0x7f;
                }
                esi->flags2e8 |= 0x80;
                fn_4353c0();
                g_00a366d8 = 0;
                return 1;
            }
        }
        if (esi->byte309 == 0x49) {
            esi->byte305 = 0;
            esi->byte306 = 0x7f;
            esi->byte309 = 0;
            esi->byte308 = 0x7f;
            g_00a366d8 = 0;
        }
        esi->flags2e8 &= ~0x80;
        switch (fn_40a3f0(esi)) {
        case 1:
            break;
        case 2:
            if (esi->byte2f2 < 2) return 1;
            break;
        }
    }

    if (esi->counter2c0 > 0x32) {
        if (fn_448a30(0x11)) {
            if (!(esi->flags294 & 0x08)) {
                if (fn_44c730(esi)) return 1;
                if (fn_44c5f0(esi)) return 1;
            }
        }
        if (fn_448a30(0x1f)) {
            if (fn_415c60(esi)) {
                esi->byte306 = 0;
                esi->byte305 = 0;
                esi->byte309 = 0x51;
                return 1;
            }
        }
    }
    return 0;
}
