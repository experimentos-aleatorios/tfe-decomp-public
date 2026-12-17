/*
 * Probe r_471d80 candidate
 */
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b98e0[];
int __cdecl fn_45b2b0(int a1, int a2, int a3);
double __fastcall fn_471d50(int a, int b, int c);

__declspec(dllimport) int __stdcall joyGetPosEx(int uJoyID, void *pji);

typedef struct {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwXpos;
    unsigned int dwYpos;
    unsigned int dwZpos;
    unsigned int dwRpos;
    unsigned int dwUpos;
    unsigned int dwVpos;
    unsigned int dwButtons;
    unsigned int dwButtonNumber;
    unsigned int dwPOV;
    unsigned int dwReserved1;
    unsigned int dwReserved2;
} JOYINFOEX;

int __fastcall t_471d80(int a, void *b)
{
    int devId;
    JOYINFOEX info;
    int ok;

    if (g_00a89300 != 0)
    {
        ok = fn_45b2b0(8, (int)g_004b7eb4, (int)g_004b98e0);
    }
    else
    {
        ok = 1;
    }

    if (!ok)
        return 0;

    {
        int esi = a * 0x198;
        if (*(int *)(esi + 0xa824dc) == 0)
            return 0;

        switch (a)
        {
        case 1:
            devId = 0;
            break;
        case 2:
            devId = 1;
            break;
        default:
            /* devId retains its uninitialized stack slot on this path. */
            break;
        }

        info.dwSize = 0x34;
        info.dwFlags = 0xc83;

        if (joyGetPosEx(devId, &info) != 0)
            return 0;

        *(double *)((char *)b + 0x0c) = fn_471d50((int)info.dwXpos, *(int *)(esi + 0xa8236c), *(int *)(esi + 0xa82370));
        *(double *)((char *)b + 0x14) = fn_471d50((int)info.dwYpos, *(int *)(esi + 0xa82374), *(int *)(esi + 0xa82378));

        *(int *)b = (int)info.dwXpos;
        *(int *)((char *)b + 0x04) = (int)info.dwYpos;
        *(int *)((char *)b + 0x24) = (int)info.dwButtons;
    }

    return 1;
}
