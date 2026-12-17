/* PORT NOTES:
 * Target: PC.EXE VA 0x0047b1d0..0x0047b3b0 (480 B span, TU 32).
 * CSG-style merge/split of 0x28-byte objects by flag bits 1,2,4,8.
 */
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct Obj { unsigned char pad[0x20]; unsigned int flags; } Obj;

extern int (__fastcall *g_007bce50)(Obj *ecx, Obj *edx, Obj *a4, unsigned int bit, void *a1, void *a2);

int __fastcall t_47b1d0(void *param1, void *param2, Obj **arr, int count, Obj *outBuf)
{
    unsigned char buf[0x280];
    unsigned int flags;
    int mask;
    int idx;
    int loopCount;
    Obj **endPtr;

    if (count > 0) {
        Obj *d = (Obj *)buf;
        Obj **s = arr;
        int n = count;
        do {
            memcpy(d, *s, 0x28);
            s++;
            d = (Obj *)((char *)d + 0x28);
            n--;
        } while (n);
    }

    for (mask = 1; mask <= 8; mask <<= 1) {
    idx = 0;
    while (idx < count) {
        if ((arr[idx]->flags & (unsigned int)mask) == 0)
            goto found;
        idx++;
    }
    return 0;

found:
    loopCount = 0;
    if (count < 0)
        goto skip_inner;
    endPtr = arr + count;
    do {
        int next;
        Obj *cur;
        Obj **slot;

        next = idx + 1;
        if (next >= count)
            next = 0;
        cur = arr[idx];
        slot = arr + idx;
        flags = cur->flags;

        if ((arr[next]->flags & (unsigned int)mask) != 0) {
            if ((flags & (unsigned int)mask) == 0) {
                if (count > next) {
                    Obj **p = endPtr;
                    int k = count - next;
                    do {
                        *p = *(p - 1);
                        p--;
                        k--;
                    } while (k != 0);
                }
                if (idx > next)
                    idx++;
                g_007bce50(outBuf, arr[idx], arr[next], (unsigned int)mask, param1, param2);
                arr[next] = outBuf;
                outBuf = (Obj *)((char *)outBuf + 0x28);
                count++;
                endPtr++;
                next++;
            } else {
                if (count == 3)
                    return 0;
                if (idx < count) {
                    Obj **p = slot;
                    int k = count - idx;
                    do {
                        *p = *(p + 1);
                        p++;
                        k--;
                    } while (k != 0);
                }
                if (next > idx)
                    next = idx;
                count--;
                endPtr--;
                loopCount--;
            }
        } else if ((flags & (unsigned int)mask) != 0) {
            g_007bce50(outBuf, arr[idx], arr[next], (unsigned int)mask, param1, param2);
            *slot = outBuf;
            outBuf = (Obj *)((char *)outBuf + 0x28);
        }

        loopCount++;
        idx = next;
    } while (loopCount <= count);

skip_inner:
    ;
    }
    return count;
}