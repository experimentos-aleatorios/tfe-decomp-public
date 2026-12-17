/*
 * probes/r_484c90/READABLE.c -- Clean C reconstruction of 0x00484c90 (190 B code / 192 B span, TU 83)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484c90..0x00484d50 (TU 83, GAME, libjpeg jpeg_write_scanlines).
 * - Semantics: Validates compressor state == 101 (0x65), checks next_scanline < image_height,
 *   updates progress monitor if present, flushes pending controller pass if needed, calls
 *   main->process_data for min(remaining, num_lines) rows, advances next_scanline, and returns
 *   the number of scanlines written (`outCount`).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B exact match, 0 differing bytes, 0 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj484c90 Obj484c90;

typedef struct StatusObj {
    void (__fastcall *fn0)(Obj484c90 *self);            /* 0x00 */
    void (__fastcall *fn1)(Obj484c90 *self, int arg);   /* 0x04 */
    char pad8[0x14 - 0x08];
    int field14;    /* 0x14 */
    int field18;    /* 0x18 */
} StatusObj;

typedef struct Sub08 {
    void (__fastcall *fn0)(Obj484c90 *self); /* 0x00 */
    int field4;                              /* 0x04 */
    int field8;                              /* 0x08 */
} Sub08;

typedef struct Sub144 {
    void *fn0;                                       /* 0x00 */
    void (__fastcall *fn1)(Obj484c90 *self);          /* 0x04 */
    int pad8;
    int fieldC;     /* 0x0c */
} Sub144;

typedef struct Sub148 {
    void *fn0; /* 0x00 */
    void (__fastcall *fn1)(Obj484c90 *self, void *src, unsigned int *outCount, unsigned int count); /* 0x04 */
} Sub148;

struct Obj484c90 {
    StatusObj *status;  /* 0x00 */
    int pad4;           /* 0x04 */
    Sub08 *field8;      /* 0x08 */
    char padC[0x10 - 0x0C];
    int field10;        /* 0x10 */
    char pad14[0x1C - 0x14];
    unsigned int field1C;        /* 0x1c */
    char pad20[0xD8 - 0x20];
    unsigned int fieldD8;        /* 0xd8 */
    char padDC[0x144 - 0xDC];
    Sub144 *field144;   /* 0x144 */
    Sub148 *field148;   /* 0x148 */
};

unsigned int __fastcall t_484c90(Obj484c90 *self, void *src, unsigned int count)
{
    unsigned int outCount;
    unsigned int remaining;

    if (self->field10 != 0x65) {
        self->status->field14 = 0x12;
        self->status->field18 = self->field10;
        self->status->fn0(self);
    }

    if (self->fieldD8 >= self->field1C) {
        self->status->field14 = 0x77;
        self->status->fn1(self, -1);
    }

    if (self->field8 != 0) {
        self->field8->field4 = self->fieldD8;
        self->field8->field8 = self->field1C;
        self->field8->fn0(self);
    }

    if (self->field144->fieldC != 0) {
        self->field144->fn1(self);
    }

    remaining = self->field1C - self->fieldD8;
    if (count > remaining) {
        count = remaining;
    }

    outCount = 0;
    self->field148->fn1(self, src, &outCount, count);
    self->fieldD8 += outCount;
    return outCount;
}
