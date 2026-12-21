// FUN_overlay_22__02198134 - readable. matched: src/ov022/FUN_overlay_22__02198134.c
/* Run the active Humilias core state tick, floor-grid updates, and shadow aura refresh. */
#define OV_SELF_02198134
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_CoreUpdate(char *self) {
    BossMechCoreUpdateFn fn = g_BossMech_CoreStateUpdates[*OV_PTR(unsigned *, (self + 68))].fn;
    int state, enabled, active;
    if (fn) {
        (((BossMechCoreUpdateObj *)self)->*fn)();
    }
    state = *(int *)(self + 68);
    enabled = 1;
    switch (state) {
    case 0:
    case 1:
        enabled = 0;
        break;
    }
    BossMech_CoreUpdateShadowAura(self, enabled);
    BossMech_CoreUpdateGridSlots(self);
    BossMech_CoreTrackGridOccupancy(self);
    if (*(int *)(self + 72) < 0x7fffffff) (*(int *)(self + 72))++;
    state = *(int *)(self + 68);
    active = 0;
    if (state && state != 1 && state != 2) active = 1;
    if (active == 1)
        if (*(int *)(self + 320) < *(int *)(self + 316)) (*(int *)(self + 320))++;
}

#ifdef __cplusplus
}
#endif
