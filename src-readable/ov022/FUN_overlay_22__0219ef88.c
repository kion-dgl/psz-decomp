// FUN_overlay_22__0219ef88 - readable. matched: src/ov022/FUN_overlay_22__0219ef88.c
/* Allocate and construct the BossMech stage controller state host. */
#define OV_SELF_0219EF88
#include "psz_ov022.h"

void *BossMech_ActorCreateCtrl(void) {
    void *object=psz_new(0x74);
    if(object) return BossMech_CtrlCtor(object);
    return object;
}
