/* PORT NOTES: probe r_4729f0 */
typedef struct t_4729f0_vtbl {
    void *pad0[19];            /* 0x00..0x48 */
    int (__stdcall *restore)(void *self); /* 0x4c */
    void *pad1;                /* 0x50 */
    int (__stdcall *setmode)(void *self, int width, int height, int a, int b, int c); /* 0x54 */
} t_4729f0_vtbl;

typedef struct t_4729f0_dev {
    t_4729f0_vtbl *vtbl;
} t_4729f0_dev;

typedef struct t_4729f0_inner {
    char pad0[0x04];
    t_4729f0_dev *device;      /* +0x04 */
    char pad1[0x0C];           /* +0x08..+0x13 */
    int flag14;                /* +0x14 */
} t_4729f0_inner;

typedef struct t_4729f0_obj {
    char pad0[0x568];
    int unk568;                /* +0x568 */
    char pad1[0x0C];           /* +0x56C..+0x577 */
    t_4729f0_inner *unk578;   /* +0x578 */
    int unk57C;                /* +0x57C */
    int unk580;                /* +0x580 */
} t_4729f0_obj;

int __fastcall fn_471770(int hr);
void __cdecl fn_45b3c0(const char *fmt, ...);

extern int g_00a86134;
extern int g_00a86138;
extern int g_00a8613c;
extern int g_00a866dc;

extern const char g_004bc5d4[];
extern const char g_004bc5f8[];

int __fastcall t_4729f0(t_4729f0_obj *self, int width, int height, int mode, int flag)
{
    t_4729f0_inner *inner;
    t_4729f0_dev *device;
    int hr;

    inner = self->unk578;

    if (self->unk568 != 0 && flag == 0) {
        if (width > g_00a86134 || height > g_00a86138) {
            fn_45b3c0(g_004bc5f8, width, height, g_00a86134, g_00a86138);
            return 0;
        }
    } else {
        self->unk580 = 0;

        if (inner->flag14 == 0 && g_00a866dc != 0) {
            device = inner->device;
            hr = device->vtbl->restore(device);
            if (hr != 0) {
                fn_45b3c0(g_004bc5d4, fn_471770(hr));
                return 0;
            }
        }

        if (flag != 0) {
            if (mode == g_00a8613c) {
                return 1;
            }
            self->unk580 = 1;
        }

        device = inner->device;
        hr = device->vtbl->setmode(device, width, height, mode, 0, 0);
        if (hr != 0) {
            fn_45b3c0(fn_471770(hr));
            return 0;
        }
    }

    return 1;
}
