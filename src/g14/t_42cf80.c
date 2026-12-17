/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0042cf80..0x0042d030 (TU 14, GAME).
 * __fastcall: ecx=index, edx=param (short).
 */

typedef struct Slot4 {
    short value;
    short pad;
} Slot4;

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

extern Slot4 g_00a380a0[8];
extern AnimInfo *g_00a2fa00;

extern void __fastcall fn_43b0f0(int index, void *out);
extern void __fastcall fn_424b60(void *cmd, int code, int zero, int val);

void __fastcall t_42cf80(int index, short param)
{
    short cmd[3];
    char buf[12];
    int i;
    int val;

    val = index + 1;

    for (i = 0; i < 8; i++) {
        if ((int)g_00a380a0[i].value == val)
            return;
    }

    fn_43b0f0(index, buf);

    if (param == 1)
        cmd[1] = -(short)*(int *)(buf + 8);
    else
        cmd[1] = -(short)*(int *)(buf + 10);

    {
        AnimInfo *a = g_00a2fa00 + index;
        cmd[0] = a->fieldA;
        cmd[2] = a->fieldC;
    }

    for (i = 0; i < 8; i++) {
        if (g_00a380a0[i].value == 0) {
            g_00a380a0[i].value = (short)val;
            fn_424b60(cmd, 0x1b, 0, val);
            return;
        }
    }
}
