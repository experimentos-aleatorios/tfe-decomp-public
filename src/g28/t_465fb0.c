/*
 * probes/r_465fb0/READABLE.c -- Clean C reconstruction of 0x00465fb0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465fb0 (TU 28, GAME), 268 B code / 272 B span.
 * - Semantics: Remove/free a texture/surface handle from a manager's linked list.
 *   Searches list at mgr+0x5f4 for node with id==handle. If found, releases up to
 *   three COM-like objects (offsets +0x0c texture, +0x08 surface3, +0x04 surface)
 *   via vtbl slot 2 (Release), logging warnings when NULL; subtracts node->size from
 *   g_005f1600, frees node via fn_45ee00, decrements g_005f15fc, unlinks node, and
 *   returns 1. If not found, logs "Handle not found %d" and returns 0.
 * - Inputs: ecx=mgr (TexMgr*), edx=handle (int, __fastcall). Returns int.
 * - Globals: g_005f15fc (handle count), g_005f1600 (memory counter).
 * - Callees: fn_45b2b0 (log/printf-like, varargs), fn_45ee00 (free node, __fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct TexNode {
    int size;               /* +0x00 */
    void *surface;          /* +0x04 */
    void *surface3;         /* +0x08 */
    void *texture;          /* +0x0c */
    int handle;             /* +0x10 */
    struct TexNode *next;   /* +0x14 */
} TexNode;

typedef struct TexMgr {
    char pad0[0x5f4];
    TexNode *head;          /* +0x5f4 */
} TexMgr;

extern int g_005f15fc;
extern int g_005f1600;

extern const char g_004b7b68[]; /* 'Attention ! on tente de liberer une Surface nulle' */
extern const char g_004b7b9c[]; /* 'Attention ! on tente de liberer une Surface3 nulle' */
extern const char g_004b7bd0[]; /* 'Attention ! on tente de liberer une texture nulle' */
extern const char g_004b7c04[]; /* 'Handle not found %d' */
extern const char g_004b7c18[]; /* warning string at 0x004b7c18 */

extern void fn_45b2b0(int level, const char *fmt, ...);
extern void __fastcall fn_45ee00(TexNode *node);

int __fastcall t_465fb0(TexMgr *mgr, int handle)
{
    TexNode *cur;
    TexNode *prev;
    TexNode *next;

    prev = (TexNode *)0;
    cur = mgr->head;

    if (g_005f15fc <= 0) {
        fn_45b2b0(0, g_004b7c18, handle);
    }

    while (cur != (TexNode *)0) {
        if (cur->handle == handle) {
            void *obj;

            next = cur->next;

            obj = cur->texture;
            if (obj != (void *)0) {
                (*(void (__stdcall **)(void *))(*(void ***)obj + 2))(obj);
            } else {
                fn_45b2b0(0, g_004b7bd0);
            }

            obj = cur->surface3;
            cur->texture = (void *)0;
            if (obj != (void *)0) {
                (*(void (__stdcall **)(void *))(*(void ***)obj + 2))(obj);
            } else {
                fn_45b2b0(0, g_004b7b9c);
            }

            obj = cur->surface;
            cur->surface3 = (void *)0;
            if (obj != (void *)0) {
                (*(void (__stdcall **)(void *))(*(void ***)obj + 2))(obj);
            } else {
                fn_45b2b0(0, g_004b7b68);
            }

            cur->surface = (void *)0;
            g_005f1600 -= cur->size;
            fn_45ee00(cur);

            g_005f15fc--;
            if (prev == (TexNode *)0) {
                mgr->head = next;
            } else {
                prev->next = next;
            }
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }

    fn_45b2b0(0, g_004b7c04, handle);
    return 0;
}
