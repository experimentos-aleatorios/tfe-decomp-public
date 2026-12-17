/*
 * probes/r_49aed0/cand.c -- Clean C reconstruction of 0x0049aed0 (422 B code / 432 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049aed0..0x0049b075 (TU 101, GAME).
 * - Semantics: per-frame step of a scripted object.  `self` (ecx) owns an
 *   animation state block (`anim`) whose `mode` drives a small state machine
 *   (0 = running, 1 = finishing, 2 = wrap-up).  Every state runs the base
 *   update helpers (0x49b080 / 0x49b180) and dispatches work through
 *   method-table pointers stored on the object.  Any other mode is an error:
 *   stamp reason 0x2f into the log channel and flush it.  Finally the current
 *   frame is compared against the frame total and published on the state block
 *   as well as on the optional linked track node.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj Obj;

/* Log/issue channel reached through Obj.log (+0x000). */
typedef struct Issue {
    void (__fastcall *flush)(Obj *self);   /* +0x00 */
    int pad04[4];                          /* +0x04 */
    int reason;                            /* +0x14 */
} Issue;

/* Playback track node reached through Obj.track (+0x008). */
typedef struct Track {
    int pad00[3];                          /* +0x00 */
    int frame;                             /* +0x0c */
    int frames;                            /* +0x10 */
} Track;

/* One-entry method table. */
typedef struct Task1 {
    void (__fastcall *fn0)(Obj *self);     /* +0x00 */
} Task1;

/* Four-entry method table. */
typedef struct Task4 {
    void (__fastcall *fn0)(Obj *self);     /* +0x00 */
    void (__fastcall *fn4)(Obj *self);     /* +0x04 */
    void (__fastcall *fn8)(Obj *self);     /* +0x08 */
    void (__fastcall *fnC)(Obj *self);     /* +0x0c */
} Task4;

/* Command table: single entry taking one extra integer argument. */
typedef struct Cmd {
    void (__fastcall *run)(Obj *self, int arg);   /* +0x00 */
} Cmd;

/* Animation state block reached through Obj.anim (+0x144). */
typedef struct Anim {
    int pad00[3];                          /* +0x00 */
    int result;                            /* +0x0c */
    int done;                              /* +0x10 */
    int mode;                              /* +0x14 */
    int frame;                             /* +0x18 */
    int frames;                            /* +0x1c */
    int flag;                              /* +0x20 */
} Anim;

struct Obj {
    Issue *log;                            /* +0x000 */
    unsigned char pad004[4];               /* +0x004 */
    Track *track;                          /* +0x008 */
    int pad00c[39];                        /* +0x00c */
    int stop;                              /* +0x0a8 */
    int hold;                              /* +0x0ac */
    int pending;                           /* +0x0b0 */
    int pad0b4[32];                        /* +0x0b4 */
    int blocked;                           /* +0x134 */
    int pad138;                            /* +0x138 */
    int ready;                             /* +0x13c */
    int pad140;                            /* +0x140 */
    Anim *anim;                            /* +0x144 */
    Cmd *onStart;                          /* +0x148 */
    Cmd *onFlag;                           /* +0x14c */
    Cmd *onPhase;                          /* +0x150 */
    Task4 *onPose;                         /* +0x154 */
    Task1 *onReset;                        /* +0x158 */
    Task1 *onLink;                         /* +0x15c */
    Task1 *onUpdate;                       /* +0x160 */
    Cmd *onFrame;                          /* +0x164 */
};

extern void __fastcall fn_49b080(Obj *self);
extern void __fastcall fn_49b180(Obj *self);

void __fastcall t_49aed0(Obj *self)
{
    Anim *anim = self->anim;

    switch (anim->mode) {
    case 1:
        fn_49b080(self);
        fn_49b180(self);
        if (self->blocked == 0 && self->ready != 0 && self->hold == 0) {
            anim->mode = 2;
            anim->frame++;
            /* falls through: finish the wrap-up state in this same frame */
        } else {
            self->onFrame->run(self, 1);
            self->onPhase->run(self, 2);
            anim->result = 0;
            break;
        }
    case 2:
        if (self->pending == 0) {
            fn_49b080(self);
            fn_49b180(self);
        }
        self->onFrame->run(self, 0);
        self->onPhase->run(self, 2);
        if (anim->flag == 0)
            self->onPose->fn8(self);
        self->onPose->fnC(self);
        anim->result = 0;
        break;
    case 0:
        fn_49b080(self);
        fn_49b180(self);
        if (self->stop == 0) {
            self->onReset->fn0(self);
            self->onLink->fn0(self);
            self->onFlag->run(self, 0);
        }
        self->onUpdate->fn0(self);
        self->onFrame->run(self, self->pending);
        self->onPhase->run(self, anim->frames > 1 ? 3 : 0);
        self->onStart->run(self, 0);
        if (self->pending)
            anim->result = 0;
        else
            anim->result = 1;
        break;
    default:
        self->log->reason = 0x2f;
        self->log->flush(self);
        break;
    }

    anim->done = (anim->frame == anim->frames - 1);
    if (self->track != 0) {
        self->track->frame = anim->frame;
        self->track->frames = anim->frames;
    }
}
