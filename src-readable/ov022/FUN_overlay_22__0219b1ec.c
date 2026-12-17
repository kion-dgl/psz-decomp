// FUN_overlay_22__0219b1ec - readable. matched: src/ov022/FUN_overlay_22__0219b1ec.c
/* Tick the active Mobius state handler, minimap marker, shadow aura, and link beam. */
#define OV_SELF_0219B1EC
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_MobiusUpdate(BossMechMobiusUpdateObj *self) {
    BossMechMobiusUpdateFn fn = g_BossMech_MobiusStateUpdates[self->state].fn;
    if (fn) {
        (self->*fn)();
    }
    BossMech_MobiusUpdateMinimap(self);
    BossMech_MobiusUpdateShadow(self);
    BossMech_MobiusUpdateLinkFx(self);
    if (self->timer < 0x7fffffff) self->timer++;
}

#ifdef __cplusplus
}
#endif
