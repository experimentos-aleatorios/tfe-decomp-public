/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c7d0..0x0040c9da (522 B code / 528 B span, TU 0, GAME).
 * - __fastcall(ecx=obj): iterative stack traversal over node hierarchy, computes
 *   mesh AABB / bounding-sphere radius via mesh->verts[i], submits to fn_40c780.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct SVec {
    short x, y, z, w;
} SVec;

typedef struct Mesh {
    unsigned char pad0[4];
    unsigned char count;
    unsigned char pad5[3];
    SVec *verts;
} Mesh;

typedef struct Node {
    unsigned char pad0[4];
    struct Node *next;
    unsigned char pad8[4];
    struct Node *child;
    short field_10[3];
    unsigned char pad16[0x22];
    Mesh *mesh;
    unsigned char pad3c[4];
    short field_40[3];
    unsigned char pad46;
    unsigned char flags;
} Node;

typedef struct Obj {
    unsigned char pad0[4];
    Node *node;
    void *data;
    short x;
    short y;
    short z;
    short pad12;
    short field_14;
    short field_16;
    short field_18;
    unsigned char pad1a[0x12];
    unsigned char flags_2c;
} Obj;

extern char g_00a5c680[];
extern short g_00a37c74;

extern void __fastcall fn_44e710(Obj *c, void *ctxArg);
extern void __fastcall fn_44e840(Node *n, void *ctxArg);
extern void __fastcall fn_40c600(Node *n, SVec *dst);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_418d80(void);
extern void __fastcall fn_40c780(SVec *a, int b);

void __fastcall t_40c7d0(Obj *obj)
{
    Node *node;
    int count;
    SVec vec;
    Node *stack[16];

    node = obj->node;
    count = 0;

    obj->flags_2c &= ~1;

    vec.x = -obj->x;
    node->field_10[0] = vec.x;
    vec.y = obj->y;
    node->field_10[1] = vec.y;
    vec.z = obj->z;
    node->field_10[2] = vec.z;

    node->field_40[0] = obj->field_14;
    node->field_40[1] = obj->field_16;
    node->field_40[2] = obj->field_18;

    if (obj->data != 0)
        fn_44e710(obj, g_00a5c680);
    else
        fn_44e840(node, g_00a5c680);

    for (;;) {
        if (count != 0) {
            count--;
            node = stack[count];
        }

        for (;;) {
            if ((node->flags & 1) == 0) {
                Mesh *mesh = node->mesh;
                if (mesh != 0 && mesh->verts != 0) {
                    SVec *p;
                    int min_x, max_x, min_y, max_y, min_z, max_z, n;

                    fn_40c600(node, &vec);
                    p = mesh->verts;
                    n = mesh->count;
                    max_x = p->x;
                    min_x = max_x;
                    min_y = p->y;
                    max_y = min_y;
                    min_z = p->z;
                    max_z = min_z;

                    {
                        int i;
                        for (i = 1; i < n; i++) {
                            if (min_x > mesh->verts[i].x) min_x = mesh->verts[i].x;
                            if (min_y > mesh->verts[i].y) min_y = mesh->verts[i].y;
                            if (min_z > mesh->verts[i].z) min_z = mesh->verts[i].z;
                            if (max_x < mesh->verts[i].x) max_x = mesh->verts[i].x;
                            if (max_y < mesh->verts[i].y) max_y = mesh->verts[i].y;
                            if (max_z < mesh->verts[i].z) max_z = mesh->verts[i].z;
                        }
                    }

                    {
                        short cx, cy, cz;
                        int dx, dy, dz;
                        int r, t;
                        cx = (short)((max_x + min_x) / 2);
                        cy = (short)((max_y + min_y) / 2);
                        cz = (short)((max_z + min_z) / 2);
                        dx = cx - min_x;
                        dy = cy - min_y;
                        dz = cz - min_z;
                        r = fn_41ae40(dx * dx + dy * dy + dz * dz);
                        t = (fn_418d80() & 0x40) + r * 3;
                        vec.y = obj->y;
                        vec.w = (short)t;
                        fn_40c780(&vec, g_00a37c74);
                    }
                }
            }

            if (node->child != 0) {
                stack[count++] = node->child;
            }

            node = node->next;
            if (node == 0)
                break;
        }

        if (count == 0)
            break;
    }
}
