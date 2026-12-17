/*
 * src/game/t_4935b0.c -- Clean C reconstruction of 0x004935b0 (296 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004935b0, TU 100, GAME.
 * - Semantics: validates and locks a range in a stream object, extends/ensures
 *   backing with fn_4936e0, iterates affected entries through fn_496a20,
 *   and returns a pointer to the requested entry.
 * - Interface: __fastcall(self, stream, offset, count, flag), ret 0xC.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 * - Verification: 304/304 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Vtbl {
    void (__fastcall *handler)(void *self);
    char pad4[0x10];
    unsigned int error;
} Vtbl;

typedef struct ThisObj {
    Vtbl *vt;
} ThisObj;

typedef struct StreamObj {
    void **data;              /* +0x00 */
    unsigned int field_04;    /* +0x04 */
    unsigned int field_08;    /* +0x08 */
    unsigned int field_0C;    /* +0x0C */
    unsigned int field_10;    /* +0x10 */
    unsigned char pad14[4];   /* +0x14 */
    unsigned int field_18;    /* +0x18 */
    unsigned int field_1C;    /* +0x1C */
    unsigned int field_20;    /* +0x20 */
    unsigned int field_24;    /* +0x24 */
    unsigned int field_28;    /* +0x28 */
} StreamObj;

extern void __fastcall fn_4936e0(ThisObj *self, StreamObj *stream, unsigned int arg);
extern void __fastcall fn_496a20(void *entry, unsigned int size);

void *__fastcall t_4935b0(ThisObj *self, StreamObj *stream, unsigned int offset, unsigned int count, int flag)
{
    unsigned int end;
    unsigned int i;

    end = offset + count;
    if (end > stream->field_04 || count > stream->field_0C || stream->data == 0) {
        self->vt->error = 0x14;
        self->vt->handler(self);
    }

    if (offset < stream->field_18 || end > stream->field_18 + stream->field_10) {
        if (stream->field_28 == 0) {
            self->vt->error = 0x44;
            self->vt->handler(self);
        }
        if (stream->field_24 != 0) {
            fn_4936e0(self, stream, 1);
            stream->field_24 = 0;
        }
        if (offset > stream->field_18) {
            stream->field_18 = offset;
        } else {
            unsigned int start;
            start = end - stream->field_10;
            if ((int)start < 0)
                start = 0;
            stream->field_18 = start;
        }
        fn_4936e0(self, stream, 0);
    }

    i = stream->field_1C;
    if (i < end) {
        if (i < offset) {
            if (flag) {
                self->vt->error = 0x14;
                self->vt->handler(self);
            }
            i = offset;
        }
        if (flag)
            stream->field_1C = end;
        if (stream->field_20 != 0) {
            unsigned int base;
            unsigned int size;
            base = stream->field_18;
            size = stream->field_08 << 7;
            i -= base;
            end -= base;
            while (i < end) {
                fn_496a20(stream->data[i], size);
                i++;
            }
        } else if (flag == 0) {
            self->vt->error = 0x14;
            self->vt->handler(self);
        }
    }

    if (flag)
        stream->field_24 = 1;

    return (void *)(stream->data + (offset - stream->field_18));
}
