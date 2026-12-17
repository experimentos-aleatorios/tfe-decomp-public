#include <windows.h>
#include <string.h>

/*
 * src/g30/t_4717a0.c -- Clean C reconstruction of 0x004717a0 (1172 B code / 1184 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004717a0..0x00471c40 (TU 30, GAME), void __fastcall t_4717a0(void).
 * - Semantics: Enumerates Windows logical drives via GetLogicalDriveStringsA /
 *   GetDriveTypeA / GetVolumeInformationA into g_00a86858[40] (PathEntry table),
 *   normalizes drive prefixes via _strupr (fn_4a9e60), then queries
 *   GetCurrentDirectoryA and matches the current drive against g_00a86858 into
 *   g_00a864b0 (current relative path + active PathEntry at +0x100 = g_00a865b0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct PathEntry {
    char name[256];
    int  id1;
    int  id2;
    int  used;
    int  reserved;
} PathEntry;

typedef struct CurDirState {
    char      path[256];
    PathEntry drive;
} CurDirState;

extern CurDirState g_00a864b0;
extern int g_00a866d4;
extern PathEntry g_00a86858[40];

extern char g_004b98b4[];
extern char g_004b98bc[];
extern char g_004b98c4[];
extern char g_004b98cc[];
extern char g_004b98d4[];
extern char g_004b98dc[];

extern void __fastcall fn_45bc90(char *path);
extern void __cdecl fn_4a9e60(char *path);

void __fastcall t_4717a0(void)
{
    unsigned int count;
    int netId;
    char *p;
    int removableId;
    int cdId;
    int fixedId;
    char buf[0x100];
    char vol[0x100];
    int i;
    int e;

    i = 0;
    count = 0;
    netId = 1;
    cdId = 1;
    fixedId = 1;
    removableId = 1;

    GetLogicalDriveStringsA(0x100, buf);
    p = buf;
    e = 0;

    for (;;) {
        g_00a86858[e].name[i] = *p;
        i++;
        p++;
        g_00a86858[e].used = 0;
        if (*p == 0) {
            switch (GetDriveTypeA(g_00a86858[e].name)) {
            case DRIVE_REMOVABLE:
                g_00a86858[e].id1 = 1;
                g_00a86858[e].id2 = removableId++;
                g_00a86858[e].used = 1;
                break;
            case DRIVE_FIXED:
                g_00a86858[e].id1 = 10;
                g_00a86858[e].id2 = fixedId++;
                g_00a86858[e].used = 1;
                break;
            case DRIVE_REMOTE:
                GetVolumeInformationA(g_00a86858[e].name, vol, 0xff, 0, 0, 0, 0, 0);
                if (g_00a866d4 != 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 30;
                    g_00a86858[e].id2 = netId++;
                } else if (strcmp(vol, g_004b98dc) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 31;
                    g_00a86858[e].id2 = 1;
                } else if (strcmp(vol, g_004b98d4) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 35;
                    g_00a86858[e].id2 = 1;
                } else if (strcmp(vol, g_004b98cc) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 32;
                    g_00a86858[e].id2 = 1;
                } else if (strcmp(vol, g_004b98c4) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 34;
                    g_00a86858[e].id2 = 1;
                } else if (strcmp(vol, g_004b98bc) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 33;
                    g_00a86858[e].id2 = 1;
                } else if (strcmp(vol, g_004b98b4) == 0) {
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id1 = 36;
                    g_00a86858[e].id2 = 1;
                } else {
                    g_00a86858[e].id1 = 30;
                    g_00a86858[e].used = 1;
                    g_00a86858[e].id2 = netId++;
                }
                break;
            case DRIVE_CDROM:
                g_00a86858[e].id1 = 20;
                g_00a86858[e].id2 = cdId++;
                g_00a86858[e].used = 1;
                break;
            default:
                g_00a86858[e].id1 = 0xffff;
                g_00a86858[e].used = 1;
                break;
            }
            g_00a86858[e].name[2] = '\0';
            fn_4a9e60(g_00a86858[e].name);
            p++;
            count++;
            e++;
            i = 0;
            if (*p == 0) {
                break;
            }
        }
    }

    GetCurrentDirectoryA(0x100, buf);
    fn_4a9e60(buf);

    if (buf[1] == ':') {
        strcpy(g_00a864b0.path, buf + 3);
        fn_45bc90(g_00a864b0.path);
        buf[2] = '\0';

        if (count > 0) {
            PathEntry *entry = g_00a86858;
            unsigned int m = count;
            do {
                if (strcmp(buf, entry->name) == 0 && entry->used == 1) {
                    memcpy(&g_00a864b0.drive, entry, sizeof(PathEntry));
                }
                entry++;
            } while (--m != 0);
        }
    } else {
        strcpy(g_00a864b0.path, buf);
        g_00a864b0.drive.name[0] = '\0';
        g_00a864b0.drive.id1 = 0xffff;
    }
}
