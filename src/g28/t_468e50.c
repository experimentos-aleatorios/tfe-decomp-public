typedef struct Pair { int a; int b; } Pair;
extern Pair g_004b7d08[5];
int __fastcall t_468e50(int a, int b)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (g_004b7d08[i].a == a && g_004b7d08[i].b == b)
            return 1;
    }
    return 0;
}
