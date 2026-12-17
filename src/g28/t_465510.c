/*
 * src/g28/t_465510.c -- Clean C 2-function TU reconstruction of 0x00465510..0x00465760 (592 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465510..0x00465760 (TU 28, GAME):
 *   - t_465510 (0x00465510..0x00465640, 298 B code / 304 B span): CreateMaterial + SetMaterial.
 *   - t_465640 (0x00465640..0x00465760, 276 B code / 288 B span): Clamp r/g/b <= 1.0f + SetMaterial.
 * - Shared .rdata: emits exact 8 B float pool (0.0f, 1.0f) at PC.EXE 0x004AA3BC..0x004AA3C4,
 *   referenced live by t_465640's `> 1.0f` comparisons.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct D3DColorValue {
    float r;
    float g;
    float b;
    float a;
} D3DColorValue;

typedef struct D3DMaterial {
    unsigned int dwSize;
    D3DColorValue diffuse;
    D3DColorValue ambient;
    D3DColorValue specular;
    D3DColorValue emissive;
    float power;
    unsigned int hTexture;
    unsigned int dwRampSize;
} D3DMaterial;

typedef struct Obj465510 {
    unsigned char pad_00[0x5e4];
    void *lpD3D;
    unsigned char pad_5e8[0x10];
    void *materials[4];
    int num_materials;
} Obj465510;

typedef long (__stdcall *SetMaterialFn)(void *self, D3DMaterial *mat);

extern const char g_004b789c[];
extern const char g_004b7948[];
extern const char g_004b7954[];

extern int __cdecl fn_45b2b0(int a1, const char *fmt, ...);
extern const char * __fastcall fn_4794e0(int hr);

void * __fastcall t_465510(Obj465510 *p, unsigned int hTex, float r, float g, float b)
{
    void *lpMat;
    D3DMaterial mat;
    int hr;
    void **vtbl;

    if (p->num_materials >= 4) {
        return 0;
    }

    vtbl = *(void ***)p->lpD3D;
    hr = ((int (__stdcall *)(void *, void **, void *))vtbl[5])(p->lpD3D, &lpMat, 0);
    if (hr != 0) {
        return 0;
    }

    mat.dwSize = sizeof(D3DMaterial);
    mat.ambient.r = 0.0f;
    mat.ambient.g = 0.0f;
    mat.ambient.b = 0.0f;
    mat.ambient.a = 1.0f;
    mat.diffuse.r = r;
    mat.diffuse.g = g;
    mat.diffuse.b = b;
    mat.diffuse.a = 1.0f;
    mat.specular.r = 0.0f;
    mat.specular.g = 0.0f;
    mat.specular.b = 0.0f;
    mat.specular.a = 1.0f;
    mat.power = 0.0f;
    mat.emissive.r = 0.0f;
    mat.emissive.g = 0.0f;
    mat.emissive.b = 0.0f;
    mat.emissive.a = 1.0f;
    mat.hTexture = hTex;

    vtbl = *(void ***)lpMat;
    hr = ((int (__stdcall *)(void *, D3DMaterial *))vtbl[3])(lpMat, &mat);
    if (hr != 0) {
        fn_45b2b0(0, g_004b789c, g_004b7948, fn_4794e0(hr));
    }

    p->materials[p->num_materials] = lpMat;
    p->num_materials++;
    return lpMat;
}

int __fastcall t_465640(void *dev, unsigned int hTex, float r, float g, float b)
{
    D3DMaterial mat;
    void **vt;
    long hr;

    if (r > 1.0f)
        r = 1.0f;
    if (g > 1.0f)
        *(unsigned int *)&g = 0x3f800000u;
    if (b > 1.0f)
        b = 1.0f;

    mat.dwSize = sizeof(D3DMaterial);
    mat.diffuse.r = r;
    mat.diffuse.g = g;
    mat.diffuse.b = b;
    mat.ambient.r = 0.0f;
    mat.ambient.g = 0.0f;
    mat.ambient.b = 0.0f;
    mat.ambient.a = 1.0f;
    mat.diffuse.a = 1.0f;
    mat.specular.r = 0.0f;
    mat.specular.g = 0.0f;
    mat.specular.b = 0.0f;
    mat.specular.a = 1.0f;
    mat.power = 0.0f;
    mat.emissive.r = 0.0f;
    mat.emissive.g = 0.0f;
    mat.emissive.b = 0.0f;
    mat.emissive.a = 1.0f;
    mat.hTexture = hTex;

    vt = *(void ***)dev;
    hr = ((SetMaterialFn)vt[3])(dev, &mat);
    if (hr != 0) {
        fn_45b2b0(0, g_004b789c, g_004b7954, fn_4794e0(hr));
    }
    return 1;
}
