/*
 * probes/r_4998f0/READABLE.c -- Clean C reconstruction of 0x004998f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004998f0..0x00499977 (TU 101, 135 B code / 144 B span, GAME).
 * - Semantics: sep_upsample-style component dispatch loop: iterates over
 *   cinfo->num_components (+0x34) calling upsample->methods[ci] (+0x0c in
 *   cinfo->upsample at +0x15c) with (cinfo, compptr, input_buf[ci] + in_row,
 *   output_buf[ci] + compptr->v_samp_factor * out_row_scale).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (144/144 B span, 0 differing bytes, 0 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef unsigned char *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;

typedef struct ComponentInfo {
    int pad0[3];
    int v_samp_factor;
    int pad10[17];
} ComponentInfo;

typedef struct Upsample Upsample;
typedef struct Decompress Decompress;
typedef void (__fastcall *UpsampleMethod)(Decompress *cinfo, ComponentInfo *compptr,
                                          JSAMPARRAY input_data, JSAMPARRAY output_data);

struct Upsample {
    int pad0[3];
    UpsampleMethod methods[4];
};

struct Decompress {
    int pad0[13];
    int num_components;
    int pad38[1];
    ComponentInfo *comp_info;
    int pad40[71];
    Upsample *upsample;
};

void __fastcall t_4998f0(Decompress *cinfo, JSAMPIMAGE input_buf, unsigned int in_row,
                         JSAMPIMAGE output_buf, unsigned int out_row_scale)
{
    Upsample *upsample = cinfo->upsample;
    int ci;
    ComponentInfo *compptr;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components; ci++, compptr++) {
        (*upsample->methods[ci])(cinfo, compptr,
            input_buf[ci] + in_row,
            output_buf[ci] + compptr->v_samp_factor * out_row_scale);
    }
}
