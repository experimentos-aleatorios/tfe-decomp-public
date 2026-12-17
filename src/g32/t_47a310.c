/*
 * probes/r_47a310/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047a310 (GAME/TU32), __fastcall, 2 stack args, 318 B code.
 * - Copies the input pointer run into a local array, then runs a two-state pass that
 *   inserts merge results whenever an above/below-threshold transition occurs.
 * - MSVC 5.0 SP3 (/nologo /Gr /O2 /c); inline memcpy and frame layout are intentional.
 */

#include <string.h>

#pragma intrinsic(memcpy)

typedef struct Ent Ent;

typedef struct Ent {
    char pad[0x14];
    float key;
} Ent;

typedef Ent *(__fastcall *MergeFn)(Ent *a, Ent *b, float thr);

int __fastcall t_47a310(MergeFn merge, Ent **arr, int n, float thr)
{
    Ent *tmp[20];
    int flag;
    int i;
    int cnt;

    for (i = 0; i < n; i++)
        tmp[i] = arr[i];

    cnt = 0;
    if (!(tmp[0]->key > thr)) {
        flag = 0;
    } else {
        arr[0] = tmp[0];
        cnt = 1;
        flag = 1;
    }

    for (i = 1; i < n; i++) {
        if (flag) {
            if (!(tmp[i]->key > thr)) {
                flag = 0;
                arr[cnt] = merge(tmp[i - 1], tmp[i], thr);
                cnt++;
            } else {
                arr[cnt] = tmp[i];
                cnt++;
            }
        } else {
            if (tmp[i]->key > thr) {
                flag = 1;
                arr[cnt] = merge(tmp[i], tmp[i - 1], thr);
                cnt++;
                arr[cnt] = tmp[i];
                cnt++;
            }
        }
    }

    if (flag) {
        float k = tmp[0]->key;
        if (!(k > thr)) {
            arr[cnt] = merge(tmp[n - 1], tmp[0], thr);
            cnt++;
        }
    } else {
        float k = tmp[0]->key;
        if (k > thr) {
            arr[cnt] = merge(tmp[0], tmp[n - 1], thr);
            cnt++;
        }
    }

    return cnt;
}
