/*
 * PORT NOTES (peer baseline)
 */
typedef struct PointRec {
    float x;
    float y;
    float w;
    float x2;
    float y2;
    float one;
    unsigned char pad18[8];
    int flags;
    unsigned char pad24[4];
} PointRec;

typedef struct PointBuf {
    unsigned char pad0[0x927c0];
    PointRec *cursor;
} PointBuf;

extern const char g_004b5cf8[];
extern int g_004b5c70;
extern int g_004b5c74;
extern float g_004aa280;
extern float g_004aa284;
int __cdecl fn_45b2b0(int a1, const char *a2);

int __fastcall t_4578e0(PointBuf *self, void *unused, float x, float y, float z)
{
    PointRec **pp = &self->cursor;
    float px, py;
    int xf, yf;
    int xb, yb;

    (void)unused;
    if ((unsigned int)*pp >= (unsigned int)pp)
        fn_45b2b0(0, g_004b5cf8);

    (*pp)->x = x;
    (*pp)->y = y;
    (*pp)->x2 = x;
    (*pp)->y2 = y;
    (*pp)->one = 1.0f;
    if (z == 0.0f)
        z = 1.0f;
    (*pp)->w = z;

    px = (*pp)->x;
    py = (*pp)->y;
    yb = g_004b5c74;
    xb = g_004b5c70;
    if (px < 0.0f)
        xf = 1;
    else if (px > (float)xb)
        xf = 2;
    else
        xf = 0;
    if (py < 0.0f)
        yf = 4;
    else if ((float)yb < py)
        yf = 8;
    else
        yf = 0;
    (*pp)->flags = xf | yf;
    return (int)(*pp)++ ^ 0xa5a5a5a5;
}
