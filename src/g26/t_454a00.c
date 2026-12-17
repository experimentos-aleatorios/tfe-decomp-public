/*
 * src/g26/t_454a00.c -- Clean C reconstruction of 0x00454a00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454a00..0x00454a60 (89 B code / 96 B span, TU 26).
 * - Semantics: Releases a resource slot by index. Looks up a handle in
 *   self->handles[index] (+0x9c48); if valid (-1 sentinel) and entries[handle].obj
 *   is non-null, releases via g_005ea754->release_fn (+0x134) when mode==2 &&
 *   g_005e8edc==1, else fn_45ee00. Clears slot/handle and decrements self->count.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct SlotEntry {
    void *obj;
    int pad;
} SlotEntry;

typedef struct Obj454a00 {
    char pad0[4];
    int count;
    SlotEntry entries[0x1388]; /* +0x0008..+0x9c48 */
    int handles[1];            /* +0x9c48 */
} Obj454a00;

typedef struct Driver454a00 {
    int mode;
    unsigned char pad04[0x130];
    void (__fastcall *release_fn)(void *obj);
} Driver454a00;

extern int g_005e8edc;
extern Driver454a00 *g_005ea754;
extern void __fastcall fn_45ee00(void *obj);

void __fastcall t_454a00(Obj454a00 *self, void *_edx, int index)
{
    int handle;

    (void)_edx;
    handle = self->handles[index];
    if (handle != -1) {
        void *obj = self->entries[handle].obj;
        if (obj != 0) {
            Driver454a00 *v = g_005ea754;
            if (v->mode == 2 && g_005e8edc == 1) {
                v->release_fn(obj);
            } else {
                fn_45ee00(obj);
            }
            self->entries[handle].obj = 0;
            self->handles[index] = -1;
            self->count--;
        }
    }
}
