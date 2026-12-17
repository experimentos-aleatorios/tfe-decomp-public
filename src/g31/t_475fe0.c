/* PORT NOTES: GIF image loader. Reads a 13-byte GIF header from g_00a81c40,
   validates it, copies the palette, then walks the block stream ('!', ',', ';')
   decoding image descriptors and building a Raster. Loop is do/while(!done). */

extern unsigned char *g_00a81c40;
extern int g_00a7fc24;
extern int g_00a7fc28;
extern unsigned char *g_00a7b418;

extern const char g_004b6974[];
extern const char g_004bdbfc[];
extern const char g_004bdc24[];
extern const char g_004bdc40[];

typedef struct Raster {
    unsigned int size;
    int width;
    int height;
    void *pixels;
    unsigned int field10;
    int unknown14[2];
    unsigned int depth;
    int owned;
    int unknown24;
    int unknown28;
    int pixelFormat;
    int unknown30[2];
} Raster;

extern int __cdecl fn_49cb40(const char *s1, const char *s2, int n);
extern int __cdecl fn_45b2b0(int a1, const char *a2, ...);
extern Raster *__fastcall fn_45d6d0(Raster **ppPrev, int width, int height, unsigned int depth, unsigned int flags);
extern void __fastcall fn_45e770(Raster *r);
extern int __fastcall fn_483ac0(int a, int b);
extern void __fastcall fn_45e7e0(Raster *r);
void *__cdecl memcpy(void *dst, const void *src, unsigned int n);

Raster *__fastcall t_475fe0(Raster **ppPrev, Raster *existing, int flags)
{
    unsigned char pal[3072];
    unsigned char buf[13];
    int status;
    int done;
    Raster *res;
    int c;
    int i;
    int n;
    int w;
    int h;

    status = 0;
    memcpy(buf, g_00a81c40, 13);
    g_00a81c40 += 13;

    if (fn_49cb40((const char *)buf, g_004b6974, 3) != 0 ||
        buf[3] < '0' || buf[3] > '9' ||
        buf[4] < '0' || buf[4] > '9' ||
        buf[5] < 'A' || buf[5] > 'z')
        fn_45b2b0(0, g_004bdc40);

    g_00a7fc24 = 1 << ((buf[10] & 0x0f) + 1);
    if (!(buf[10] & 0x80))
        fn_45b2b0(0, g_004bdc24);

    n = g_00a7fc24 * 3;
    memcpy(pal, g_00a81c40, n);
    g_00a81c40 += n;

    res = (Raster *)ppPrev;
    done = 0;
    do {
        c = *g_00a81c40++;
        switch (c) {
        case '!':
            g_00a81c40++;
            while ((c = *g_00a81c40++) > 0)
                g_00a81c40 += c;
            break;
        case ',':
            for (i = 0; i < 9; i++) {
                c = *g_00a81c40++;
                if (c < 0) {
                    status = -1;
                    break;
                }
                buf[i] = c;
            }
            if (c & 0x40)
                fn_45b2b0(0, g_004bdbfc);
            if (status < 0) {
                done = 1;
                break;
            }
            w = (buf[5] << 8) | buf[4];
            h = (buf[7] << 8) | buf[6];
            res = existing;
            if (res == 0) {
                res = fn_45d6d0(ppPrev, w, h, 8, flags);
                if (res == 0)
                    break;
            }
            fn_45e770(res);
                g_00a7b418 = res->pixels;
                g_00a7fc28 = 0;
            status = fn_483ac0(res->width, res->size);
            done = 1;
            fn_45e7e0(res);
            break;
        case ';':
            done = 1;
            status = 0;
            break;
        default:
            status = -1;
            done = 1;
            break;
        }
    } while (!done);

    return res;
}
