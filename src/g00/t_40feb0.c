/* PORT NOTES */
typedef struct AnimInfo { unsigned int field0; unsigned char pad4[6]; short fieldA; short fieldC; unsigned char padE[22]; } AnimInfo;
typedef struct Inner { unsigned char pad0[0x30]; short field30; } Inner;
typedef struct Obj { Inner *inner; unsigned char pad4[8]; short fieldC; short fieldE; short field10; unsigned char pad12[0x16]; unsigned int flags28; unsigned char pad2c[6]; short animIdx; } Obj;
typedef struct ProbeBuf { unsigned int flags0; unsigned char pad4[4]; short field8; short fieldA; } ProbeBuf;
typedef struct SpawnPos { short x; short y; short z; short w; } SpawnPos;
extern AnimInfo *g_00a2fa00;
extern void __fastcall fn_40c7d0(Obj *obj);
extern void __fastcall fn_40fde0(Obj *obj, unsigned int param);
extern void __fastcall fn_41ae10(int a);
extern Obj *__fastcall fn_424b60(void *pos, int type, int a, int b);
extern void __fastcall fn_43b0f0(short idx, ProbeBuf *buf);
void __fastcall t_40feb0(Obj *obj, unsigned int param)
{
    SpawnPos spawn;
    ProbeBuf probe;
    short animIdx;
    int oldNeg;
    int newNeg;
    int limit;
    unsigned int flags;

    animIdx = obj->animIdx;
    if (g_00a2fa00[(unsigned short)animIdx].field0 & 0x8000) {
        return;
    }

    fn_43b0f0(animIdx, &probe);

    oldNeg = -(int)obj->fieldE;
    obj->inner->field30 = (short)(obj->inner->field30 + 0xdc);
    flags = probe.flags0;
    obj->fieldE = (short)(obj->fieldE + (obj->inner->field30 >> 5));
    newNeg = -(int)obj->fieldE;

    if (flags & 0x1000) {
        limit = (int)probe.fieldA;
        if (oldNeg > limit && newNeg <= limit) {
            obj->fieldE = (short)(-probe.fieldA);
            if ((flags & 0x10000000) && (flags & 0x08000000)) {
                fn_40c7d0(obj);
                return;
            }
            if (param & 1) {
                fn_40fde0(obj, param);
            } else {
                obj->flags28 |= 0x04000000;
            }
            if (obj->flags28 & 0x04000000) {
                if (param & 2) {
                    fn_41ae10(0);
                }
                if (param & 4) {
                    spawn.x = obj->fieldC;
                    spawn.y = obj->fieldE;
                    spawn.z = obj->field10;
                    spawn.w = 4;
                    fn_424b60(&spawn, 7, 0x808080, 0);
                }
            }
            return;
        }
    }

    if (flags & 0x4000) {
        limit = (int)probe.field8;
        if (oldNeg > limit && newNeg <= limit) {
            obj->fieldE = (short)(-probe.field8);
            if ((flags & 0x80000000) && (flags & 0x40000000)) {
                fn_40c7d0(obj);
                return;
            }
            if (param) {
                fn_40fde0(obj, param);
            } else {
                obj->flags28 |= 0x04000000;
            }
            if (obj->flags28 & 0x04000000) {
                if (param & 2) {
                    fn_41ae10(0);
                }
                if (param & 4) {
                    spawn.x = obj->fieldC;
                    spawn.y = obj->fieldE;
                    spawn.z = obj->field10;
                    spawn.w = 4;
                    fn_424b60(&spawn, 7, 0x808080, 0);
                }
            }
        }
    }
}
