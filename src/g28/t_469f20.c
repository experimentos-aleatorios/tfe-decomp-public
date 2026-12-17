/*
 * PORT NOTES: PC.EXE VA 0x00469f20 (1360 B span, TU 28, GAME).
 * __fastcall(ecx=cmd, edx=count), one stack int arg; ret 0x4; FPO frame 0x6c.
 * Decodes four XOR-masked (0xa5a5a5a5) vertex pointers out of the command,
 * rejects fully clipped sets, projects them through fn_477ae0, optionally
 * re-merges via fn_47a310, then appends polys to g_0077ec10 / g_0073ec10 and
 * vertices to g_006b2c10. MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct Vtx {
    float f00;
    float f04;
    float f08;
    unsigned char pad0c[8];
    float f14;
    float f18;
    float f1c;
    unsigned char pad20[4];
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
    unsigned char b27;
} Vtx;

typedef struct VtxRef {
    unsigned int ptr;
    unsigned char x;
    unsigned char y;
    unsigned short w;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char pad;
} VtxRef;

typedef struct Cmd {
    unsigned char pad00[4];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char flags;
    VtxRef v[4];
} Cmd;

typedef struct Rec {
    int f00;
    int f04;
    int f08;
    int f0c;
    int pad10;
    int f14;
    int f18;
} Rec;

typedef struct DrawRec {
    float x;
    float y;
    int pad08;
    float z;
    int color;
    int pad14;
    float px;
    float py;
} DrawRec;

typedef int (__stdcall *MergeFn)(int);

extern int g_004b7e60, g_004b7e64, g_004b7e68, g_004b7e6c, g_004b7e7c;
extern unsigned int g_004b5c80, g_0051057c, g_00510580;
extern float g_0069e280, g_0069e284;
extern const float g_004aa414, g_004aa418;
extern DrawRec g_006b2c10[];
extern Rec g_0073ec10[], g_0077ec10[];
extern int g_0079ed90, g_0079eda0, g_0079eda4, g_0079edac;

extern float __stdcall fn_469ad0(float x);
extern int __fastcall fn_477a70(int index, int param, int x, int y);
extern int __fastcall fn_477ae0(int slot, int key, int *px, int *py, int *pz, int mode);
extern int __fastcall fn_47a310(MergeFn merge, Vtx **arr, int n, float thr);
extern int __fastcall fn_47bc20(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern int __stdcall fn_479c50(int x);

#define MAGIC 0xa5a5a5a5u

int __fastcall t_469f20(Cmd *obj, int count, int arg0)
{
    int base_y, base_x;
    float scale;
    int hits;
    int renorm;
    int depth;
    float norm_z;
    Vtx *slots[20];
    int i, ret24, tex, tmp, slot, idx;
    unsigned char r, g, b;
    float inv, u;
    Vtx *v;
    Vtx **p;

    scale = 1.0f;
    if (g_004b7e6c != 0 || count != 3) {
    if (g_004b7e68 != 0 || count != 4) {
    if (g_004b7e60 != 0) {
    if (g_004b7e64 != 0) {

    slots[0] = (Vtx *)(obj->v[0].ptr ^ MAGIC);
    slots[1] = (Vtx *)(obj->v[1].ptr ^ MAGIC);
    if (count == 3) {
        slots[2] = (Vtx *)(obj->v[2].ptr ^ MAGIC);
    } else {
        slots[3] = (Vtx *)(obj->v[2].ptr ^ MAGIC);
        slots[2] = (Vtx *)(obj->v[3].ptr ^ MAGIC);
    }
    renorm = 0;
    if (slots[0]->f08 == g_004aa418) {
        renorm = 1;
        norm_z = fn_469ad0((float)arg0);
    }
    hits = 0;
    { int h = 0;
      for (i = 0; i < count; i++)
          if (!(slots[i]->f14 > g_004aa414))
              h++;
      hits = h;
      if (h == count)
          return 0;
    }

    b = obj->b; g = obj->g; r = obj->r;
    v = slots[0];
    v->b24 = r; v->b25 = g; v->b26 = b;
    b = obj->v[0].b; g = obj->v[0].g; r = obj->v[0].r;
    v = slots[1];
    v->b24 = r; v->b25 = g; v->b26 = b;
    if (count == 3) {
        b = obj->v[1].b; g = obj->v[1].g; r = obj->v[1].r;
        v = slots[2];
        v->b24 = r; v->b25 = g; v->b26 = b;
    } else {
        b = obj->v[2].b; g = obj->v[2].g; r = obj->v[2].r;
        v = slots[2];
        v->b24 = r; v->b25 = g; v->b26 = b;
        b = obj->v[1].b; g = obj->v[1].g; r = obj->v[1].r;
        v = slots[3];
        v->b24 = r; v->b25 = g; v->b26 = b;
    }

    if (g_004b5c80 == 0x100u) {
        base_x = obj->v[0].x;
        base_y = obj->v[0].y;
    } else {
        base_x = g_0051057c;
        base_y = g_00510580;
        if (obj->flags & 2) {
            scale = 0.002f;
            if (obj->v[1].w & ~0x1f)
                scale = 0.001f;
        } else {
            scale = 0.001f;
        }
    }
    if (!(obj->flags & 2))
        slot = -1;
    else
        slot = (obj->v[1].w >> 5) & 3;
    ret24 = fn_477ae0(obj->v[1].w, obj->v[0].w, &base_x, &base_y, &depth, slot);

    inv = 1.0f / (float)depth;
    tmp = obj->v[0].x - base_x;
    slots[0]->f18 = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->v[0].y - base_y;
    slots[0]->f1c = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->v[1].x - base_x;
    slots[1]->f18 = ((float)tmp - (-0.5f)) * inv;
    tmp = obj->v[1].y - base_y;
    slots[1]->f1c = ((float)tmp - (-0.5f)) * inv;
    if (count == 3) {
        u = (float)(obj->v[2].x - base_x);
        slots[2]->f18 = (u - (-0.5f)) * inv;
        u = (float)(obj->v[2].y - base_y);
        slots[2]->f1c = (u - (-0.5f)) * inv;
    } else {
        u = (float)(obj->v[3].x - base_x);
        slots[2]->f18 = (u - (-0.5f)) * inv;
        u = (float)(obj->v[3].y - base_y);
        slots[2]->f1c = (u - (-0.5f)) * inv;
        u = (float)(obj->v[2].x - base_x);
        slots[3]->f18 = (u - (-0.5f)) * inv;
        u = (float)(obj->v[2].y - base_y);
        slots[3]->f1c = (u - (-0.5f)) * inv;
    }

    if (hits)
        count = fn_47a310(fn_479c50, slots, count, 0.5f);
    if (ret24 > g_0079ed90)
        g_0079ed90 = ret24;
    tex = fn_477a70(obj->v[1].w, obj->v[0].w, base_x, base_y);
    if (tex) {
        idx = g_0079eda4;
        scale *= g_0069e284;
        g_0077ec10[idx].f18 = g_0079edac;
        g_0077ec10[idx].f00 = ret24;
        g_0077ec10[idx].f14 = count;
        g_0077ec10[idx].f04 = g_004b7e7c;
        g_0077ec10[idx].f08 = tex;
        g_0077ec10[idx].f0c = -1;
        g_0079eda4 = idx + 1;
    } else {
        idx = g_0079eda0;
        g_0073ec10[idx].f18 = g_0079edac;
        scale *= g_0069e280;
        g_0073ec10[idx].f00 = ret24;
        g_0073ec10[idx].f14 = count;
        g_0073ec10[idx].f04 = g_004b7e7c;
        g_0073ec10[idx].f08 = 0;
        g_0079eda0 = idx + 1;
    }

    if (count > 0) {
        p = slots;
        i = count;
        do {
            if (renorm)
                (*p)->f08 = norm_z;
            v = *p;
            { float x = v->f00; g_006b2c10[g_0079edac].x = x; }
            { float y = v->f04; g_006b2c10[g_0079edac].y = y; }
            { float z = v->f08 * scale; g_006b2c10[g_0079edac].z = z; }
            { float px = v->f18; g_006b2c10[g_0079edac].px = px; }
            { float py = v->f1c; g_006b2c10[g_0079edac].py = py; }
            g_006b2c10[g_0079edac].color = fn_47bc20(v->b24, v->b25, v->b26, 0);
            g_0079edac++;
            p++;
        } while (--i);
    }
    return 1;
    }}}}
    return 0;
}
