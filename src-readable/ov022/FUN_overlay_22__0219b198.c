// FUN_overlay_22__0219b198 - readable. matched: src/ov022/FUN_overlay_22__0219b198.c
/* Exit the active Mobius state, release base resources, and free the object. */
#define OV_SELF_0219B198
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void *BossMech_MobiusDeletingDtor(BossMechCoreDtorObj *self) {
    self->vtbl = g_BossMech_MobiusVtable;
    BossMechCoreDtorFn fn = g_BossMech_MobiusStateExits[self->state].exit;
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
