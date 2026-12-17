/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475a60..0x00475c20 (446 B code / 448 B span, TU 31, GAME).
 * - Semantics: Walks up to 64 return-address slots in `table`, inspecting caller
 *   call/jmp opcodes via ReadProcessMemory to locate callers targeting [base, base+size).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef void *HANDLE;

__declspec(dllimport) HANDLE __stdcall GetCurrentProcess(void);
__declspec(dllimport) int __stdcall ReadProcessMemory(HANDLE hProcess,
                                                      const void *baseAddress,
                                                      void *buffer,
                                                      unsigned long size,
                                                      unsigned long *bytesRead);

extern unsigned int g_00a81da8;
extern int __fastcall fn_475c20(const void *baseAddress, unsigned int size);

unsigned int * __fastcall t_475a60(unsigned int *table, unsigned int base, unsigned int size)
{
    unsigned char insn[7];
    unsigned char op[6];
    unsigned int i;
    int j;
    unsigned int depth;
    unsigned int *scan;
    unsigned int *found;
    unsigned long bytesRead;
    unsigned int target;
    unsigned int *slot;

    slot = table;
    found = 0;
    depth = 0;
    if (!fn_475c20(table, 4))
        return 0;

    scan = table;
    for (i = 0; i < 0x40; i++, slot++) {
        unsigned int addr;

        if (!fn_475c20(scan, 4))
            return 0;
        addr = *scan++;

        if (addr >= g_00a81da8 &&
            ReadProcessMemory(GetCurrentProcess(), (const void *)(addr - 7), insn, 7, &bytesRead)) {
            if (insn[2] == 0xe8 || insn[2] == 0xe9) {
                target = addr + *(unsigned int *)(insn + 3);
                if (target >= base && target < base + size)
                    return slot;
                while (depth < 0x40) {
                    if (!ReadProcessMemory(GetCurrentProcess(), (const void *)target, op, 6, &bytesRead))
                        break;
                    if (bytesRead != 6)
                        break;
                    if (op[0] == 0xe9) {
                        target += 5 + *(unsigned int *)(op + 1);
                    } else if (*(unsigned short *)op == 0x25ff) {
                        if (!ReadProcessMemory(GetCurrentProcess(),
                                               (const void *)*(unsigned int *)(op + 2),
                                               &target, 4, &bytesRead) || bytesRead != 4) {
                            target = 0;
                            break;
                        }
                    } else {
                        break;
                    }
                    if (target == base)
                        return slot;
                    depth++;
                }
                if (!found)
                    found = slot;
            }
            if (!found) {
                for (j = 5; j >= 0; j--) {
                    if (insn[j] == 0xff && (insn[j + 1] & 0x30) == 0x10)
                        return slot;
                }
            }
        }
    }
    return found;
}
