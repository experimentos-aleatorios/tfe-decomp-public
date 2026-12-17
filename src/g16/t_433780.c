#include <windows.h>
/*
 * PORT NOTES:
 * - PC.EXE @ 0x00433780 (346 B code / 352 B span, TU 16, __fastcall, leaf).
 * - Updates palette indices across up to 48 masked mesh parts.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

struct Elem14 {
    unsigned char pad00[0x0e];
    unsigned short f0e;
    unsigned char pad10[3];
    unsigned char f13;
};

struct Elem18 {
    unsigned char pad00[0x14];
    unsigned short f14;
    unsigned short f16;
};

struct Mesh433780 {
    unsigned char f00;
    unsigned char f01;
    unsigned char pad02[3];
    unsigned char f05;
    unsigned char pad06[0x0e];
    struct Elem14 *arr14;
    struct Elem18 *arr18;
};

struct Part433780 {
    unsigned char pad00[0x38];
    struct Mesh433780 *mesh;
};

struct Obj433780 {
    unsigned char pad00[0x30];
    struct Part433780 *parts[48];
    short masks[48];
    unsigned char pad150[0xec];
    unsigned short *f23c;
    unsigned short *f240;
    unsigned char pad244[0xae];
    unsigned char f2f2;
};

extern unsigned short *g_00a31194[];
extern unsigned short *g_00a3123c[];

void __fastcall t_433780(struct Obj433780 *obj, unsigned int arg1, unsigned int arg2)
{
    unsigned short *pal;
    unsigned char flag;
    int i;

    if (obj->f240 != 0 && obj->f23c != 0) {
        flag = 0x20;
        pal = (arg1 == 0x4000) ? obj->f23c : obj->f240;
    } else {
        flag = 0;
        if (arg1 == 0x4000) {
            pal = g_00a31194[obj->f2f2];
        } else {
            pal = g_00a3123c[obj->f2f2];
        }
    }

    for (i = 0; i < 48; i++) {
        struct Part433780 *part = obj->parts[i];
        if (part != 0 && (obj->masks[i] & arg1) && !(obj->masks[i] & arg2)) {
            struct Mesh433780 *mesh;
            struct Elem14 *p;
            struct Elem18 *q;
            unsigned char f;
            int j;

            mesh = part->mesh;
            f = mesh->f05;
            if (arg1 == 0x4000) {
                if ((f & 0x20) == flag && (f & 0x08)) {
                    continue;
                }
                f |= 0x08;
                mesh->f05 = f;
            } else {
                if ((f & 0x20) == flag && !(f & 0x08)) {
                    continue;
                }
                f &= ~0x08;
                mesh->f05 = f;
            }
            q = mesh->arr18;
            mesh->f05 = (f & ~0x20) | flag;
            p = mesh->arr14;

            for (j = 0; j < mesh->f00; j++, p++) {
                p->f0e = pal[p->f13];
            }
            for (j = 0; j < mesh->f01; j++, q++) {
                q->f14 = pal[q->f16];
            }
        }
    }
}
