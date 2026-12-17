/*
 * src/g82/t_480790.c -- Clean A+ C reconstruction of Kalisto software polygon rasterizer TU
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00480790..0x004817d0 (4 contiguous functions, 4,160 B .text, 114 relocs):
 *     - t_480790 (0x00480790..0x00480ba0, 1,040 B): 4-vertex Z/U/V perspective-setup rasterizer
 *     - t_480ba0 (0x00480ba0..0x00480f30,   912 B): 4-vertex U/V/C Gouraud-textured rasterizer
 *     - t_480f30 (0x00480f30..0x00481440, 1,296 B): N-gon Z/U/V perspective-setup rasterizer
 *     - t_481440 (0x00481440..0x004817d0,   912 B): N-gon flat-fill rasterizer
 * - RECOVERED_RDATA: 24 B shared float constant pool matching PC.EXE 0x004aa60c..0x004aa624:
 *   0.0f, 1.0f, -16.0f, 1.0f/1048576.0f, 0.0625f, 1.0f/65536.0f (emitted natively by CL 11.00.7022).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Vert {
    float x;
    float y;
    float z;
    int iy;
    float u;
    float v;
    float c;
} Vert;

typedef struct Edge {
    Vert *v0;
    Vert *v1;
    int dy_i;
    float prestep;
    float inv_dy;
} Edge;

typedef struct TexInfo {
    int f00;
    int f04;
    int f08;
    int f0c;
} TexInfo;

extern float g_008d0f18;
extern float g_008d0f1c;
extern int g_008d0f20;
extern int g_008d0f24;
extern int g_008d0f28;
extern void *g_008d0f34;
extern int g_008d0f3c;
extern float g_008d0f4c;
extern float g_008d0f50;
extern int g_008d0f58;
extern Edge *g_008d0f5c;
extern int g_008d0f60;
extern float g_008d0f64;
extern float g_008d0f68;
extern float g_008d0f70;
extern float g_008d0f74;
extern unsigned char g_008d0f88[];
extern int g_008d2f88;
extern float g_008d2f98;
extern float g_008d2fac;
extern void __cdecl fn_486cd0(Edge *left, Edge *right);
extern int g_008d0f30;
extern int g_008d0f44;
extern int g_008d0f40;
extern int g_008d2f8c;
extern void __cdecl fn_486da0(void);

void __fastcall t_480790(void (__cdecl *draw_fn)(void), int arg2, Vert **verts, int arg4, int arg5, TexInfo *tex)
{
    Edge listA[20];
    Edge listB[20];
    Edge *pA, *pB;
    int bot_idx, top_idx;
    int i, cur, next, cur2, next2;
    float min_y, max_y;
    Vert *v0, *v1, *v2;
    float dx1, dx2;
    float dz2, du2, dv2, dc2;
    float dy1, dy2;
    float dz1, du1, dv1, dc1;
    float area, inv_area;

    min_y = verts[0]->y;
    max_y = min_y;
    bot_idx = 0;
    top_idx = 0;

    for (i = 1; i < 3; i++) {
        if (verts[i]->y < min_y) {
            min_y = verts[i]->y;
            top_idx = i;
        } else if (verts[i]->y > max_y) {
            max_y = verts[i]->y;
            bot_idx = i;
        }
    }

    v0 = verts[top_idx];
    if (v0->iy == verts[bot_idx]->iy) {
        return;
    }

    next = top_idx + 1;
    if (next >= 3) {
        next = 0;
    }
    v1 = verts[next];

    cur = top_idx - 1;
    if (cur < 0) {
        cur = 2;
    }
    v2 = verts[cur];

    dy2 = v2->y - v0->y;
    dy1 = v1->y - v0->y;
    dx1 = v1->x - v0->x;
    dx2 = v2->x - v0->x;
    area = dx2 * dy1 - dx1 * dy2;

    du2 = v2->u - v0->u;
    dv2 = v2->v - v0->v;
    dz2 = v2->z - v0->z;
    dc2 = v2->c - v0->c;

    du1 = v1->u - v0->u;
    dv1 = v1->v - v0->v;
    dz1 = v1->z - v0->z;
    dc1 = v1->c - v0->c;

    if (area < 0.0f) {
        pA = listA;
        pB = listB;
    } else {
        pA = listB;
        pB = listA;
    }

    {
        int c1 = top_idx, n1;
        do {
            float y0, y1;
            n1 = c1 + 1;
            if (n1 >= 3) {
                n1 = 0;
            }
            y0 = verts[c1]->y;
            y1 = verts[n1]->y;
            if (verts[c1]->iy == verts[n1]->iy) {
                c1 = n1;
                continue;
            }
            pA->v0 = verts[c1];
            pA->v1 = verts[n1];
            pA->dy_i = verts[n1]->iy - verts[c1]->iy;
            pA->prestep = (float)(verts[c1]->iy + 1) - y0;
            pA->inv_dy = 1.0f / (y1 - y0);
            pA++;
            c1 = n1;
        } while (c1 != bot_idx);
    }

    cur2 = top_idx;
    do {
        float y0, y1;
        next2 = cur2 - 1;
        if (next2 < 0) {
            next2 = 2;
        }
        y0 = verts[cur2]->y;
        y1 = verts[next2]->y;
        if (verts[cur2]->iy == verts[next2]->iy) {
            cur2 = next2;
            continue;
        }
        pB->v0 = verts[cur2];
        pB->v1 = verts[next2];
        pB->dy_i = verts[next2]->iy - verts[cur2]->iy;
        pB->prestep = (float)(verts[cur2]->iy + 1) - y0;
        pB->inv_dy = 1.0f / (y1 - y0);
        pB++;
        cur2 = next2;
    } while (cur2 != bot_idx);

    pB->v0 = 0;
    pA->v0 = 0;

    inv_area = 1.0f / area;

    g_008d2fac = (dy1 * dz2 - dz1 * dy2) * inv_area * (-16.0f);
    g_008d0f4c = g_008d2fac * (1.0f / 1048576.0f);
    g_008d0f50 = g_008d2fac * 0.0625f;

    g_008d0f18 = (dy1 * du2 - du1 * dy2) * inv_area * (-16.0f);
    g_008d0f64 = g_008d0f18 * (1.0f / 1048576.0f);
    g_008d0f68 = g_008d0f18 * 0.0625f;

    g_008d0f1c = (dy1 * dv2 - dv1 * dy2) * inv_area * (-16.0f);
    g_008d0f70 = g_008d0f1c * (1.0f / 1048576.0f);
    g_008d0f74 = g_008d0f1c * 0.0625f;

    g_008d2f98 = -((dy1 * dc2 - dc1 * dy2) * inv_area);
    g_008d0f24 = (int)g_008d2f98;

    g_008d0f34 = g_008d0f88;
    fn_486cd0(listB, listA);

    g_008d0f60 = arg2;
    g_008d0f28 = arg4;
    g_008d2f88 = tex->f0c;
    g_008d0f20 = arg5;
    g_008d0f5c = listA;
    g_008d0f58 = tex->f00;
    g_008d0f3c = listB[0].v0->iy;
    draw_fn();
}

void __fastcall t_480ba0(void (__cdecl *draw_fn)(void), int arg2, Vert **verts, int arg4, int arg5, TexInfo *tex)
{
    Edge listA[20];
    Edge listB[20];
    Edge *pA, *pB;
    int bot_idx, top_idx;
    int i, cur, next, cur2, next2;
    float min_y, max_y;
    Vert *v0, *v1, *v2;
    float dx1, dx2;
    float du2, dv2, dc2;
    float dy1, dy2;
    float du1, dv1, dc1;
    float area, inv_area;
    float gu, gv, gc;

    min_y = verts[0]->y;
    max_y = min_y;
    bot_idx = 0;
    top_idx = 0;

    for (i = 1; i < 3; i++) {
        if (verts[i]->y < min_y) {
            min_y = verts[i]->y;
            top_idx = i;
        } else if (verts[i]->y > max_y) {
            max_y = verts[i]->y;
            bot_idx = i;
        }
    }

    v0 = verts[top_idx];
    if (v0->iy == verts[bot_idx]->iy) {
        return;
    }

    next = top_idx + 1;
    if (next >= 3) {
        next = 0;
    }
    v1 = verts[next];

    cur = top_idx - 1;
    if (cur < 0) {
        cur = 2;
    }
    v2 = verts[cur];

    dy2 = v2->y - v0->y;
    dy1 = v1->y - v0->y;
    dx1 = v1->x - v0->x;
    dx2 = v2->x - v0->x;
    area = dx2 * dy1 - dx1 * dy2;

    du2 = v2->u - v0->u;
    dv2 = v2->v - v0->v;
    dc2 = v2->c - v0->c;

    du1 = v1->u - v0->u;
    dv1 = v1->v - v0->v;
    dc1 = v1->c - v0->c;

    if (area < 0.0f) {
        pA = listA;
        pB = listB;
    } else {
        pA = listB;
        pB = listA;
    }

    {
        int c1 = top_idx, n1;
        do {
            float y0, y1;
            n1 = c1 + 1;
            if (n1 >= 3) {
                n1 = 0;
            }
            y0 = verts[c1]->y;
            y1 = verts[n1]->y;
            if (verts[c1]->iy == verts[n1]->iy) {
                c1 = n1;
                continue;
            }
            pA->v0 = verts[c1];
            pA->v1 = verts[n1];
            pA->dy_i = verts[n1]->iy - verts[c1]->iy;
            pA->prestep = (float)(verts[c1]->iy + 1) - y0;
            pA->inv_dy = 1.0f / (y1 - y0);
            pA++;
            c1 = n1;
        } while (c1 != bot_idx);
    }

    cur2 = top_idx;
    do {
        float y0, y1;
        next2 = cur2 - 1;
        if (next2 < 0) {
            next2 = 2;
        }
        y0 = verts[cur2]->y;
        y1 = verts[next2]->y;
        if (verts[cur2]->iy == verts[next2]->iy) {
            cur2 = next2;
            continue;
        }
        pB->v0 = verts[cur2];
        pB->v1 = verts[next2];
        pB->dy_i = verts[next2]->iy - verts[cur2]->iy;
        pB->prestep = (float)(verts[cur2]->iy + 1) - y0;
        pB->inv_dy = 1.0f / (y1 - y0);
        pB++;
        cur2 = next2;
    } while (cur2 != bot_idx);

    pB->v0 = 0;
    pA->v0 = 0;

    inv_area = 1.0f / area;

    gu = -(dy1 * du2 - du1 * dy2) * inv_area;
    gv = -(dy1 * dv2 - dv1 * dy2) * inv_area;
    gc = -(dy1 * dc2 - dc1 * dy2) * inv_area;

    g_008d0f30 = (int)gu;
    g_008d0f44 = (int)gv;
    g_008d0f24 = (int)gc;

    g_008d0f18 = gu * (1.0f / 65536.0f);
    g_008d0f1c = gv * (1.0f / 65536.0f);
    g_008d2fac = gc * (1.0f / 65536.0f);

    g_008d0f34 = g_008d0f88;
    fn_486cd0(listB, listA);

    g_008d0f60 = arg2;
    g_008d0f28 = arg4;
    g_008d2f88 = tex->f0c;
    g_008d0f20 = arg5;
    g_008d0f5c = listA;
    g_008d0f58 = tex->f00;
    g_008d0f3c = listB[0].v0->iy;
    draw_fn();
}

void __fastcall t_480f30(void (__cdecl *draw_fn)(void), int arg2, Vert *verts, int count, int arg4, int arg5, TexInfo *tex)
{
    Edge listA[20];
    Edge listB[20];
    Edge *pA, *pB;
    int bot_idx, top_idx;
    int i, cur, next, flag;
    float min_y, max_y;
    Vert *v0, *v1, *v2;
    float dx1, dx2;
    float dz2, du2, dv2;
    float dy1, dy2;
    float dz1, du1, dv1;
    float area, inv_area;

    min_y = verts[0].y;
    max_y = min_y;
    bot_idx = 0;
    top_idx = 0;

    for (i = 1; i < count; i++) {
        if (verts[i].y < min_y) {
            min_y = verts[i].y;
            top_idx = i;
        } else if (verts[i].y > max_y) {
            max_y = verts[i].y;
            bot_idx = i;
        }
    }

    v0 = &verts[top_idx];
    if (v0->iy == verts[bot_idx].iy) {
        return;
    }

    next = top_idx + 1;
    if (next >= count) {
        next = 0;
    }
    v1 = &verts[next];

    cur = top_idx - 1;
    if (cur < 0) {
        cur = count - 1;
    }
    v2 = &verts[cur];

    dy2 = v2->y - v0->y;
    dy1 = v1->y - v0->y;
    dx1 = v1->x - v0->x;
    dx2 = v2->x - v0->x;
    area = dx2 * dy1 - dx1 * dy2;

    du2 = v2->u - v0->u;
    dv2 = v2->v - v0->v;
    dz2 = v2->z - v0->z;

    du1 = v1->u - v0->u;
    dv1 = v1->v - v0->v;
    dz1 = v1->z - v0->z;

    if (area < 0.0f) {
        pA = listA;
        pB = listB;
    } else {
        pA = listB;
        pB = listA;
    }

    cur = top_idx;
    flag = 0;
    do {
        Vert *vc, *vn;
        float y0, y1;
        next = cur + 1;
        if (next >= count) {
            next = 0;
        }
        vc = &verts[cur];
        vn = &verts[next];
        y0 = vc->y;
        y1 = vn->y;
        if (vc->iy == vn->iy) {
            cur = next;
            continue;
        }
        if (y0 < y1) {
            if (flag) {
                if (vn->y <= pA[-1].v1->y) {
                    cur = next;
                    continue;
                }
                vc->y = pA[-1].v1->y;
                vc->iy = pA[-1].v1->iy;
                if (vc->iy == vn->iy) {
                    cur = next;
                    continue;
                }
                pA->v0 = vc;
                pA->v1 = vn;
                pA->dy_i = vn->iy - vc->iy;
                pA->prestep = (float)(vc->iy + 1) - vc->y;
                pA->inv_dy = 1.0f / (vn->y - vc->y);
                pA++;
            } else {
                pA->v0 = vc;
                pA->v1 = vn;
                pA->dy_i = vn->iy - vc->iy;
                pA->prestep = (float)(vc->iy + 1) - vc->y;
                pA->inv_dy = 1.0f / (vn->y - vc->y);
                pA++;
            }
        } else {
            flag = 1;
        }
        cur = next;
    } while (cur != bot_idx);

    cur = top_idx;
    flag = 0;
    do {
        Vert *vc, *vn;
        float y0, y1;
        next = cur - 1;
        if (next < 0) {
            next = count - 1;
        }
        vc = &verts[cur];
        vn = &verts[next];
        y0 = vc->y;
        y1 = vn->y;
        if (vc->iy == vn->iy) {
            cur = next;
            continue;
        }
        if (y0 < y1) {
            if (flag) {
                if (vn->y <= pB[-1].v1->y) {
                    cur = next;
                    continue;
                }
                vc->y = pB[-1].v1->y;
                vc->iy = pB[-1].v1->iy;
                if (vc->iy == vn->iy) {
                    cur = next;
                    continue;
                }
                pB->v0 = vc;
                pB->v1 = vn;
                pB->dy_i = vn->iy - vc->iy;
                pB->prestep = (float)(vc->iy + 1) - vc->y;
                pB->inv_dy = 1.0f / (vn->y - vc->y);
                pB++;
            } else {
                pB->v0 = vc;
                pB->v1 = vn;
                pB->dy_i = vn->iy - vc->iy;
                pB->prestep = (float)(vc->iy + 1) - vc->y;
                pB->inv_dy = 1.0f / (vn->y - vc->y);
                pB++;
            }
        } else {
            flag = 1;
        }
        cur = next;
    } while (cur != bot_idx);

    pB->v0 = 0;
    pA->v0 = 0;

    inv_area = 1.0f / area;

    g_008d2fac = (dy1 * dz2 - dz1 * dy2) * inv_area * (-16.0f);
    g_008d0f4c = g_008d2fac * (1.0f / 1048576.0f);
    g_008d0f50 = g_008d2fac * 0.0625f;

    g_008d0f18 = (dy1 * du2 - du1 * dy2) * inv_area * (-16.0f);
    g_008d0f64 = g_008d0f18 * (1.0f / 1048576.0f);
    g_008d0f68 = g_008d0f18 * 0.0625f;

    g_008d0f1c = (dy1 * dv2 - dv1 * dy2) * inv_area * (-16.0f);
    g_008d0f70 = g_008d0f1c * (1.0f / 1048576.0f);
    g_008d0f74 = g_008d0f1c * 0.0625f;

    g_008d0f34 = g_008d0f88;
    fn_486cd0(listB, listA);

    g_008d0f60 = arg2;
    g_008d0f28 = arg4;
    g_008d2f88 = tex->f0c;
    g_008d0f20 = arg5;
    g_008d0f5c = listA;
    g_008d0f58 = tex->f00;
    g_008d0f3c = (int)listB[0].v0->y;
    draw_fn();
}

void __fastcall t_481440(Vert *verts, int count, int arg3, TexInfo *tex)
{
    Edge listA[20];
    Edge listB[20];
    Edge *pA, *pB;
    int top_idx, bot_idx;
    int i, cur, next, flag;
    float min_y, max_y;
    Vert *v0, *v1, *v2;
    float area;

    min_y = verts[0].y;
    max_y = min_y;
    bot_idx = 0;
    top_idx = 0;

    for (i = 1; i < count; i++) {
        if (verts[i].y < min_y) {
            min_y = verts[i].y;
            top_idx = i;
        } else if (verts[i].y > max_y) {
            max_y = verts[i].y;
            bot_idx = i;
        }
    }

    if (verts[top_idx].iy == verts[bot_idx].iy) {
        return;
    }

    v0 = &verts[top_idx];
    next = top_idx + 1;
    if (next >= count) {
        next = 0;
    }
    v1 = &verts[next];

    cur = top_idx - 1;
    if (cur < 0) {
        cur = count - 1;
    }
    v2 = &verts[cur];

    area = (v2->x - v0->x) * (v1->y - v0->y) - (v1->x - v0->x) * (v2->y - v0->y);

    if (area < 0.0f) {
        pA = listB;
        pB = listA;
    } else {
        pA = listA;
        pB = listB;
    }

    cur = top_idx;
    flag = 0;
    do {
        Vert *vc, *vn;
        float y0, y1;
        next = cur + 1;
        if (next >= count) {
            next = 0;
        }
        vc = &verts[cur];
        vn = &verts[next];
        y0 = vc->y;
        y1 = vn->y;
        if (vc->iy == vn->iy) {
            cur = next;
            continue;
        }
        if (y0 < y1) {
            if (flag) {
                if (vn->y <= pA[-1].v1->y) {
                    cur = next;
                    continue;
                }
                vc->y = pA[-1].v1->y;
                vc->iy = pA[-1].v1->iy;
                if (vc->iy == vn->iy) {
                    cur = next;
                    continue;
                }
                pA->v0 = vc;
                pA->v1 = vn;
                pA->dy_i = vn->iy - vc->iy;
                pA->prestep = (float)(vc->iy + 1) - vc->y;
                pA->inv_dy = 1.0f / (vn->y - vc->y);
                pA++;
            } else {
                pA->v0 = vc;
                pA->v1 = vn;
                pA->dy_i = vn->iy - vc->iy;
                pA->prestep = (float)(vc->iy + 1) - vc->y;
                pA->inv_dy = 1.0f / (vn->y - vc->y);
                pA++;
            }
        } else {
            flag = 1;
        }
        cur = next;
    } while (cur != bot_idx);

    cur = top_idx;
    flag = 0;
    do {
        Vert *vc, *vn;
        float y0, y1;
        next = cur - 1;
        if (next < 0) {
            next = count - 1;
        }
        vc = &verts[cur];
        vn = &verts[next];
        y0 = vc->y;
        y1 = vn->y;
        if (vc->iy == vn->iy) {
            cur = next;
            continue;
        }
        if (y0 < y1) {
            if (flag) {
                if (vn->y <= pB[-1].v1->y) {
                    cur = next;
                    continue;
                }
                vc->y = pB[-1].v1->y;
                vc->iy = pB[-1].v1->iy;
                if (vc->iy == vn->iy) {
                    cur = next;
                    continue;
                }
                pB->v0 = vc;
                pB->v1 = vn;
                pB->dy_i = vn->iy - vc->iy;
                pB->prestep = (float)(vc->iy + 1) - vc->y;
                pB->inv_dy = 1.0f / (vn->y - vc->y);
                pB++;
            } else {
                pB->v0 = vc;
                pB->v1 = vn;
                pB->dy_i = vn->iy - vc->iy;
                pB->prestep = (float)(vc->iy + 1) - vc->y;
                pB->inv_dy = 1.0f / (vn->y - vc->y);
                pB++;
            }
        } else {
            flag = 1;
        }
        cur = next;
    } while (cur != bot_idx);

    pB->v0 = 0;
    pA->v0 = 0;

    g_008d0f34 = g_008d0f88;
    fn_486cd0(listA, listB);

    g_008d2f88 = tex->f0c;
    g_008d2f8c = arg3;
    g_008d0f58 = tex->f00;
    g_008d0f3c = listA[0].v0->iy;
    g_008d0f40 = verts[bot_idx].iy - listA[0].v0->iy;
    fn_486da0();
}
