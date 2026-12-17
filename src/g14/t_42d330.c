#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct FlagsHolder {
    unsigned int flags;
} FlagsHolder;

typedef struct Node Node;
typedef struct Sub Sub;

typedef Node *NodeRef;

typedef struct Sub {
    void **slots;        /* +0x00: 0xC0-byte block of 4-byte slots */
    FlagsHolder extra;   /* +0x04 */
} Sub;

struct Node {
    NodeRef first;       /* +0x00 */
    NodeRef next;        /* +0x04 */
    Sub *aux;            /* +0x08 */
    unsigned int pad[6];
    unsigned int flags;  /* +0x24 */
};

extern void __fastcall fn_42d150(void *p);
extern int __fastcall fn_42d160(const FlagsHolder *p);
extern void __fastcall fn_42d170(void *p);
extern void __fastcall fn_42d260(void *p);

void __fastcall t_42d330(NodeRef *link)
{
    Node *n;
    Node *m;
    int i;

    for (;;) {
        fn_42d150(link);
        n = *link;

        if (n->flags & 4) {
            if (n->next)
                if (fn_42d160((FlagsHolder *)&n->next))
                    fn_42d260(&n->next);
            if (n->aux)
                if (fn_42d160((FlagsHolder *)&n->aux))
                    fn_42d150(&n->aux);
            if (!n->first)
                return;
            if (!fn_42d160((FlagsHolder *)n))
                return;
            fn_42d150(n);
            m = n->first;
            if (m->aux) {
                if (fn_42d160((FlagsHolder *)&m->aux)) {
                    fn_42d150(&m->aux);
                    if (m->aux->slots) {
                        if (fn_42d160((FlagsHolder *)m->aux)) {
                            fn_42d150(m->aux);
                            if (fn_42d160((FlagsHolder *)m->aux->slots)) {
                                for (i = 0; i < 0xc0; i += 4) {
                                    if (*(int *)(i + (char *)m->aux->slots))
                                        fn_42d260(i + (char *)m->aux->slots);
                                }
                            }
                        }
                    }
                    if (m->aux->extra.flags) {
                        if (fn_42d160(&m->aux->extra))
                            fn_42d170(&m->aux->extra);
                    }
                }
            }
            if (m->first) {
                if (fn_42d160((FlagsHolder *)m))
                    t_42d330(&m->first);
            }
            link = &m->next;
            if (!m->next)
                return;
            if (!fn_42d160((FlagsHolder *)link))
                return;
            continue;
        }

        n->flags |= 4;
        if (n->next)
            fn_42d260(&n->next);
        if (n->aux)
            fn_42d150(&n->aux);
        if (!n->first)
            return;
        fn_42d150(n);
        m = n->first;
        if (m->aux) {
            fn_42d150(&m->aux);
            if (m->aux->slots) {
                fn_42d150(m->aux);
                if (fn_42d160((FlagsHolder *)m->aux->slots)) {
                    for (i = 0; i < 0xc0; i += 4) {
                        if (*(int *)(i + (char *)m->aux->slots))
                            fn_42d260(i + (char *)m->aux->slots);
                    }
                }
            }
            if (m->aux->extra.flags)
                fn_42d170(&m->aux->extra);
        }
        if (m->first)
            t_42d330(&m->first);
        link = &m->next;
        if (!m->next)
            return;
    }
}
