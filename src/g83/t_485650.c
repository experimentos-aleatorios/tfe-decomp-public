/*
 * src/game/t_485650.c -- Clean C reconstruction of 0x00485650 (13 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485650..0x0048565f.
 * - Semantics: through a pointer-to-pointer indirect handle, clear two integer
 *   fields at offsets 0x6c and 0x14 of the pointed-to game object.
 * - Inputs: ECX points to a structure whose first member is a GameObject pointer;
 *   that pointer is loaded twice, and each load is followed by a store of zero.
 * - Outputs: no return value; the two object fields are set to zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct GameObject {
    char pad00[0x14];
    int field14;
    char pad18[0x54];
    int field6c;
} GameObject;

typedef struct GameObjectHandle {
    GameObject *object;
} GameObjectHandle;

void __fastcall t_485650(GameObjectHandle *handle)
{
    GameObject *object = handle->object;

    object->field6c = 0;
    handle->object->field14 = 0;
}
