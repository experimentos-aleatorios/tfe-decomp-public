/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00480190..0x004802f0 (343 B code / 352 B span), TU 81.
 * - Calling convention: __fastcall(Param *p), returns 1 on both paths.
 * - Glide 2D line submission: decodes two XOR-obfuscated vertex pointers,
 *   sets the flush callback g_007bce50 = fn_47b010, clips/validates via
 *   fn_47b3b0, records the base vertex index in g_007bcf00[], and appends two
 *   60-byte Glide-snapped Vertex60 entries to g_007bdf00[].
 * - Approved TU-81 Glide snap bias: extern volatile float g_004c0690 (786432.0f
 *   in writable .data); g_008d0f00 is non-volatile (see docs/HELD_BACK.md s2A).
 */
typedef struct Param {
    int unk0;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char pad;
    int key0;
    int key1;
} Param;

typedef struct SrcVert {
    float x; /* +0x00 */
    float y; /* +0x04 */
} SrcVert;

typedef struct Vertex60 {
    float x;
    float y;
    int zero;
    float r;
    float g;
    float b;
    float scale0;
    float alpha;
    float scale1;
    int pad[6];
} Vertex60;

extern volatile float g_004c0690;
extern int g_004b5c70;
extern int g_004b5c74;
extern float g_008d0f00;
extern int g_008d0f04;
extern int g_008d0f10;
extern int g_007bcf00[];
extern Vertex60 g_007bdf00[];
extern void (*g_007bce50)(void);
extern void fn_47b010(void);
extern int __fastcall fn_47b3b0(int a, int b, SrcVert *c, SrcVert *d);

static __inline float glide_snap(float v)
{
    float a = v;
    g_008d0f00 = a + g_004c0690;
    a = g_008d0f00;
    return a - g_004c0690;
}

int __fastcall t_480190(Param *p)
{
    int count;
    int subBits;
    SrcVert *ptrs[2];

    ptrs[0] = (SrcVert *)(p->key0 ^ 0xa5a5a5a5);
    ptrs[1] = (SrcVert *)(p->key1 ^ 0xa5a5a5a5);
    g_007bce50 = fn_47b010;
    if (fn_47b3b0(g_004b5c70, g_004b5c74, ptrs[0], ptrs[1]) == 0)
        return 1;

    {
        int i = 0;
        g_007bcf00[g_008d0f10] = g_008d0f04;
        g_008d0f10++;
        count = 2;
        do {
            SrcVert *s = ptrs[i++];
            g_007bdf00[g_008d0f04].x = glide_snap(s->x);
            g_007bdf00[g_008d0f04].y = glide_snap(s->y);
            g_007bdf00[g_008d0f04].scale0 = 1.0f;
            g_007bdf00[g_008d0f04].scale1 = 1.0f;
            g_007bdf00[g_008d0f04].zero = 0;
            g_007bdf00[g_008d0f04].alpha = 255.0f;
            subBits = p->r;
            g_007bdf00[g_008d0f04].r = (float)subBits;
            subBits = p->g;
            g_007bdf00[g_008d0f04].g = (float)subBits;
            subBits = p->b;
            g_007bdf00[g_008d0f04].b = (float)subBits;
            g_008d0f04++;
            count--;
        } while (count != 0);
    }
    return 1;
}
