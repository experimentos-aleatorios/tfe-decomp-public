/*
 * probes/r_49ab40/cand.c -- Clean C reconstruction of 0x0049ab40 (899 B code / 912 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049ab40..0x0049aece (TU 101, GAME).
 * - Semantics: IJG libjpeg validate_script() from jcmaster.c. Validates
 *   cinfo->scan_info[0..num_scans-1] for sequential vs progressive mode,
 *   checks component indices, Ss/Se/Ah/Al progression rules, and verifies
 *   all components have DC/all coefficients encoded.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#define MAX_COMPONENTS    10
#define MAX_COMPS_IN_SCAN 4
#define DCTSIZE2          64

typedef struct Obj49AB40 Obj49AB40;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(Obj49AB40 *cinfo); /* +0x00 */
    unsigned char pad04[0x10];
    int msg_code;                                    /* +0x14 */
    int msg_parm[2];                                 /* +0x18 */
} ErrMgr;

typedef struct ScanInfo {
    int comps_in_scan;                               /* +0x00 */
    int component_index[MAX_COMPS_IN_SCAN];          /* +0x04 */
    int Ss;                                          /* +0x14 */
    int Se;                                          /* +0x18 */
    int Ah;                                          /* +0x1c */
    int Al;                                          /* +0x20 */
} ScanInfo;

struct Obj49AB40 {
    ErrMgr *err;                                     /* +0x00 */
    unsigned char pad04[0x30];
    int num_components;                              /* +0x34 */
    unsigned char pad38[0x68];
    int num_scans;                                   /* +0xa0 */
    ScanInfo *scan_info;                             /* +0xa4 */
    unsigned char padA8[0x34];
    int progressive_mode;                            /* +0xdc */
};

void __fastcall t_49ab40(Obj49AB40 *cinfo)
{
    ScanInfo *scanptr;
    int scanno, ncomps, ci, coefi;
    int Ss, Se, Ah, Al;
    int last_bitpos[MAX_COMPONENTS][DCTSIZE2];
    int component_sent[MAX_COMPONENTS];
    int *last_bitpos_ptr;

    if (cinfo->num_scans <= 0) {
        cinfo->err->msg_code = 0x11;
        cinfo->err->msg_parm[0] = 0;
        cinfo->err->error_exit(cinfo);
    }

    scanptr = cinfo->scan_info;
    if (scanptr->Ss != 0 || scanptr->Se != DCTSIZE2 - 1) {
        cinfo->progressive_mode = 1;
        for (ci = 0; ci < cinfo->num_components; ci++)
            for (coefi = 0; coefi < DCTSIZE2; coefi++)
                last_bitpos[ci][coefi] = -1;
    } else {
        cinfo->progressive_mode = 0;
        for (ci = 0; ci < cinfo->num_components; ci++)
            component_sent[ci] = 0;
    }

    for (scanno = 1; scanno <= cinfo->num_scans; scanptr++, scanno++) {
        ncomps = scanptr->comps_in_scan;
        if (ncomps <= 0 || ncomps > MAX_COMPS_IN_SCAN) {
            cinfo->err->msg_code = 0x18;
            cinfo->err->msg_parm[0] = ncomps;
            cinfo->err->msg_parm[1] = MAX_COMPS_IN_SCAN;
            cinfo->err->error_exit(cinfo);
        }
        for (ci = 0; ci < ncomps; ci++) {
            int compno = scanptr->component_index[ci];
            if (compno < 0 || compno >= cinfo->num_components) {
                cinfo->err->msg_code = 0x11;
                cinfo->err->msg_parm[0] = scanno;
                cinfo->err->error_exit(cinfo);
            }
            if (ci > 0 && compno <= scanptr->component_index[ci - 1]) {
                cinfo->err->msg_code = 0x11;
                cinfo->err->msg_parm[0] = scanno;
                cinfo->err->error_exit(cinfo);
            }
        }
        Ss = scanptr->Ss;
        Se = scanptr->Se;
        Ah = scanptr->Ah;
        Al = scanptr->Al;
        if (cinfo->progressive_mode) {
            if (Ss < 0 || Ss >= DCTSIZE2 || Se < Ss || Se >= DCTSIZE2 ||
                Ah < 0 || Ah > 13 || Al < 0 || Al > 13) {
                cinfo->err->msg_code = 0x0f;
                cinfo->err->msg_parm[0] = scanno;
                cinfo->err->error_exit(cinfo);
            }
            if (Ss == 0) {
                if (Se != 0) {
                    cinfo->err->msg_code = 0x0f;
                    cinfo->err->msg_parm[0] = scanno;
                    cinfo->err->error_exit(cinfo);
                }
            } else {
                if (ncomps != 1) {
                    cinfo->err->msg_code = 0x0f;
                    cinfo->err->msg_parm[0] = scanno;
                    cinfo->err->error_exit(cinfo);
                }
            }
            for (ci = 0; ci < ncomps; ci++) {
                last_bitpos_ptr = &last_bitpos[scanptr->component_index[ci]][0];
                if (Ss != 0 && last_bitpos_ptr[0] < 0) {
                    cinfo->err->msg_code = 0x0f;
                    cinfo->err->msg_parm[0] = scanno;
                    cinfo->err->error_exit(cinfo);
                }
                for (coefi = Ss; coefi <= Se; coefi++) {
                    if (last_bitpos_ptr[coefi] < 0) {
                        if (Ah != 0) {
                            cinfo->err->msg_code = 0x0f;
                            cinfo->err->msg_parm[0] = scanno;
                            cinfo->err->error_exit(cinfo);
                        }
                    } else {
                        if (Ah != last_bitpos_ptr[coefi] || Al != Ah - 1) {
                            cinfo->err->msg_code = 0x0f;
                            cinfo->err->msg_parm[0] = scanno;
                            cinfo->err->error_exit(cinfo);
                        }
                    }
                    last_bitpos_ptr[coefi] = Al;
                }
            }
        } else {
            if (Ss != 0 || Se != DCTSIZE2 - 1 || Ah != 0 || Al != 0) {
                cinfo->err->msg_code = 0x0f;
                cinfo->err->msg_parm[0] = scanno;
                cinfo->err->error_exit(cinfo);
            }
            for (ci = 0; ci < ncomps; ci++) {
                int compno = scanptr->component_index[ci];
                if (component_sent[compno]) {
                    cinfo->err->msg_code = 0x11;
                    cinfo->err->msg_parm[0] = scanno;
                    cinfo->err->error_exit(cinfo);
                }
                component_sent[compno] = 1;
            }
        }
    }

    if (cinfo->progressive_mode) {
        for (ci = 0; ci < cinfo->num_components; ci++) {
            if (last_bitpos[ci][0] < 0) {
                cinfo->err->msg_code = 0x2c;
                cinfo->err->error_exit(cinfo);
            }
        }
    } else {
        for (ci = 0; ci < cinfo->num_components; ci++) {
            if (!component_sent[ci]) {
                cinfo->err->msg_code = 0x2c;
                cinfo->err->error_exit(cinfo);
            }
        }
    }
}
