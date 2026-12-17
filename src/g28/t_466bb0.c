/* PORT NOTES: reconstructed device-vertex setup; vtable calls via Dev. */
typedef struct Dev { void **vt; } Dev;

extern Dev *g_005e9cd0;
extern unsigned int g_005e9dc0;
extern unsigned int g_005e9dc4;
extern unsigned int g_0069e264;
extern unsigned int g_0069e268;
extern unsigned int g_0069e258;
extern unsigned int g_00694618[];
extern unsigned short g_0068d618[];
extern unsigned char g_005f1618[];

void __fastcall t_466bb0(void)
{
    unsigned int count;
    unsigned int cursor;
    unsigned int *src;
    unsigned int i;
    Dev *dev;

    count = g_0069e264;
    g_0069e268 = 0;
    if (count == 0) return;

    dev = g_005e9cd0;
    ((void (__stdcall *)(Dev *, unsigned int, unsigned int))dev->vt[23])(dev, 0x15, 2);
    dev = g_005e9cd0;
    ((void (__stdcall *)(Dev *, unsigned int, unsigned int))dev->vt[23])(dev, 0x13, g_005e9dc0);
    dev = g_005e9cd0;
    ((void (__stdcall *)(Dev *, unsigned int, unsigned int))dev->vt[23])(dev, 0x14, g_005e9dc4);
    dev = g_005e9cd0;
    ((void (__stdcall *)(Dev *, unsigned int, unsigned int))dev->vt[23])(dev, 1, 0);

    for (i = 0; i < g_0069e264; i++) {
        unsigned int v = g_00694618[i];
        g_0068d618[g_0069e268++] = (unsigned short)v;
        g_0068d618[g_0069e268++] = (unsigned short)(v + 1);
    }

    dev = g_005e9cd0;
    ((void (__stdcall *)(Dev *, unsigned int, unsigned int, void *, unsigned int, unsigned short *, unsigned int, unsigned int))dev->vt[30])(dev, 2, 3, g_005f1618, g_0069e258, g_0068d618, g_0069e268, 4);
}
