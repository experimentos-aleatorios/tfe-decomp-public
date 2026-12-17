/*
 * src/g12/t_41f4e0.c
 * PORT NOTES: pointer/struct-layout reconstruction of t_41f4e0.
 * Walks 16-entry blocks, builds min/max AABBs, scans 48 part slots
 * (skipping slot 8) and their box lists, dispatches colliding entries.
 */
typedef struct ShortVec { short x, y, z, pad; } ShortVec;
typedef struct Entry16 { short x, pad2; short y, pad6; short z, pada; short w, pade; } Entry16;
typedef struct Box { int x, y, z; short w, pad; } Box;
typedef struct PartMeta { unsigned char pad[6]; unsigned char count; } PartMeta;
typedef struct Part { unsigned char pad0[0x38]; PartMeta *meta; Box *boxes; } Part;
typedef struct Self {
    unsigned char pad0[0x30];
    Part *parts[48];
    unsigned char pad1[0x24c - 0xf0];
    unsigned int flags_24c;
    unsigned char pad2[0x2f2 - 0x250];
    unsigned char field_2f2;
    unsigned char field_2f3;
} Self;

extern int __fastcall fn_41f480(Self *self);
extern void __fastcall fn_42ffa0(Self *self, int slot, Box *box, Part *part);
extern unsigned int g_00a2d810;
extern Entry16 *g_00a36698;
extern Self **g_00a366a0;

void __fastcall t_41f4e0(Self *self)
{
    ShortVec max_pts[16];
    ShortVec min_pts[16];
    Box *box;
    Part *part;
    int j, m, n, k, box_count;
    int w;
    int count;
    unsigned int i;

    if (!fn_41f480(self))
        return;
    i = 0;
    while (i < g_00a2d810) {
        unsigned int rem = g_00a2d810 - i;
        count = rem >= 16 ? 16 : (int)rem;
        {
            Entry16 *e = &g_00a36698[i];
            w = e->w;
            for (j = 0; j < count; j++, e++) {
                min_pts[j].x = e->x - w;
                min_pts[j].y = e->y - w;
                min_pts[j].z = e->z - w;
                max_pts[j].x = e->x + w;
                max_pts[j].y = e->y + w;
                max_pts[j].z = e->z + w;
            }
        }
        for (m = 0; m < 48; m++) {
            if (m == 8)
                continue;
            part = self->parts[m];
            if (!part)
                continue;
            box = part->boxes;
            if (!box)
                continue;
            box_count = part->meta->count;
            for (n = 0; n < box_count; n++, box++) {
                for (k = 0; k < j; k++) {
                    w = box->w;
                    if (max_pts[k].x < box->x - w || min_pts[k].x > box->x + w ||
                        max_pts[k].z < box->z - w || min_pts[k].z > box->z + w)
                        continue;
                    if (max_pts[k].y < box->y - w || min_pts[k].y > box->y + w)
                        continue;
                    if (g_00a366a0[i + k]) {
                        if (g_00a366a0[i + k]->field_2f3 == self->field_2f3)
                            continue;
                        if (g_00a366a0[i + k]->field_2f2 == self->field_2f2)
                            continue;
                        if (self->flags_24c & 0x1000000)
                            continue;
                        g_00a366a0[i + k]->flags_24c &= ~2u;
                    }
                    fn_42ffa0(self, (int)(i + k), box, part);
                    return;
                }
            }
        }
        i += 16;
    }
}
