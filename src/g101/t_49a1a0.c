/*
 * probes/r_49a1a0/cand.c -- Clean C reconstruction of 0x0049a1a0 (460 B code / 464 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a1a0..0x0049a370 (TU 101, GAME).
 * - Semantics: libjpeg jinit_color_converter (jccolor.c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 464/464 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_46d2b0(void *cinfo);
extern void __fastcall fn_49a370(void *cinfo);
extern void __fastcall fn_49a450(void);
extern void __fastcall fn_49a590(void);
extern void __fastcall fn_49a640(void);
extern void __fastcall fn_49a7b0(void);
extern void __fastcall fn_49a820(void);

typedef struct CInfo CInfo;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(CInfo *cinfo); /* +0x00 */
    unsigned char pad04[0x10];
    int msg_code;                               /* +0x14 */
} ErrMgr;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(CInfo *cinfo, int pool_id, unsigned int sizeofobject);
} MemMgr;

typedef struct CConvert {
    void (__fastcall *start_pass)(void *cinfo); /* +0x00 */
    void (__fastcall *color_convert)(void);     /* +0x04 */
    unsigned char pad08[0x04];
} CConvert;

struct CInfo {
    ErrMgr *err;                /* +0x00 */
    MemMgr *mem;                /* +0x04 */
    unsigned char pad08[0x18];
    int input_components;       /* +0x20 */
    int in_color_space;         /* +0x24 */
    unsigned char pad28[0x0c];
    int num_components;         /* +0x34 */
    int jpeg_color_space;       /* +0x38 */
    unsigned char pad3c[0x11c];
    CConvert *cconvert;         /* +0x158 */
};

#define ERREXIT(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)(cinfo))

void __fastcall t_49a1a0(CInfo *cinfo)
{
    CConvert *cconvert;

    cconvert = (CConvert *)cinfo->mem->alloc_small(cinfo, 1, sizeof(CConvert));
    cinfo->cconvert = cconvert;
    cconvert->start_pass = fn_46d2b0;

    switch (cinfo->in_color_space) {
    case 1:
        if (cinfo->input_components != 1)
            ERREXIT(cinfo, 7);
        break;
    case 2:
    case 3:
        if (cinfo->input_components != 3)
            ERREXIT(cinfo, 7);
        break;
    case 4:
    case 5:
        if (cinfo->input_components != 4)
            ERREXIT(cinfo, 7);
        break;
    default:
        if (cinfo->input_components < 1)
            ERREXIT(cinfo, 7);
        break;
    }

    switch (cinfo->jpeg_color_space) {
    case 1:
        if (cinfo->num_components != 1)
            ERREXIT(cinfo, 8);
        if (cinfo->in_color_space == 1)
            cconvert->color_convert = fn_49a7b0;
        else if (cinfo->in_color_space == 2) {
            cconvert->start_pass = fn_49a370;
            cconvert->color_convert = fn_49a590;
        } else if (cinfo->in_color_space == 3)
            cconvert->color_convert = fn_49a7b0;
        else
            ERREXIT(cinfo, 0x19);
        break;
    case 2:
        if (cinfo->num_components != 3)
            ERREXIT(cinfo, 8);
        if (cinfo->in_color_space == 2)
            cconvert->color_convert = fn_49a820;
        else
            ERREXIT(cinfo, 0x19);
        break;
    case 3:
        if (cinfo->num_components != 3)
            ERREXIT(cinfo, 8);
        if (cinfo->in_color_space == 2) {
            cconvert->start_pass = fn_49a370;
            cconvert->color_convert = fn_49a450;
        } else if (cinfo->in_color_space == 3)
            cconvert->color_convert = fn_49a820;
        else
            ERREXIT(cinfo, 0x19);
        break;
    case 4:
        if (cinfo->num_components != 4)
            ERREXIT(cinfo, 8);
        if (cinfo->in_color_space == 4)
            cconvert->color_convert = fn_49a820;
        else
            ERREXIT(cinfo, 0x19);
        break;
    case 5:
        if (cinfo->num_components != 4)
            ERREXIT(cinfo, 8);
        if (cinfo->in_color_space == 4) {
            cconvert->start_pass = fn_49a370;
            cconvert->color_convert = fn_49a640;
        } else if (cinfo->in_color_space == 5)
            cconvert->color_convert = fn_49a820;
        else
            ERREXIT(cinfo, 0x19);
        break;
    default:
        if (cinfo->jpeg_color_space != cinfo->in_color_space ||
            cinfo->num_components != cinfo->input_components)
            ERREXIT(cinfo, 0x19);
        cconvert->color_convert = fn_49a820;
        break;
    }
}
