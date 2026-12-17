/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046be40 (TU 28, GAME), __fastcall(self).
 * - Queries DirectSound/COM interface at self->iface (+0x3c) vtbl[9] for status.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct ComIface46be40 {
    int (__stdcall **vtbl)(struct ComIface46be40 *, int *);
} ComIface46be40;

typedef struct Obj46be40 {
    unsigned char pad00[0x3c];
    ComIface46be40 *iface;
} Obj46be40;

extern int g_0079eec0;

int __fastcall t_46be40(Obj46be40 *self)
{
    int out;

    if (g_0079eec0 != 0) {
        ComIface46be40 *iface = self->iface;
        if (iface != 0) {
            if (iface->vtbl[9](iface, &out) == 0) {
                if ((unsigned int)out & 1)
                    return 1;
                return 3;
            }
        }
    }
    return 0;
}
