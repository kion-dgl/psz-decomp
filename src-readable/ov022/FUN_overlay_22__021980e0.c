// FUN_overlay_22__021980e0 - readable. matched: src/ov022/FUN_overlay_22__021980e0.c
/* Exit the active Humilias core state, destroy base resources, and free the object. */
#define OV_SELF_021980E0
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void *BossMech_CoreDeletingDtor(BossMechCoreDtorObj *self) {
    self->vtbl = g_BossMech_CoreVtable;
    BossMechCoreDtorFn fn = g_BossMech_CoreStateExits[self->state].exit;
    if (fn) {
        (self->*fn)();
    }
    BossMech_SubBaseRelease(self);
    psz_delete(self);
    return self;
}

#ifdef __cplusplus
}
#endif
