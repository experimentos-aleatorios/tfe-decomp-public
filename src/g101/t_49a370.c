/*
 * probes/r_49a370/cand.c -- Clean C reconstruction of 0x0049a370 (216 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a370..0x0049a450 (TU 101, GAME).
 * - Semantics: libjpeg rgb_ycc_start (jccolor.c). Allocates 2048 INT32s via
 *   cinfo->mem->alloc_small and populates the 8x256 fixed-point RGB->YCbCr lookup table.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#define MAXJSAMPLE 255
#define CENTERJSAMPLE 128
#define SCALEBITS 16
#define ONE_HALF ((long)1 << (SCALEBITS - 1))
#define CBCR_OFFSET ((long)CENTERJSAMPLE << SCALEBITS)
#define FIX(x) ((long)((x) * (1L << SCALEBITS) + 0.5))

#define R_Y_OFF   0
#define G_Y_OFF   256
#define B_Y_OFF   512
#define R_CB_OFF  768
#define G_CB_OFF  1024
#define B_CB_OFF  1280
#define G_CR_OFF  1536
#define B_CR_OFF  1792
#define TABLE_SIZE 2048

typedef struct MemMgr {
    long *(__fastcall *alloc_small)(void *cinfo, int pool_id, unsigned int sizeofobject);
} MemMgr;

typedef struct CConvert {
    unsigned char pad0[8];
    long *rgb_ycc_tab;
} CConvert;

typedef struct CInfo {
    unsigned char pad0[4];
    MemMgr *mem;
    unsigned char pad8[0x150];
    CConvert *cconvert;
} CInfo;

void __fastcall t_49a370(CInfo *cinfo)
{
    CConvert *cconvert = cinfo->cconvert;
    long *rgb_ycc_tab;
    long i;

    cconvert->rgb_ycc_tab = rgb_ycc_tab =
        cinfo->mem->alloc_small(cinfo, 1, TABLE_SIZE * sizeof(long));

    for (i = 0; i <= MAXJSAMPLE; i++) {
        rgb_ycc_tab[i + R_Y_OFF]  =  FIX(0.29900) * i;
        rgb_ycc_tab[i + G_Y_OFF]  =  FIX(0.58700) * i;
        rgb_ycc_tab[i + B_Y_OFF]  =  FIX(0.11400) * i + ONE_HALF;
        rgb_ycc_tab[i + R_CB_OFF] = (-FIX(0.16874)) * i;
        rgb_ycc_tab[i + G_CB_OFF] = (-FIX(0.33126)) * i;
        rgb_ycc_tab[i + B_CB_OFF] =  FIX(0.50000) * i + CBCR_OFFSET + ONE_HALF - 1;
        rgb_ycc_tab[i + G_CR_OFF] = (-FIX(0.41869)) * i;
        rgb_ycc_tab[i + B_CR_OFF] = (-FIX(0.08131)) * i;
    }
}
