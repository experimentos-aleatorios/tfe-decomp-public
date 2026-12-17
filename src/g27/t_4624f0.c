/*
 * probes/r_4624f0/READABLE.c -- Clean C reconstruction of 0x004624f0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004624f0..0x00462563 (115 B code / 128 B span, TU 27).
 * - Semantics: Queries screen-space origin of the object's window. If the
 *   state at self+0x34 has mode 0x100 at +0x564 and self->field_10 == 1,
 *   converts client (0,0) of state->p578->hwnd (+0x28) to screen coordinates
 *   via USER32!ClientToScreen (IAT 0x004aa20c) and writes them to *outX/*outY.
 *   Otherwise writes 0,0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct tagPOINT {
    long x;
    long y;
} POINT;

typedef struct HWND__ { int unused; } *HWND;
typedef int BOOL;

typedef struct State578 {
    char pad0[0x28];
    HWND hwnd;
} State578;

typedef struct State34 {
    char pad0[0x564];
    int mode564;
    char pad568[0x10];
    State578 *p578;
} State34;

typedef struct Obj4624f0 {
    char pad0[0x10];
    int field_10;
    char pad14[0x20];
    State34 *p34;
} Obj4624f0;

extern BOOL (__stdcall *g_004aa20c)(HWND hWnd, POINT *lpPoint);

void __fastcall t_4624f0(Obj4624f0 *self, int *outX, int *outY)
{
    State34 *s;
    State578 *s578;
    int mode;
    POINT pt;

    s = self->p34;
    mode = s->mode564;
    s578 = s->p578;

    if (mode == 0x100 && self->field_10 == 1) {
        pt.x = 0;
        pt.y = 0;
        g_004aa20c(s578->hwnd, &pt);
        *outX = pt.x;
        *outY = pt.y;
    } else {
        *outX = 0;
        *outY = 0;
    }
}
