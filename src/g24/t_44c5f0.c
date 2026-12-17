/* PORT NOTES:
 * Target: PC.EXE VA 0x0044c5f0
 * __fastcall, ecx=self, returns int (1 if found, 0 otherwise)
 * Scans g_00a2d660[0..g_004c651c) for entity with flags248 & 0x20000000
 * within distance squared < 0x4000. On match sets fields and returns 1.
 */
typedef struct Entity {
    char pad0[0x14];
    struct Entity *field_14;
    char pad18[0x08];
    struct Sub20 *field_20;
    char pad24[0x1dc];
    int field_200;
    char pad204[0x04];
    int field_208;
    char pad20c[0x3c];
    unsigned int field_248;
    unsigned int field_24c;
    char pad250[0x44];
    unsigned int field_294;
    char pad298[0x38];
    short field_2d0;
    char pad2d2[0x33];
    unsigned char field_305;
    unsigned char field_306;
    char pad307[0x01];
    unsigned char field_308;
    unsigned char field_309;
} Entity;
typedef struct Sub20 { char pad0[0x04]; struct Sub20_04 *field_04; } Sub20;
typedef struct Sub20_04 { char pad0[0x40]; short field_40; } Sub20_04;

extern int g_004c651c;
extern Entity *g_00a2d660[];
extern int __fastcall fn_41ad00(Entity *e);
extern int __fastcall fn_41ae90(int a, int b);
extern int __fastcall fn_44bed0(int a, int b, int c, int d);

int __fastcall t_44c5f0(Entity *self)
{
    int i;
    Entity *other;
    int dx, dy, distSq, arg, angle;

    for (i = 0; i < g_004c651c; i++) {
        other = g_00a2d660[i];
        if (other->field_248 & 0x20000000) {
            dx = (self->field_200 - other->field_200) >> 8;
            dy = (self->field_208 - other->field_208) >> 8;
            distSq = dx * dx + dy * dy;
            if (distSq < 0x4000) {
                arg = fn_41ad00(self);
                angle = (fn_41ae90(dx, dy) << 4);
                angle -= 0x8000;
                if (fn_44bed0(arg, angle, 0x2aaa, distSq)) {
                    unsigned int f294;
                    unsigned int f24c;
                    Sub20 *s20;
                    short a16;
                    f294 = self->field_294;
                    self->field_306 = 0x7f;
                    f294 &= ~0x18;
                    self->field_305 = 0x0f;
                    self->field_294 = f294;
                    s20 = self->field_20;
                    self->field_309 = 0;
                    self->field_308 = 0;
                    {
                        Sub20_04 *s04 = s20->field_04;
                        a16 = (short)((short)angle - s04->field_40);
                        f24c = self->field_24c;
                        f24c |= 0x10000000;
                        self->field_14 = other;
                        self->field_24c = f24c;
                        self->field_2d0 = a16;
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
