// FUN_overlay_22__02198090 - readable. matched: src/ov022/FUN_overlay_22__02198090.c
/* Exit the active Humilias core state and run the base sub-actor destructor. */
#define OV_SELF_02198090
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void *BossMech_CoreDtor(BossMechCoreDtorObj *self) {
    self->vtbl = g_BossMech_CoreVtable;
    BossMechCoreDtorFn fn = g_BossMech_CoreStateExits[self->state].exit;
    if (fn) {
        (self->*fn)();
    }
    BossMech_SubBaseRelease(self);
    return self;
}

#ifdef __cplusplus
}
#endif
