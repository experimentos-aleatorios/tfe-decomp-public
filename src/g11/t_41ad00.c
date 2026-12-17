/*
 * src/g11/t_41ad00.c -- Clean C reconstruction of 0x0041ad00 (47 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ad00 (TU 11), a leaf function taking one object
 *   pointer in ECX (__fastcall) and returning a 16-bit value in AX.
 * - Semantics: reads an optional nested object from the source object. When
 *   bit 0 of the source flag byte is set, the nested object's alternate value
 *   is added to its base value; otherwise only the base value is returned.
 *   A missing object or alternate object yields zero.
 * - Padding arrays preserve the original structure offsets.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ValueBlock ValueBlock;
typedef struct ValueSource ValueSource;
typedef struct ValueOwner ValueOwner;

struct ValueBlock {
    unsigned char unused[0x40];
    short value;
};

struct ValueSource {
    unsigned char unused[4];
    ValueBlock *alternate;
    unsigned char unused2[0x3c];
    short base;
};

struct ValueOwner {
    unsigned char unused[0x20];
    ValueSource *source;
    unsigned char unused2[0x224];
    unsigned char flags;
};

short __fastcall t_41ad00(ValueOwner *owner)
{
    ValueSource *source;
    unsigned short value;

    if (owner != 0 && (source = owner->source) != 0) {
        if ((owner->flags & 1) != 0) {
            if (source->alternate != 0)
                return source->alternate->value + source->base;
        } else {
            value = source->base;
            return (short)value;
        }
    }
    return 0;
}
