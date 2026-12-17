typedef struct Entry16 { short v; short timer; short pad2; short ang; short scale_x; short scale_y; short scale_z; short pad7; } Entry16;
extern unsigned int *g_004b5c58;
extern Entry16 g_00a2e0c0[256];
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern int __fastcall fn_418d80(void);

void __fastcall t_4388b0(short idx)
{
    if (*g_004b5c58 & 0xc0) {
        g_00a2e0c0[idx].scale_x = (short)((fn_40d010(g_00a2e0c0[idx].ang * 2) * 145 >> 14) * fn_40d010(g_00a2e0c0[idx].ang) >> 14);
        g_00a2e0c0[idx].scale_y = (short)(fn_40d010(g_00a2e0c0[idx].ang * 4) * 30 >> 14);
        g_00a2e0c0[idx].scale_z = (short)((fn_40d010(g_00a2e0c0[idx].ang * 2) * 145 >> 14) * fn_40cff0(g_00a2e0c0[idx].ang) >> 14);
        g_00a2e0c0[idx].timer -= 5;
        if (g_00a2e0c0[idx].timer < 0)
            g_00a2e0c0[idx].timer = 0x1c2;
        g_00a2e0c0[idx].ang += 0x80;
    }
    if (*g_004b5c58 & 0x20) {
        if (g_00a2e0c0[idx].ang != 0) {
            g_00a2e0c0[idx].timer = 10;
            if (--g_00a2e0c0[idx].ang == 0) {
                int r = fn_418d80() & 0xffff;
                g_00a2e0c0[idx].scale_y = 0;
                g_00a2e0c0[idx].scale_x = (short)(fn_40d010(r) * 145 >> 14);
                g_00a2e0c0[idx].scale_z = (short)(fn_40cff0(r) * 145 >> 14);
                g_00a2e0c0[idx].timer = 0x1c2;
                return;
            }
        } else {
            g_00a2e0c0[idx].timer -= (*g_004b5c58 & 0x100) ? 0x20 : 0x41;
            if (g_00a2e0c0[idx].timer < 10)
                g_00a2e0c0[idx].ang = 4;
        }
    }
}
