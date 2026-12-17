/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493a00..0x00493a32 (TU 100, 50 B code / 64 B span).
 * - Semantics: Buffered byte write. Stores `ch` at the current buffer pointer,
 *   advances pointer and decrements remaining count. When the buffer is exhausted,
 *   calls the refill/flush callback at buf+0x0C; on failure, sets error code 0x16
 *   on the stream vtable object and calls its error virtual.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct StreamBuf {
    unsigned char *cur;
    int remaining;
    unsigned char pad8[4];
    int (__fastcall *flush)(void *stream); /* +0x0C */
} StreamBuf;

typedef struct StreamVtbl {
    void (__fastcall *on_error)(void *self); /* +0x00 */
    unsigned char pad4[0x10];
    int error; /* +0x14 */
} StreamVtbl;

typedef struct Stream {
    StreamVtbl *vtbl;       /* +0x00 */
    unsigned char pad4[0x10];
    StreamBuf *buf;         /* +0x14 */
} Stream;

void __fastcall t_493a00(Stream *self, unsigned char ch)
{
    StreamBuf *buf;

    buf = self->buf;
    *buf->cur = ch;
    buf->cur++;
    buf->remaining--;
    if (buf->remaining == 0) {
        if (buf->flush(self) == 0) {
            self->vtbl->error = 0x16;
            self->vtbl->on_error(self);
        }
    }
}
