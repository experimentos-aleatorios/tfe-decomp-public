/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485420..0x00485468 (72 B code / 80 B span)
 * - Semantics: Reads a 0x1000-byte chunk through a stream subobject; on short
 *   read stores error 0x24 into the owner object and invokes its first virtual
 *   handler, then resets the stream cursor/size to its buffer base.
 */
typedef struct Stream485420 {
    char *cur;          /* 0x00 */
    int size;           /* 0x04 */
    char pad08[0x0C];
    int field_14;       /* 0x14 */
    void *buf;          /* 0x18 */
} Stream485420;

typedef struct Owner485420 {
    void (__fastcall *handler)(struct Ctx485420 *); /* 0x00 */
    char pad04[0x10];
    int error;          /* 0x14 */
} Owner485420;

typedef struct Ctx485420 {
    Owner485420 *owner;    /* 0x00 */
    char pad04[0x10];
    Stream485420 *stream;  /* 0x14 */
} Ctx485420;

extern int __cdecl fn_49f120(void *buf, int count, int size, int field14);

int __fastcall t_485420(Ctx485420 *self)
{
    Stream485420 *s = self->stream;
    if (fn_49f120(s->buf, 1, 0x1000, s->field_14) != 0x1000) {
        Owner485420 *o = self->owner;
        o->error = 0x24;
        self->owner->handler(self);
    }
    {
        void *buf = s->buf;
        s->size = 0x1000;
        s->cur = (char *)buf;
    }
    return 1;
}
