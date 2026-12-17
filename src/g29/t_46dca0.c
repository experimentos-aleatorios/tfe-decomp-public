#include <math.h>
typedef struct IDirectSoundBufferLike IDirectSoundBufferLike;
typedef struct Obj3C Obj3C;
typedef struct SoundObj { unsigned int field_00,field_04,field_08,field_0c,field_10,field_14,field_18,field_1c,field_20,field_24,field_28,field_2c,field_30,field_34,field_38; IDirectSoundBufferLike *field_3c; unsigned int field_40,field_44,field_48; } SoundObj;
typedef struct This46BE80 { char pad[0x3C]; Obj3C *obj3C; } This46BE80;
extern unsigned short g_00a8424c;
extern int g_00a842a4;
extern int g_00a84474;
extern int g_00a84494;
extern SoundObj g_00a844a0;
extern int g_00a8673c;
extern const double g_004aa480;
extern int __fastcall fn_45e8a0(void);
extern int __fastcall fn_46be80(This46BE80 *self, void *param);
int __fastcall t_46dca0(void)
{
    int pos;
    double dt;
    int r;
    pos = g_00a8424c;
    dt = g_004aa480 / ((double)pos * g_00a842a4 * 2.0);
    r = fn_45e8a0();
    if (g_00a8673c != 0) {
        int cur;
        int delta;
        int acc;
        fn_46be80((This46BE80 *)&g_00a844a0, &pos);
        cur = pos;
        if (cur < g_00a84474) {
            delta = g_00a842a4 * 40 - g_00a84474 + cur;
        } else {
            delta = cur - g_00a84474;
        }
        acc = g_00a84494;
        g_00a84474 = cur;
        acc = acc + delta;
        g_00a84494 = acc;
        r = (int)((double)g_00a84494 * dt);
    }
    return r;
}
