/*
 * probes/r_475900/READABLE.c -- Clean C reconstruction of 0x00475900 (340 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475900..0x00475a53 (TU 31, GAME). Verified byte-identical
 *   (352/352 B planted, 0 differing, 16 relocs, lawcheck --strict-code CLEAN).
 * - Semantics: builds an ASCII report/log line inside the caller-supplied buffer
 *   g_00a81dbc.  Returns 0 immediately (before touching anything) when the report
 *   buffer pointer g_00a81db8 is NULL; otherwise it copies the 14-byte head record
 *   g_004bdac8 (3 ints + 1 short) verbatim from .data to the front of the buffer,
 *   then walks a chain of name records starting at fn_4758c0(id):
 *       * fn_475a60() resolves one table row: it is handed the caller's running
 *         cursor plus `index * 4`, the record's `offset + g_00a81da8` base and the
 *         record's extra `arg`; it returns the row pointer (or NULL -> stop).
 *       * The row's leading int is stringified into a 256-byte scratch buffer by
 *         fn_475310(), and the three pieces <separator g_004bdac4><text><separator
 *         g_004b722c> are appended (strcat) to the report buffer.
 *       * The cursor advances by `span + 1` ints, `count` is bumped, the walk gives
 *         up after 8 rows, and the next record is fetched with fn_4758c0(text id).
 *   The function always returns 1 once the NULL check passed (also on any early
 *   stop), so the only "0" result is the uninitialised-buffer guard.
 * - Globals: g_00a81db8 (report buffer enable), g_00a81dbc (report write pointer),
 *   g_00a81da8 (row base bias), g_004bdac8 (14-byte head record), g_004bdac4 /
 *   g_004b722c (field separators, .data strings).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0;
 *   /Gr makes t_475900 __fastcall(param1=ecx, id=edx). `#pragma pack(2)` on the
 *   14-byte head record is what makes CL emit the int/int/int/short field-wise
 *   copy instead of a single 16-byte block move.
 */

/* 14-byte head record copied to the start of the report buffer */
#pragma pack(push, 2)
typedef struct ReportHead {
    int value0;
    int value1;
    int value2;
    unsigned short code;
} ReportHead;
#pragma pack(pop)

/* One entry of the name-table chain walked below */
typedef struct NameRec {
    int offset;          /* +0x00: bias added to g_00a81da8 for the row lookup  */
    int arg;             /* +0x04: extra argument forwarded to fn_475a60          */
    int index;           /* +0x08: element index into the caller's record array   */
    unsigned short span; /* +0x0c: row span in ints, used to step the cursor      */
} NameRec;

#define MAX_REPORT_ROWS 8

extern int g_00a81da8;
extern int g_00a81db8;
extern char *g_00a81dbc;
extern ReportHead g_004bdac8;
extern const char g_004bdac4[];
extern const char g_004b722c[];

extern NameRec *__fastcall fn_4758c0(unsigned int id);
extern int *__fastcall fn_475a60(int *cursor, int base, int arg);
extern void __fastcall fn_475310(int id, char *text);

extern char *__cdecl strcat(char *dst, const char *src);

int __fastcall t_475900(int param1, int id)
{
    char text[256];
    int count = 0;
    int rowId;
    NameRec *rec;
    int *cursor;

    if (g_00a81db8 == 0) {
        return 0;
    }

    *(ReportHead *)g_00a81dbc = g_004bdac8;

    rec = fn_4758c0(id);
    while (rec != 0) {
        cursor = fn_475a60((int *)(param1 + rec->index * 4),
                           rec->offset + g_00a81da8,
                           rec->arg);
        if (cursor == 0) {
            break;
        }

        rowId = *cursor;
        fn_475310(rowId, text);

        strcat(g_00a81dbc, g_004bdac4);
        strcat(g_00a81dbc, text);
        strcat(g_00a81dbc, g_004b722c);

        param1 = (int)(cursor + rec->span + 1);

        count++;
        if (count == MAX_REPORT_ROWS) {
            break;
        }

        rec = fn_4758c0(rowId);
    }

    return 1;
}
