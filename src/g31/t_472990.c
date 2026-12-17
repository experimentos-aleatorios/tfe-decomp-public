/* probes/r_472990/cand.c */
typedef struct t_472990_vtbl {
    void *pad[8]; /* slots 0..7 */
    int (__stdcall *fn8)(void *self, int a, void *b); /* +0x20 */
} t_472990_vtbl;

typedef struct t_472990_inner {
    char pad0[0x0C];
    void *unk0C;
    char pad10[0x18]; /* up to +0x28 */
    void *unk28;
} t_472990_inner;

typedef struct t_472990_obj {
    char pad0[0x568];
    int unk568;
    char pad56C[0x0C];
    t_472990_inner *unk578;
    int unk57C;
} t_472990_obj;

int __fastcall fn_471770(int hr);
int __cdecl fn_45b2b0(int a, const char *fmt, int b);

extern const char g_004bc5c4[];

int __fastcall t_472990(t_472990_obj *self, int param)
{
    t_472990_inner *p;
    void *obj;
    int hr;

    p = self->unk578;
    if (self->unk57C != 0 || param != 0 || self->unk568 != 0) {
        obj = p->unk0C;
        hr = (*(t_472990_vtbl **)obj)->fn8(obj, 0, p->unk28);
        if (hr != 0) {
            fn_45b2b0(7, g_004bc5c4, fn_471770(hr));
            return 0;
        }
    }

    return 1;
}
