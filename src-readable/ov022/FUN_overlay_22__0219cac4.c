// FUN_overlay_22__0219cac4 - readable. matched: src/ov022/FUN_overlay_22__0219cac4.c
/* Tick the active Chaos state handler, shadow aura, target tracking, and ring hazards. */
#define OV_SELF_0219CAC4
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ChaosUpdate(BossMechChaosUpdateObj *self) {
    BossMechChaosUpdateFn fn = g_BossMech_ChaosStateUpdates[self->state].fn;
    if (fn) {
        (self->*fn)();
    }
    BossMech_SubUpdateShadowAura(self, self->a, self->b, self->c);
    BossMech_ChaosSampleTargets(self);
    BossMech_ChaosUpdateRingSlots(self);
    if (self->timer < 0x7fffffff)
        self->timer++;
    int st = self->state;
    if (st == 10 || st == 11 || st == 13) {
        if (self->sub_timer < 1800)
            self->sub_timer++;
    } else
        self->sub_timer = 0;
}

#ifdef __cplusplus
}
#endif
