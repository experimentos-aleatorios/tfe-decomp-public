/*
 * probes/r_42d510/READABLE.c -- Clean C reconstruction of 0x0042d510 (308 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d510..0x0042d644 (TU 14, 308 B code, 320 B span).
 * - Semantics: Cleanup/reset routine on an object pointed to by *self.
 *   Calls fn_42d150 on self, loads inner object (*self), checks flag bit
 *   0x40000 at +0x248; if set, returns early. Otherwise sets the flag and
 *   conditionally calls cleanup helpers on several fields: fn_42d170(+0x24),
 *   fn_42d150(+0x2c), fn_42d260 loop over 0x30 entries at +0x30,
 *   fn_42d260 on +0x1e8..+0x1f8, fn_42d150 on +0x240,+0x23c,+0x238,
 *   fn_42d330 on +0x00,+0x04,+0x08.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 320/320 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj42d510 {
    void *f00; /* +0x00 */
    void *f04; /* +0x04 */
    void *f08; /* +0x08 */
    unsigned char pad0c[0x18];
    void *f24; /* +0x24 */
    unsigned char pad28[4];
    void *f2c; /* +0x2c */
    void *f30[0x30]; /* +0x30..+0xec */
    unsigned char padF0[0x1e8 - 0xf0];
    void *f1e8; /* +0x1e8 */
    void *f1ec; /* +0x1ec */
    void *f1f0; /* +0x1f0 */
    void *f1f4; /* +0x1f4 */
    void *f1f8; /* +0x1f8 */
    unsigned char pad1fc[0x238 - 0x1fc];
    void *f238; /* +0x238 */
    void *f23c; /* +0x23c */
    void *f240; /* +0x240 */
    unsigned char pad244[4];
    unsigned int flags248; /* +0x248 */
} Obj42d510;

extern void __fastcall fn_42d150(void *p);
extern void __fastcall fn_42d170(void *p);
extern void __fastcall fn_42d260(void *p);
extern void __fastcall fn_42d330(void *p);

void __fastcall t_42d510(void **self)
{
    Obj42d510 *obj;

    fn_42d150(self);

    obj = (Obj42d510 *)*self;
    if (obj->flags248 & 0x40000) {
        return;
    }

    obj->flags248 |= 0x40000;

    if (obj->f24 != 0) {
        fn_42d170(&obj->f24);
    }

    if (obj->f2c != 0) {
        fn_42d150(&obj->f2c);
    }

    {
        int i;
        for (i = 0; i < 0x30; i++) {
            if (obj->f30[i] != 0) {
                fn_42d260(&obj->f30[i]);
            }
        }
    }

    if (obj->f1e8 != 0) {
        fn_42d260(&obj->f1e8);
    }
    if (obj->f1ec != 0) {
        fn_42d260(&obj->f1ec);
    }
    if (obj->f1f0 != 0) {
        fn_42d260(&obj->f1f0);
    }
    if (obj->f1f4 != 0) {
        fn_42d260(&obj->f1f4);
    }
    if (obj->f1f8 != 0) {
        fn_42d260(&obj->f1f8);
    }

    if (obj->f240 != 0) {
        fn_42d150(&obj->f240);
    }
    if (obj->f23c != 0) {
        fn_42d150(&obj->f23c);
    }
    if (obj->f238 != 0) {
        fn_42d150(&obj->f238);
    }

    if (obj->f00 != 0) {
        fn_42d330(obj);
    }
    if (obj->f04 != 0) {
        fn_42d330(&obj->f04);
    }
    if (obj->f08 != 0) {
        fn_42d330(&obj->f08);
    }
}
