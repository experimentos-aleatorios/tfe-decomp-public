/* PORT NOTES:
 * Target: PC.EXE VA 0x0046f150..0x0046f490 (TU 30, 829 B code / 832 B span).
 * __fastcall(path, src, userPtr, unused): opens a bitmap stream, emits a
 * header block, allocates a 0x38 descriptor + row buffer and converts rows
 * according to the source pixel format. 
 */

#include <stddef.h>
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct Src46f150 {
    unsigned short field_00;
    unsigned short field_02;
    int field_04;
    int field_08;
    unsigned char *field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Src46f150;

typedef struct Rec46f150 {
    int field_00;
    int field_04;
    int field_08;
    unsigned char *field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Rec46f150;

typedef struct BmapHeader {
    unsigned char bpp;      /* 0x28 */
    unsigned char flag29;   /* 0x29 */
    unsigned char flag2a;   /* 0x2a */
    unsigned char pad2b;
    unsigned short w2c;     /* 0x2c */
    unsigned short w2e;     /* 0x2e */
    unsigned char b30;      /* 0x30 */
    unsigned char pad31;
    unsigned short w32;     /* 0x32 */
    unsigned short w34;     /* 0x34 */
    unsigned short w36;     /* 0x36 */
    unsigned short w38;     /* 0x38 */
    unsigned char b3a;      /* 0x3a */
    unsigned char b3b;      /* 0x3b */
} BmapHeader;

extern int g_004b6ae0;

int __fastcall fn_45af50(char *path, unsigned int flags);
int __fastcall fn_45b0e0(void *p);
void __fastcall fn_45b180(void *ctx, int param, int arg);
void *__fastcall fn_45e770(void *self);
int __fastcall fn_45e7e0(void *self);
void *__fastcall fn_45ec00(int size);
void __fastcall fn_45ee00(void *self);
void __fastcall fn_471160(void *dst, void *src, int count);
int __fastcall fn_4732d0(void *self, int mode);
unsigned short __fastcall fn_47e050(void *p);

int __fastcall t_46f150(char *path, Src46f150 *src, unsigned char *arg1, void *arg2)
{
    int handle;
    int i;
    unsigned short w18;
    unsigned char *buf;
    int rowBytes;
    unsigned short w24;
    BmapHeader hdr;
    Rec46f150 *rec;

    (void)arg2;

    handle = fn_45af50(path, 0x8302);
    if (handle < 0)
        return 0;

    hdr.bpp = 0;
    hdr.flag29 = (unsigned char)(src->field_1c == 8);
    hdr.flag2a = (unsigned char)((src->field_1c != 8) ? 2 : 1);
    hdr.w2e = (unsigned short)((src->field_1c == 8) ? 0x100 : 0);
    hdr.b30 = hdr.flag29;
    hdr.w2c = 0;
    hdr.w32 = 0;
    hdr.w34 = 0;
    hdr.w36 = (unsigned short)src->field_04;
    hdr.w38 = (unsigned short)src->field_08;
    hdr.b3a = (unsigned char)src->field_1c;
    hdr.b3b = 0x20;

    hdr.w2c = fn_47e050(&hdr.w2c);
    hdr.w2e = fn_47e050(&hdr.w2e);
    hdr.w32 = fn_47e050(&hdr.w32);
    hdr.w34 = fn_47e050(&hdr.w34);
    hdr.w36 = fn_47e050(&hdr.w36);
    hdr.w38 = fn_47e050(&hdr.w38);

    fn_45b180((void *)handle, (int)&hdr.bpp, 1);
    fn_45b180((void *)handle, (int)&hdr.flag29, 1);
    fn_45b180((void *)handle, (int)&hdr.flag2a, 1);
    fn_45b180((void *)handle, (int)&hdr.w2c, 2);
    fn_45b180((void *)handle, (int)&hdr.w2e, 2);
    fn_45b180((void *)handle, (int)&hdr.b30, 1);
    fn_45b180((void *)handle, (int)&hdr.w32, 2);
    fn_45b180((void *)handle, (int)&hdr.w34, 2);
    fn_45b180((void *)handle, (int)&hdr.w36, 2);
    fn_45b180((void *)handle, (int)&hdr.w38, 2);
    fn_45b180((void *)handle, (int)&hdr.b3a, 1);
    fn_45b180((void *)handle, (int)&hdr.b3b, 1);

    if (arg1 != 0)
        fn_45b180((void *)handle, (int)arg1, 0x300);

    rec = (Rec46f150 *)fn_45ec00(0x38);
    memcpy(rec, src, sizeof(*rec));
    rec->field_10 = g_004b6ae0;
    rec->field_08 = 1;
    fn_45e770(src);

    arg1 = src->field_0c;
    w24 = (unsigned short)src->field_00;
    w18 = (unsigned short)src->field_04;
    
    buf = (unsigned char *)fn_45ec00(rowBytes = ((src->field_04 * src->field_1c) / 8) & 0xFFFF);
    if (buf == 0) {
        fn_45e7e0(src);
        fn_45ee00(rec);
        fn_45b0e0((void *)handle);
        return 0;
    }

    i = 0;
    if (src->field_08 > 0) {
        do {
            switch (src->field_1c) {
            case 8:
            case 24:
            case 32:
                fn_45b180((void *)handle, (int)arg1, rowBytes);
                break;
            case 16:
                fn_471160(buf, arg1, rowBytes);
                rec->field_0c = buf;
                rec->field_2c = src->field_2c;
                fn_4732d0(rec, 4);
                if (w18 > 0) {
                    unsigned short *p = (unsigned short *)buf;
                    int n = w18;
                    do {
                        *p = fn_47e050(p);
                        p++;
                        n--;
                    } while (n != 0);
                }
                fn_45b180((void *)handle, (int)buf, rowBytes);
                break;
            }
            arg1 += w24;
            i++;
        } while ((unsigned short)i < src->field_08);
    }

    fn_45e7e0(src);
    fn_45ee00(buf);
    fn_45ee00(rec);
    fn_45b0e0((void *)handle);

    return 1;
}
