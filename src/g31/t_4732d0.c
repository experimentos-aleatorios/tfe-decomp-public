/* PORT NOTES: __fastcall(ecx=self, edx=newFmt). Returns 1/0. switch bpp */
typedef struct BmapInfo {
    int depth; int redShift; int redBits; int redMask;
    int blueShift; int blueBits; int blueMask;
    int greenShift; int greenBits; int greenMask;
    int alphaShift; int alphaBits; int alphaMask;
} BmapInfo;
typedef struct BmapObj {
    int rowStride; int width; int height; unsigned char *row;
    char pad10[0x1c]; void *format;
} BmapObj;
extern const char g_004bd768[];
extern int __cdecl fn_45b2b0(int code, const char *msg);
extern void __fastcall fn_45e770(BmapObj *obj);
extern void __fastcall fn_45e7e0(BmapObj *obj);
extern void __fastcall fn_472450(BmapInfo *out, void *fmt);
int __fastcall t_4732d0(BmapObj *self, void *newFmt)
{
    BmapInfo dst; BmapInfo src;
    int width, height; unsigned char *row; int y;
    unsigned char *p16, *p24, *p32;
    int x, pixel, ca, cb, cc, alpha, sc;
    BmapObj *savedSelf; void *savedFmt;
    savedSelf = self; savedFmt = newFmt;
    if (self->format == newFmt) return 1;
    fn_472450(&dst, newFmt);
    fn_472450(&src, savedSelf->format);
    if (dst.depth != src.depth) { fn_45b2b0(8, g_004bd768); return 0; }
    width = savedSelf->width; height = savedSelf->height;
    fn_45e770(savedSelf);
    row = savedSelf->row;
    if (height > 0) {
        y = height;
        do {
            x = 0;
            if (width > 0) {
                p16 = row; p24 = row; p32 = row;
                do {
                    pixel = *(int *)(row + x * src.depth / 8);
                    ca = pixel & src.redMask; ca >>= src.redShift;
                    sc = dst.redBits - src.redBits; if (sc > 0) ca <<= sc; else ca >>= -sc; ca <<= dst.redShift;
                    cb = pixel & src.greenMask; cb >>= src.greenShift;
                    sc = dst.greenBits - src.greenBits; if (sc > 0) cb <<= sc; else cb >>= -sc; cb <<= dst.greenShift;
                    cc = pixel & src.blueMask; cc >>= src.blueShift;
                    sc = dst.blueBits - src.blueBits; if (sc > 0) cc <<= sc; else cc >>= -sc; cc <<= dst.blueShift;
                    if (dst.alphaBits != 0) {
                        if (src.alphaBits != 0) { alpha = pixel & src.alphaMask; alpha >>= src.alphaShift; sc = dst.alphaBits - src.alphaBits; }
                        else { alpha = 0xff; sc = dst.alphaBits - 8; }
                        if (sc > 0) alpha <<= sc; else alpha >>= -sc;
                        alpha <<= dst.alphaShift;
                    } else { alpha = 0; }
                    switch (dst.depth) {
                    case 16: alpha |= cc; alpha |= cb; alpha |= ca; *(unsigned short *)p16 = (unsigned short)alpha; break;
                    case 24: alpha |= cc; alpha |= cb; alpha |= ca; *(unsigned short *)p24 = (unsigned short)alpha; p24[2] = (unsigned char)(alpha >> 16); break;
                    case 32: alpha |= ca; alpha |= cb; alpha |= cc; *(int *)p32 = alpha; break;
                    }
                    x++; p32 += 4; p24 += 3; p16 += 2;
                } while (x < width);
            }
            row += savedSelf->rowStride; y--;
        } while (y != 0);
    }
    savedSelf->format = savedFmt;
    fn_45e7e0(savedSelf);
    return 1;
}
