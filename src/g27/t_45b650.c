/* PORT NOTES:
 * - Target: PC.EXE VA 0x0045b650..0x0045ba7f (TU 27, GAME).
 * - Parses a drive/type specification into a short type code and drive number.
 */
#include <string.h>

#pragma intrinsic(memcpy, strcpy, strcmp)

extern short g_00a866b0;
extern short g_00a866b4;

extern const char g_004b686c[]; /* REMOTE_USERS */
extern const char g_004b687c[]; /* REMOTE_TOOLS */
extern const char g_004b688c[]; /* REMOTE_TMP */
extern const char g_004b6898[]; /* REMOTE_DEV2 */
extern const char g_004b68a4[]; /* REMOTE_DEV1 */
extern const char g_004b68b0[]; /* REMOTE_SYS */
extern const char g_004b68bc[]; /* CDROM */
extern const char g_004b68c4[]; /* HDISK */
extern const char g_004b68d8[]; /* FLOPPY */
extern const char g_004b68e0[]; /* REMOTE */

int __fastcall t_45b650(char *src, short *typeOut, short *driveOut, char *dstBuf)
{
    char buf[0x100];
    char *p;
    char c;

    c = *src;
    if (c == '>') {
        *typeOut = g_00a866b0;
        *driveOut = g_00a866b4;
        strcpy(dstBuf, src + 1);
        return 1;
    }

    strcpy(buf, src);
    *driveOut = 1;
    *typeOut = -1;

    p = buf;
    c = *p;
    if (c != ':') {
        goto loop_test;
        do {
            c = p[1];
            p++;
loop_test:
            if (c == ':') break;
        } while (c != 0);
    }

    if (*p == ':') {
        strcpy(dstBuf, p + 1);
        *p = 0;

        if (strcmp(buf, g_004b68b0) == 0) {
            *typeOut = 0x1f;
        } else if (strcmp(buf, g_004b68a4) == 0) {
            *typeOut = 0x23;
        } else if (strcmp(buf, g_004b6898) == 0) {
            *typeOut = 0x20;
        } else if (strcmp(buf, g_004b688c) == 0) {
            *typeOut = 0x21;
        } else if (strcmp(buf, g_004b687c) == 0) {
            *typeOut = 0x22;
        } else if (strcmp(buf, g_004b686c) == 0) {
            *typeOut = 0x24;
        }

        if (*(unsigned short *)typeOut != 0xffff) {
            return 1;
        }

        {
            char c1;
            char c2;

            c1 = p[-1];
            c2 = p[-2];
            if (c1 >= '0' && c1 <= '9') {
                p--;
                if (c2 >= '0' && c2 <= '9') {
                    *driveOut = (short)((c2 - '0') * 10 + (c1 - '0'));
                    p--;
                } else {
                    *driveOut = (short)(c1 - '0');
                }
            }
            *p = 0;
        }

        if (strcmp(buf, g_004b68c4) == 0) {
            *typeOut = 0x0a;
            return 1;
        } else if (strcmp(buf, g_004b68bc) == 0) {
            *typeOut = 0x14;
            return 1;
        } else if (strcmp(buf, g_004b68d8) == 0) {
            *typeOut = 0x01;
            return 1;
        }
        {
            int t;
            t = strcmp(buf, g_004b68e0);
            *typeOut = (short)(0x1e + (t != 0 ? 0xffe1 : 0));
            return 1;
        }
    }

    return 0;
}