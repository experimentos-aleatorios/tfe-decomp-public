typedef struct Entry { void *vptr; char pad4[0xE8]; } Entry;
typedef struct Manager { char pad0[4]; int current; char pad8[0x24]; Entry entries[1]; } Manager;
typedef int (__fastcall *MgrFn)(Manager *);
extern void *g_005ea754;
int __fastcall t_4643e0(Manager *mgr, void *unused, int idx)
{
    Entry *e;
    (void)unused;
    if (idx == -1) {
        if (mgr->current != -1) {
            g_005ea754 = mgr->entries[mgr->current].vptr;
            return 1;
        }
    } else if (idx >= 0 && idx < *(int *)((char *)mgr + 0x3C8)) {
        e = &mgr->entries[idx];
        if (e->vptr != 0 && ((MgrFn *)e->vptr)[0xFC / 4](mgr) != 0) {
            g_005ea754 = e->vptr;
            return 1;
        }
    }
    return 0;
}
