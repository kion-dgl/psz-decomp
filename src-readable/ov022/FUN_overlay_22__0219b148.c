// FUN_overlay_22__0219b148 - readable. matched: src/ov022/FUN_overlay_22__0219b148.c
/* Exit the active Mobius state and run the shared sub-actor base destructor. */
#define OV_SELF_0219B148
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void *BossMech_MobiusDtor(BossMechCoreDtorObj *self) {
    self->vtbl = g_BossMech_MobiusVtable;
    BossMechCoreDtorFn fn = g_BossMech_MobiusStateExits[self->state].exit;
    if (fn) {
        (self->*fn)();
    }
    BossMech_SubBaseRelease(self);
    return self;
}

#ifdef __cplusplus
}
#endif
