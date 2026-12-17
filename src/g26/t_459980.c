extern int __fastcall fn_46c120(void);
extern void __fastcall fn_45b050(const char *path, unsigned int flags);
extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern char g_004b5df0[];

void __fastcall t_459980(const char *path, int mode, unsigned int flags)
{
    int tmp;
    (void)tmp;
    fn_46c120();
    switch (mode) {
    case 0:
        fn_45b050(path, 0x8000);
        break;
    case 1:
        fn_45b050(path, 0x8001);
        break;
    case 2:
        fn_45b050(path, 0x8002);
        break;
    default:
        fn_45b2b0(0, g_004b5df0);
        fn_45b050(path, (unsigned int)tmp);
        break;
    }
}
