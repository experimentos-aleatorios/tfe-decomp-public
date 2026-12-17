/*
 * probes/r_4794e0/READABLE.c -- Clean C reconstruction of 0x004794e0 (1,884 B code / 1,888 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004794e0..0x00479c40 (TU 31, GAME).
 * - Semantics: Maps DirectDraw / Direct3D / D3DRM HRESULT error codes (ECX)
 *   to static diagnostic error string pointers (130 non-default cases across
 *   a binary search tree and 4 inline jump tables, plus default fallback).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (1888/1888 B, differing=0, 217 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern const char g_004bdfc8[];
extern const char g_004bdfe4[];
extern const char g_004bdff0[];
extern const char g_004be00c[];
extern const char g_004be028[];
extern const char g_004be044[];
extern const char g_004be058[];
extern const char g_004be06c[];
extern const char g_004be080[];
extern const char g_004be09c[];
extern const char g_004be0b4[];
extern const char g_004be0c8[];
extern const char g_004be0dc[];
extern const char g_004be0f0[];
extern const char g_004be104[];
extern const char g_004be118[];
extern const char g_004be134[];
extern const char g_004be154[];
extern const char g_004be174[];
extern const char g_004be194[];
extern const char g_004be1b4[];
extern const char g_004be1d4[];
extern const char g_004be1f4[];
extern const char g_004be214[];
extern const char g_004be230[];
extern const char g_004be250[];
extern const char g_004be26c[];
extern const char g_004be28c[];
extern const char g_004be2ac[];
extern const char g_004be2c4[];
extern const char g_004be2e0[];
extern const char g_004be2fc[];
extern const char g_004be31c[];
extern const char g_004be334[];
extern const char g_004be354[];
extern const char g_004be370[];
extern const char g_004be390[];
extern const char g_004be3ac[];
extern const char g_004be3c4[];
extern const char g_004be3e4[];
extern const char g_004be3fc[];
extern const char g_004be414[];
extern const char g_004be464[];
extern const char g_004be49c[];
extern const char g_004be4d4[];
extern const char g_004be518[];
extern const char g_004be550[];
extern const char g_004be5d0[];
extern const char g_004be614[];
extern const char g_004be65c[];
extern const char g_004be690[];
extern const char g_004be6c0[];
extern const char g_004be744[];
extern const char g_004be7ac[];
extern const char g_004be7d0[];
extern const char g_004be838[];
extern const char g_004be858[];
extern const char g_004be884[];
extern const char g_004be8b4[];
extern const char g_004be8d4[];
extern const char g_004be93c[];
extern const char g_004be990[];
extern const char g_004be9e0[];
extern const char g_004bea50[];
extern const char g_004beacc[];
extern const char g_004beb24[];
extern const char g_004beb80[];
extern const char g_004bebe0[];
extern const char g_004bec34[];
extern const char g_004bec5c[];
extern const char g_004becb8[];
extern const char g_004bed00[];
extern const char g_004bed74[];
extern const char g_004bed94[];
extern const char g_004beddc[];
extern const char g_004bee14[];
extern const char g_004bee44[];
extern const char g_004bee9c[];
extern const char g_004beecc[];
extern const char g_004beef4[];
extern const char g_004bef9c[];
extern const char g_004befd8[];
extern const char g_004bf03c[];
extern const char g_004bf094[];
extern const char g_004bf0e0[];
extern const char g_004bf110[];
extern const char g_004bf174[];
extern const char g_004bf1b4[];
extern const char g_004bf1e8[];
extern const char g_004bf238[];
extern const char g_004bf2b8[];
extern const char g_004bf318[];
extern const char g_004bf390[];
extern const char g_004bf3f8[];
extern const char g_004bf464[];
extern const char g_004bf4dc[];
extern const char g_004bf53c[];
extern const char g_004bf598[];
extern const char g_004bf5f8[];
extern const char g_004bf668[];
extern const char g_004bf6c8[];
extern const char g_004bf6e8[];
extern const char g_004bf740[];
extern const char g_004bf75c[];
extern const char g_004bf78c[];
extern const char g_004bf7fc[];
extern const char g_004bf864[];
extern const char g_004bf890[];
extern const char g_004bf8ec[];
extern const char g_004bf954[];
extern const char g_004bf96c[];
extern const char g_004bf9d8[];
extern const char g_004bf9f4[];
extern const char g_004bfa44[];
extern const char g_004bfa68[];
extern const char g_004bfa94[];
extern const char g_004bfadc[];
extern const char g_004bfb10[];
extern const char g_004bfb44[];
extern const char g_004bfb88[];
extern const char g_004bfbdc[];
extern const char g_004bfc20[];
extern const char g_004bfc68[];
extern const char g_004bfc90[];
extern const char g_004bfcd0[];
extern const char g_004bfd0c[];
extern const char g_004bfd34[];
extern const char g_004bfd7c[];
extern const char g_004bfdc0[];
extern const char g_004bfdd4[];

const char * __fastcall t_4794e0(int hr)
{
    switch (hr) {
    case (int)0x80004001:
        return g_004bfdd4;
    case (int)0x80004005:
        return g_004bfdc0;
    case (int)0x8007000e:
        return g_004bfd7c;
    case (int)0x80070057:
        return g_004bfd34;
    case (int)0x88760005:
        return g_004bfd0c;
    case (int)0x8876000a:
        return g_004bfcd0;
    case (int)0x88760014:
        return g_004bfc90;
    case (int)0x88760028:
        return g_004bfc68;
    case (int)0x88760037:
        return g_004bfc20;
    case (int)0x8876005a:
        return g_004bfbdc;
    case (int)0x8876005f:
        return g_004bfb88;
    case (int)0x88760064:
        return g_004bfb44;
    case (int)0x8876006e:
        return g_004bfb10;
    case (int)0x88760078:
        return g_004bfadc;
    case (int)0x88760082:
        return g_004bfa94;
    case (int)0x88760091:
        return g_004bfa68;
    case (int)0x88760096:
        return g_004bfa44;
    case (int)0x887600a0:
        return g_004bf9f4;
    case (int)0x887600aa:
        return g_004bf9d8;
    case (int)0x887600b4:
        return g_004bf96c;
    case (int)0x887600cd:
        return g_004bf954;
    case (int)0x887600d2:
        return g_004bf8ec;
    case (int)0x887600d4:
        return g_004bf890;
    case (int)0x887600d7:
        return g_004bf864;
    case (int)0x887600dc:
        return g_004bf7fc;
    case (int)0x887600e1:
        return g_004bf78c;
    case (int)0x887600e6:
        return g_004bf75c;
    case (int)0x887600f0:
        return g_004bf740;
    case (int)0x887600fa:
        return g_004bf6e8;
    case (int)0x887600ff:
        return g_004bf6c8;
    case (int)0x88760104:
        return g_004bf668;
    case (int)0x88760118:
        return g_004bf5f8;
    case (int)0x88760122:
        return g_004bf598;
    case (int)0x88760136:
        return g_004bf53c;
    case (int)0x88760140:
        return g_004bf4dc;
    case (int)0x8876013d:
        return g_004bf464;
    case (int)0x8876013c:
        return g_004bf3f8;
    case (int)0x8876014a:
        return g_004bf390;
    case (int)0x8876014f:
        return g_004bf318;
    case (int)0x88760154:
        return g_004bf2b8;
    case (int)0x8876015e:
        return g_004bf238;
    case (int)0x88760168:
        return g_004bf1e8;
    case (int)0x8876017c:
        return g_004bfd7c;
    case (int)0x8876017e:
        return g_004bf1b4;
    case (int)0x88760180:
        return g_004bf174;
    case (int)0x88760183:
        return g_004bf110;
    case (int)0x88760190:
        return g_004bf0e0;
    case (int)0x8876019a:
        return g_004bf094;
    case (int)0x887601a4:
        return g_004bf03c;
    case (int)0x887601ae:
        return g_004befd8;
    case (int)0x887601b8:
        return g_004bef9c;
    case (int)0x887601c2:
        return g_004beef4;
    case (int)0x887601cc:
        return g_004beecc;
    case (int)0x887601d6:
        return g_004bee9c;
    case (int)0x887601e0:
        return g_004bee44;
    case (int)0x887601ea:
        return g_004bee14;
    case (int)0x887601fe:
        return g_004beddc;
    case (int)0x88760208:
        return g_004bed94;
    case (int)0x88760219:
        return g_004bed74;
    case (int)0x8876021c:
        return g_004bed00;
    case (int)0x88760230:
        return g_004becb8;
    case (int)0x8876023e:
        return g_004bec5c;
    case (int)0x88760249:
        return g_004bec34;
    case (int)0x88760247:
        return g_004bebe0;
    case (int)0x88760237:
        return g_004beb80;
    case (int)0x88760232:
        return g_004beb24;
    case (int)0x88760245:
        return g_004beacc;
    case (int)0x8876023b:
        return g_004bea50;
    case (int)0x8876023a:
        return g_004be9e0;
    case (int)0x8876024c:
        return g_004be990;
    case (int)0x88760231:
        return g_004be93c;
    case (int)0x88760243:
        return g_004be8d4;
    case (int)0x8876023f:
        return g_004be8b4;
    case (int)0x88760238:
        return g_004be884;
    case (int)0x8876024a:
        return g_004be858;
    case (int)0x88760240:
        return g_004be838;
    case (int)0x88760233:
        return g_004be7d0;
    case (int)0x88760235:
        return g_004be7ac;
    case (int)0x88760239:
        return g_004be744;
    case (int)0x88760242:
        return g_004be6c0;
    case (int)0x8876023c:
        return g_004be690;
    case (int)0x8876023d:
        return g_004be65c;
    case (int)0x88760244:
        return g_004be614;
    case (int)0x88760246:
        return g_004be5d0;
    case (int)0x88760248:
        return g_004be550;
    case (int)0x8876024d:
        return g_004be518;
    case (int)0x88760241:
        return g_004be4d4;
    case (int)0x88760234:
        return g_004be49c;
    case (int)0x88760236:
        return g_004be464;
    case (int)0x8876024b:
        return g_004be414;
    case (int)0x887602bc:
        return g_004be3fc;
    case (int)0x887602bd:
        return g_004be3e4;
    case (int)0x887602c6:
        return g_004be3c4;
    case (int)0x887602ca:
        return g_004be3ac;
    case (int)0x887602cb:
        return g_004be390;
    case (int)0x887602c7:
        return g_004be370;
    case (int)0x887602c8:
        return g_004be354;
    case (int)0x887602c9:
        return g_004be334;
    case (int)0x887602cc:
        return g_004be31c;
    case (int)0x887602cd:
        return g_004be2fc;
    case (int)0x887602d0:
        return g_004be2e0;
    case (int)0x887602d8:
        return g_004be2c4;
    case (int)0x887602d7:
        return g_004be2ac;
    case (int)0x887602d1:
        return g_004be28c;
    case (int)0x887602d2:
        return g_004be26c;
    case (int)0x887602d3:
        return g_004be250;
    case (int)0x887602d4:
        return g_004be230;
    case (int)0x887602d5:
        return g_004be214;
    case (int)0x887602da:
        return g_004be1f4;
    case (int)0x887602db:
        return g_004be1d4;
    case (int)0x887602dc:
        return g_004be1b4;
    case (int)0x887602de:
        return g_004be194;
    case (int)0x887602e4:
        return g_004be174;
    case (int)0x887602e5:
        return g_004be154;
    case (int)0x887602e6:
        return g_004be134;
    case (int)0x887602ee:
        return g_004be118;
    case (int)0x8876030d:
        return g_004be104;
    case (int)0x8876030e:
        return g_004be0f0;
    case (int)0x8876030f:
        return g_004be0dc;
    case (int)0x88760310:
        return g_004be0c8;
    case (int)0x88760311:
        return g_004be0b4;
    case (int)0x88760312:
        return g_004be09c;
    case (int)0x88760313:
        return g_004be080;
    case (int)0x88760314:
        return g_004be06c;
    case (int)0x88760315:
        return g_004be058;
    case (int)0x88760316:
        return g_004be044;
    case (int)0x88760317:
        return g_004be028;
    case (int)0x88760318:
        return g_004be00c;
    case (int)0x88760319:
        return g_004bdff0;
    case 0:
        return g_004bdfe4;
    default:
        return g_004bdfc8;
    }
}
