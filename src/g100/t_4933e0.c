/*
 * probes/r_4933e0/READABLE.c -- Clean C reconstruction of 0x004933e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004933e0..0x00493510 (301 B code / 304 B span),
 *   TU 100, GAME. Direct callers: 0.
 * - Semantics: Range accessor for a growable pointer-array buffer.
 *   Validates [a3, a3+a4) against the buffer's capacity/limits; on
 *   out-of-range it reports through the object vtable (errCode 0x14, or
 *   0x44 when growth is refused), optionally flushes/compacts the buffer
 *   via fn_493510, then walks the newly visible window invoking the
 *   per-element callback fn_496a20. Finally returns &data[a3 - field_18].
 * - Inputs:  obj (vtable-carrying context), buf (array state),
 *            a3 = start index, a4 = count, a5 = "append/commit" flag.
 * - Output: void ** pointer to the requested window inside buf->data.
 * - Structs: S4933E0_Vtbl (+0x00 handler, +0x14 errCode),
 *            S4933E0_Obj (+0x00 vt), S4933E0_Buf (data, field_04..field_28).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under
 *   wibo 1.2.0. Verification: 304/304 B, 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct S4933E0_Vtbl {
    void (__fastcall *handler)(void *self); /* +0x00 */
    char pad4[0x10];                        /* +0x04 */
    int errCode;                            /* +0x14 */
} S4933E0_Vtbl; /* sizeof == 0x18 */

typedef struct S4933E0_Obj {
    S4933E0_Vtbl *vt; /* +0x00 */
} S4933E0_Obj;

typedef struct S4933E0_Buf {
    void **data;   /* +0x00 */
    int field_04;  /* +0x04 capacity (elements) */
    int field_08;  /* +0x08 per-element arg for callback */
    int field_0c;  /* +0x0c max count */
    int field_10;  /* +0x10 window size */
    char pad14[4]; /* +0x14 */
    int field_18;  /* +0x18 window start */
    int field_1c;  /* +0x1c high-water mark */
    int field_20;  /* +0x20 callback enabled */
    int field_24;  /* +0x24 pending flush flag */
    int field_28;  /* +0x28 growth allowed */
} S4933E0_Buf; /* sizeof == 0x2c */

extern void __fastcall fn_493510(S4933E0_Obj *obj, S4933E0_Buf *buf, int flag);
extern void __fastcall fn_496a20(void *elem, int arg2);

void **__fastcall t_4933e0(S4933E0_Obj *obj, S4933E0_Buf *buf, int a3, int a4, int a5)
{
    int end;
    int cur;

    end = a4 + a3;
    if ((unsigned int)end > (unsigned int)buf->field_04 ||
        (unsigned int)a4 > (unsigned int)buf->field_0c ||
        buf->data == 0) {
        obj->vt->errCode = 0x14;
        obj->vt->handler(obj);
    }

    if ((unsigned int)a3 < (unsigned int)buf->field_18 ||
        (unsigned int)end > (unsigned int)(buf->field_18 + buf->field_10)) {
        if (buf->field_28 == 0) {
            obj->vt->errCode = 0x44;
            obj->vt->handler(obj);
        }
        if (buf->field_24 != 0) {
            fn_493510(obj, buf, 1);
            buf->field_24 = 0;
        }
        if ((unsigned int)a3 > (unsigned int)buf->field_18) {
            buf->field_18 = a3;
        } else {
            int v = end - buf->field_10;
            if (v < 0) {
                v = 0;
            }
            buf->field_18 = v;
        }
        fn_493510(obj, buf, 0);
    }

    cur = buf->field_1c;
    if ((unsigned int)cur < (unsigned int)end) {
        if ((unsigned int)cur < (unsigned int)a3) {
            if (a5) {
                obj->vt->errCode = 0x14;
                obj->vt->handler(obj);
            }
            cur = a3;
        }
        if (a5) {
            buf->field_1c = end;
        }
        if (buf->field_20) {
            int base = buf->field_18;
            int arg2 = buf->field_08;
            cur -= base;
            end -= base;
            while ((unsigned int)cur < (unsigned int)end) {
                fn_496a20(buf->data[cur], arg2);
                cur++;
            }
        } else if (!a5) {
            obj->vt->errCode = 0x14;
            obj->vt->handler(obj);
        }
    }

    if (a5) {
        buf->field_24 = 1;
    }

    return &buf->data[a3 - buf->field_18];
}