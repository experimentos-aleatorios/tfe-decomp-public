/*
 * probes/r_45cc40/cand.c -- Clean C reconstruction of 0x0045cc40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cc40..0x0045cd85 (TU 27 / GAME).
 */

typedef struct RECT_tag {
    long left;
    long top;
    long right;
    long bottom;
} RECT_t;

typedef struct RGNDATAHEADER_tag {
    unsigned long dwSize;
    unsigned long iType;
    unsigned long nCount;
    unsigned long nRgnSize;
    RECT_t        rcBound;
} RGNDATAHEADER_t;

typedef struct RGNDATA_tag {
    RGNDATAHEADER_t rdh;
    RECT_t          Buffer[1];
} RGNDATA_t;

typedef struct Drawable_tag {
    unsigned char pad0[4];
    int           w;  /* +4 */
    int           h;  /* +8 */
} Drawable_t;

extern Drawable_t *g_00a86160;
extern void       *g_00a86130;

extern void __fastcall fn_45cb00(int left, int top, int right, int bottom);
extern void *__fastcall fn_45ec00(unsigned int size);
extern void __fastcall fn_45ee00(void *ptr);

__declspec(dllimport) int __stdcall ValidateRgn(void *hwnd, void *hrgn);
__declspec(dllimport) void *__stdcall CreateRectRgn(int left, int top, int right, int bottom);
__declspec(dllimport) unsigned long __stdcall GetRegionData(void *hrgn, unsigned long count, RGNDATA_t *data);
__declspec(dllimport) int __stdcall GetUpdateRgn(void *hwnd, void *hrgn, int erase);
__declspec(dllimport) int __stdcall GetUpdateRect(void *hwnd, RECT_t *rect, int erase);
__declspec(dllimport) int __stdcall DeleteObject(void *gdiobj);

#define NULLREGION     1
#define SIMPLEREGION   2
#define COMPLEXREGION  3

void __fastcall t_45cc40(void)
{
    Drawable_t *obj;
    void       *hrgn;
    RECT_t      rc;
    unsigned int type;

    obj = g_00a86160;
    if (obj == 0) {
        ValidateRgn(g_00a86130, 0);
        return;
    }

    hrgn = CreateRectRgn(0, 0, obj->w - 1, obj->h - 1);
    type = (unsigned int)GetUpdateRgn(g_00a86130, hrgn, 0) & 0xFFFFu;

    switch (type) {
    case COMPLEXREGION:
        {
            unsigned long size;
            RGNDATA_t    *rd;
            RECT_t       *pr;
            unsigned short i;

            size = GetRegionData(hrgn, 1, 0);
            rd = (RGNDATA_t *)fn_45ec00((unsigned int)size);
            GetRegionData(hrgn, size, rd);
            pr = rd->Buffer;
            for (i = 0; i < rd->rdh.nCount; i++) {
                rc = *pr++;
                fn_45cb00(rc.left, rc.top, rc.right - 1, rc.bottom - 1);
            }
            ValidateRgn(g_00a86130, 0);
            fn_45ee00(rd);
        }
        break;

    case SIMPLEREGION:
        GetUpdateRect(g_00a86130, &rc, 0);
        fn_45cb00(rc.left, rc.top, rc.right - 1, rc.bottom - 1);
        ValidateRgn(g_00a86130, 0);
        break;

    case NULLREGION:
        ValidateRgn(g_00a86130, 0);
        break;
    }

    DeleteObject(hrgn);
}
