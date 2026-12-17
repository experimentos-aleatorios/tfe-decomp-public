/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e010 (403 B code / 416 B span), GAME TU 25.
 * - Builds a list of at most 8 adjusted bone positions from two animation models.
 * - Fastcall inputs: Object* in ECX, BoneOut* in EDX; returns the count in EAX.
 * - Uses typed globals at 0x00a5c6a0 (anim) and 0x00a5c660/2/4 (deltas).
 * - External calls: fn_41f0d0 (model by key), fn_458780 (bone transform).
 */

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct BoneOut {
    int x;
    int y;
    int z;
    int padC;
} BoneOut;

typedef struct KeyPos {
    short x;
    short pad2;
    short y;
    short pad6;
    short z;
    short padA[3];
} KeyPos;

typedef struct Anim {
    unsigned char pad0[6];
    unsigned char count;
    unsigned char pad7[0x39];
} Anim;

typedef struct Model {
    unsigned char pad0[0x38];
    Anim *anim;
    KeyPos *keys;
} Model;

typedef struct Object {
    unsigned char pad0[0x50];
    Model *fallbackModel;
    unsigned char pad54[0x1a4];
    Model *model1f8;
    Model *model1fc;
    unsigned char pad200[0x48];
    unsigned char byte248;
    unsigned char pad249[0xb7];
    unsigned char key0;
    unsigned char key1;
} Object;

extern Anim g_00a5c6a0;
extern short g_00a5c660;
extern short g_00a5c662;
extern short g_00a5c664;

extern Model *__fastcall fn_41f0d0(Object *self, int key);
extern void __fastcall fn_458780(Anim *ref, Vec3s *in, BoneOut *out);

int __fastcall t_44e010(Object *self, BoneOut *bones)
{
    Model *model;
    Model *attached;
    BoneOut *bone;
    short src[3];
    int i;
    int total;

    total = 0;
    attached = self->model1fc;
    model = self->model1f8;

    if (self->byte248 & 1) {
        model = fn_41f0d0(self, self->key1);
        if (!model) {
            if (self->key1 == 9 || self->key1 == 10) {
                model = self->fallbackModel;
            } else {
                model = self->model1f8;
            }
        }

        attached = fn_41f0d0(self, self->key0);
        if (!attached) {
            attached = self->model1fc;
        }
    }

    bone = bones;

    if (model) {
        KeyPos *kf = model->keys;
        for (i = 0; i < (int)model->anim->count && total != 8; i++, total++) {
            src[0] = kf->x;
            src[1] = kf->y;
            src[2] = kf->z;
            fn_458780(&g_00a5c6a0, (Vec3s *)src, bone);
            bone->x = (int)g_00a5c660 - (bone->x >> 1);
            bone->y = (bone->y >> 1) - (int)g_00a5c662;
            bone->z = (bone->z >> 1) - (int)g_00a5c664;
            kf++;
            bone++;
        }
    }

    if (attached) {
        KeyPos *kf2 = attached->keys;
        for (i = 0; i < (int)attached->anim->count && total != 8; i++, total++) {
            src[0] = kf2->x;
            src[1] = kf2->y;
            src[2] = kf2->z;
            fn_458780(&g_00a5c6a0, (Vec3s *)src, bone);
            bone->x = (int)g_00a5c660 - (bone->x >> 1);
            bone->y = (bone->y >> 1) - (int)g_00a5c662;
            bone->z = (bone->z >> 1) - (int)g_00a5c664;
            kf2++;
            bone++;
        }
    }

    return total;
}
