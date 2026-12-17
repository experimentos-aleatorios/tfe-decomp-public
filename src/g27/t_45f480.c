/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f480 (177 B code, 192 B span incl. padding).
 * - Signature: void __fastcall t_45f480(Dest *dst, void *unused_edx,
 *             Rect *src, int arg1, int index, int arg3);
 *   dst/edx arrive in registers, then src, arg1, index and arg3 are pushed on
 *   the stack (the callee pops them again with "ret 0x10").
 * - Semantics: the index is mapped through g_004d0560 (a table of slot
 *   numbers, -1 meaning "absent") to an 8-byte entry of g_004c6920 holding a
 *   texture pointer.  Without such an entry the call returns immediately.
 *   Otherwise the smaller side of the source rect selects a power-of-two
 *   sprite size (32/64/128/256), rect and size are copied into the
 *   destination record, the destination's draw counter is incremented and the
 *   record's object finally draws the texture through its virtual table:
 *       object->vtbl->draw(object, vtbl, arg1, src, texture, arg3, 0)
 *   The original passes the vtable pointer itself in edx, which is why the
 *   __fastcall callback carries it as its second parameter.
 * - Globals: g_004d0560 (slot table), g_004c6920 (texture entries).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
    int size;
} Rect;

typedef struct Dest {
    int left;
    int top;
    int right;
    int bottom;
    int size;
    int drawCount;  /* +0x14 */
    void *object;   /* +0x18 */
} Dest;

typedef struct TextureEntry {
    void *texture;
    int unknown;
} TextureEntry;

typedef struct ObjectVtbl {
    void *slots[6];
    void (__fastcall *draw)(void *self, struct ObjectVtbl *vtbl, int arg1,
                            Rect *rect, void *texture, int arg2, int arg3);
} ObjectVtbl;

extern int g_004d0560[];
extern TextureEntry g_004c6920[];

void __fastcall t_45f480(Dest *dst, void *unused_edx, Rect *src, int arg1, int index, int arg3)
{
    TextureEntry *entry;
    ObjectVtbl *vtbl;
    void *object;
    int slot;
    int width;
    int height;
    int extent;

    (void)unused_edx;

    slot = g_004d0560[index];
    if (slot == -1) {
        entry = 0;
    } else {
        entry = &g_004c6920[slot];
    }
    if (entry == 0) {
        return;
    }

    width = src->right - src->left;
    height = src->bottom - src->top;
    extent = (width > height) ? width : height;

    if (extent <= 0x1F) {
        src->size = 0x20;
    } else if (extent <= 0x3F) {
        src->size = 0x40;
    } else if (extent <= 0x7F) {
        src->size = 0x80;
    } else {
        src->size = 0x100;
    }

    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
    dst->size = src->size;
    dst->drawCount++;

    object = dst->object;
    vtbl = *(ObjectVtbl **)object;
    vtbl->draw(object, vtbl, arg1, src, entry->texture, arg3, 0);
}
