/*
 * probes/r_45ea90/READABLE.c -- Clean C reconstruction of 0x0045ea90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ea90..0x0045eb20 (138 B code / 144 B span, TU 27).
 * - Semantics: Release a heap from the global heap table. If the global lock flag
 *   (g_00546b44) is set or the heap pointer is NULL, returns 0. Validates the
 *   heap magic 'HEAP' (0x48454150) at +0x10, searches the heap table at 0x00a84700
 *   (200 entries, stride 0x20) for a matching pointer, reports errors via
 *   fn_0045b2b0, calls fn_00476d40 to perform release, then clears table entry
 *   field +0x10 and heap fields +0/+8/+0xc.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (144/144 B, 0 differing), verify --plant PLANT OK.
 */

typedef struct HeapEntry {
    char pad0[0x10];
    int field_10;
    char pad14[0x0c];
} HeapEntry; /* sizeof == 0x20 */

typedef struct HeapObj {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int magic; /* +0x10, 'HEAP' == 0x48454150 */
} HeapObj;

extern int g_00546b44;
extern HeapEntry g_00a84700[200];
extern const char g_004b6b24[]; /* " : Heap Not Found" */
extern const char g_004b6b38[]; /* " : LS_ReleaseHeap" */

extern void __cdecl fn_0045b2b0(int code, const char *msg);
extern void __fastcall fn_00476d40(int index, HeapObj *heap);

int __fastcall t_45ea90(HeapObj *heap)
{
    int i;

    if (g_00546b44 != 0)
        return 0;
    if (heap == 0)
        return 0;

    if (heap->magic != 0x48454150) {
        fn_0045b2b0(12, g_004b6b38);
    }

    i = 0;
    while (i < 200) {
        if (&g_00a84700[i] == (HeapEntry *)heap)
            break;
        i++;
    }

    if (i == 200) {
        fn_0045b2b0(12, g_004b6b24);
        return 0;
    }

    fn_00476d40(i, heap);
    g_00a84700[i].field_10 = 0;
    heap->field_08 = 0;
    heap->field_0c = 0;
    heap->field_00 = 0;
    return 0;
}
