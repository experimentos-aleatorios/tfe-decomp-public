/*
 * PORT NOTES:
 */

extern void *g_005ea754;
extern int g_004b5c78;

int __fastcall t_464460(void)
{
    char *c;
    int count;
    int i;
    int key;

    c = (char *)g_005ea754;
    i = 0;
    count = *(int *)(c + 0xE8);
    if (count <= 0) {
        return 0;
    }
    key = g_004b5c78;
    c += 0x28;
    while (1) {
        if (*(int *)c == key) {
            return i;
        }
        i++;
        c += 0x0C;
        if (i >= count) {
            break;
        }
    }
    return 0;
}