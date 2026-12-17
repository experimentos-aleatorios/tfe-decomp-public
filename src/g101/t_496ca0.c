/*
 * probes/r_496ca0/READABLE.c -- Clean C reconstruction of 0x00496ca0 (158 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496ca0 (TU 101, GAME).
 * - Semantics: start_pass_d_coef(cinfo, pass_mode) from IJG libjpeg jdcoefct.c.
 *   Resets iMCU_row_num (+0x08) to 0, calls fn_496d40 (start_iMCU_row), then
 *   switches on pass_mode (0=JBUF_PASS_THRU, 2=JBUF_CRANK_DEST,
 *   3=JBUF_SAVE_AND_PASS) to validate coef_arrays (+0x40) and set
 *   decompress_data (+0x04), or invoke error_exit with msg_code=4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Sub2 {
    unsigned char pad0[4];
    void *f04;
    int f08;
    unsigned char padC[0x34];
    int f40;
} Sub2;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(void *self);
    unsigned char pad4[0x10];
    int msg_code;
} ErrMgr;

typedef struct Obj {
    ErrMgr *err;
    unsigned char pad4[0x150 - 4];
    Sub2 *sub;
} Obj;

extern void __fastcall fn_496d40(Obj *cinfo);
extern int __fastcall fn_496d90(Obj *cinfo, void *output_buf);
extern int __fastcall fn_497000(Obj *cinfo, void *output_buf);
extern int __fastcall fn_497230(Obj *cinfo, void *output_buf);

void __fastcall t_496ca0(Obj *cinfo, int pass_mode)
{
    Sub2 *coef = cinfo->sub;

    coef->f08 = 0;
    fn_496d40(cinfo);

    switch (pass_mode) {
    case 0:
        if (coef->f40 != 0) {
            cinfo->err->msg_code = 4;
            cinfo->err->error_exit(cinfo);
        }
        coef->f04 = fn_496d90;
        break;
    case 2:
        if (coef->f40 == 0) {
            cinfo->err->msg_code = 4;
            cinfo->err->error_exit(cinfo);
        }
        coef->f04 = fn_497230;
        break;
    case 3:
        if (coef->f40 == 0) {
            cinfo->err->msg_code = 4;
            cinfo->err->error_exit(cinfo);
        }
        coef->f04 = fn_497000;
        break;
    default:
        cinfo->err->msg_code = 4;
        cinfo->err->error_exit(cinfo);
        break;
    }
}
