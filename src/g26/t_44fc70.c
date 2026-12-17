/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0044fc70 (TU 26, GAME).
 * Semantics: If owner->field20 is null return 0. Otherwise compute two
 * scaled values from fn_40d010/fn_40cff0 and owner fields at +0x200/+0x208,
 * store shifted into obj+0x138/+0x140, call fn_41ac90 for obj+0x0a, call
 * fn_40c460 to fill local and derive obj+0x02/+0x08, return 1.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

typedef struct ValueOwner {
    char pad00[0x20];
    int  field20;            /* +0x20 */
    char pad24[0x60 - 0x24];
    void *field60;           /* +0x60 */
    char pad64[0x200 - 0x64];
    int  field200;           /* +0x200 */
    char pad204[4];          /* +0x204 */
    int  field208;           /* +0x208 */
} ValueOwner;

typedef struct R44fc70Obj {
    char        pad00[2];    /* +0x00 */
    short       field02;     /* +0x02 */
    char        pad04[4];    /* +0x04 */
    short       field08;     /* +0x08 */
    short       field0A;     /* +0x0a */
    char        pad0C[0x138 - 0x0C];
    int         field138;    /* +0x138 */
    char        pad13C[4];   /* +0x13c */
    int         field140;    /* +0x140 */
    char        pad144[8];   /* +0x144 */
    ValueOwner *owner;       /* +0x14c */
} R44fc70Obj;

extern short __fastcall fn_41ad00(ValueOwner *owner);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_41ac90(int scale, int angle, short *out);
extern void  __fastcall fn_40c460(void *a, void *b);

int __fastcall t_44fc70(R44fc70Obj *obj)
{
    int val;
    char local[8];

    if (obj->owner->field20 == 0)
        return 0;

    val = (short)fn_41ad00(obj->owner);

    obj->field138 = (((int)(short)fn_40d010(val) * 100) >> 14) + (obj->owner->field200 >> 8);
    obj->field140 = (((int)(short)fn_40cff0(val) * 100) >> 14) + (obj->owner->field208 >> 8);

    obj->field138 = obj->field138 << 8;
    obj->field140 = obj->field140 << 8;

    obj->field0A = fn_41ac90(0x12c, 0x8000 - val, (short *)obj);

    fn_40c460(obj->owner->field60, local);

    obj->field08 = 0;
    obj->field02 = (short)(0x28 - *(int *)(local + 2));

    return 1;
}
