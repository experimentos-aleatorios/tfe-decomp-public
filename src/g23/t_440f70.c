/*
 * src/g23/t_440f70.c -- Clean C reconstruction of 0x00440f70 (TU 23, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00440f70..0x00441290 (792 B code / 800 B span, 17 relocs).
 * - __fastcall(ecx=entity, edx=worldY, stack: worldX, context); ret 0x8.
 * - Scans 32-entry g_00a2fc54 dynamic surfaces, picks nearest by vertical distance with
 *   fn_440ad0/fn_440c70/fn_43b0f0; then scans g_00a35f98 spatial grid cell list and
 *   clears the 0x20 visited flags.
 * - Returns 1 if a positive surface hit was found, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ScanEntry {
    short id;
    short flags;
    unsigned char pad04[0x78];
} ScanEntry;

typedef struct AnimInfo {
    unsigned int flags;
    unsigned char pad4[10];
    short yMin;
    short yMax;
    short xMin;
    short xMax;
    unsigned char pad16[14];
} AnimInfo;

typedef struct HitContext {
    unsigned int flags;
    unsigned char pad04[6];
    short field0a;
    unsigned short field0c;
    unsigned short field0e;
} HitContext;

typedef struct Entity {
    unsigned char pad00[0xa4];
    void *field0a4;
    void *field0a8;
    unsigned char pad0ac[0x158];
    int field204;
    unsigned char pad208[0x40];
    unsigned char flags248;
    unsigned char pad249[0x6d];
    short field2b6;
    short field2b8;
    unsigned char pad2ba[4];
    short field2be;
} Entity;

typedef struct BoundsPair {
    unsigned int a;
    int value;
    unsigned int b;
    unsigned int c;
} BoundsPair;

extern ScanEntry g_00a2fc54[];
extern AnimInfo *g_00a2fa00;
extern unsigned short *g_00a35f98;

extern void __fastcall fn_40c380(Entity *entity, void *source, BoundsPair *out);
extern void __fastcall fn_43b0f0(int objectId, HitContext *context);
extern int __fastcall fn_440ad0(int objectId, int worldY, int worldX);
extern int __fastcall fn_440c70(int objectId, int worldY, int worldX, Entity *entity);

int __fastcall t_440f70(Entity *entity, int worldY, int worldX, HitContext *context)
{
    int result;
    int bestPositive;
    int bestNegative;
    int positiveId;
    int negativeId;
    BoundsPair pair1;
    BoundsPair pair2;
    int i;
    int id;
    int distance;
    unsigned short *p;
    unsigned short *listStart;

    bestPositive = 0x186a0;
    bestNegative = 0x186a0;
    positiveId = -1;
    negativeId = -1;
    result = 0;
    context->field0e = 0x80;
    context->field0c = 0x80;

    for (i = 0; i < 32; i++) {
        if (g_00a2fc54[i].flags != 0) {
            id = g_00a2fc54[i].id;
            if (fn_440ad0(id, worldY, worldX) == 0) {
                id = g_00a2fc54[i].id;
                if (fn_440c70(id, worldY, worldX, entity) == 0)
                    continue;
            }
            fn_43b0f0(id, context);
            if (entity == 0)
                return 1;
            distance = 0x186a0;
            if (context->flags & 0x1000) {
                if (entity->field2b8 != 0) {
                    fn_40c380(entity, entity->field0a8, &pair1);
                    fn_40c380(entity, entity->field0a4, &pair2);
                    if (pair1.value > pair2.value)
                        distance = -((entity->field204 + pair2.value)) >> 4;
                    else
                        distance = -((entity->field204 + pair1.value)) >> 4;
                } else {
                    distance = entity->field2b6;
                }
                distance += 0x46 - context->field0a;
            }
            if (distance >= 0) {
                if (distance < bestPositive) {
                    bestPositive = distance;
                    positiveId = id;
                }
            } else {
                distance = -distance;
                if (distance < bestNegative) {
                    bestNegative = distance;
                    negativeId = id;
                }
            }
            g_00a2fa00[id].flags |= 0x20u;
        }
    }

    if (bestPositive < 0x186a0) {
        fn_43b0f0(positiveId, context);
        result = 1;
    }
    if (bestNegative < 0x186a0 && (entity->flags248 & 1) != 0) {
        result = -1;
        entity->field2be = (short)negativeId;
    }

    p = (unsigned short *)((unsigned char *)g_00a35f98 + 4);
    p = (unsigned short *)((unsigned char *)p + p[worldY / 512 + (worldX / 512 << 9) / 8]);
    listStart = p;

    id = *p++;
    while (id != 0xffff) {
        AnimInfo *a;
        a = &g_00a2fa00[id];
        if (worldY >= a->yMin - 0x4a && worldY <= a->yMax + 0x4a &&
            worldX >= a->xMin - 0x4a && worldX <= a->xMax + 0x4a &&
            !(a->flags & 0x20u) &&
            (entity == 0 || (a->flags & 0x5000u) != 0)) {
            if (fn_440ad0(id, worldY, worldX) != 0) {
                if (result != 1)
                    fn_43b0f0(id, context);
                if (entity != 0 && (entity->flags248 & 1) != 0 && result != -1)
                    entity->field2be = (short)id;
                result = 1;
                break;
            }
        }
        id = *p++;
    }

    for (id = 0; id < 32; id++) {
        if (g_00a2fc54[id].flags != 0)
            g_00a2fa00[g_00a2fc54[id].id].flags &= ~0x20u;
    }

    p = listStart;
    if (p != 0) {
        id = *p++;
        while (id != 0xffff) {
            g_00a2fa00[id].flags &= ~0x20u;
            id = *p++;
        }
    }

    return result > 0;
}
