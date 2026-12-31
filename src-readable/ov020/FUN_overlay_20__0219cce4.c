// FUN_overlay_20__0219cce4 - readable. matched: src/ov020/FUN_overlay_20__0219cce4.c
/* Dispatch landing sub-phase between spline approach and final touchdown. */
#define OV_SELF_0219CCE4
#include "psz_ov020.h"

void BossReyburn_LandingUpdate(unsigned char *self) {
    switch (*OV_PTR(int *, (self + 12))) {
    case 0: BossReyburn_LandingWaitSpline(self); break;
    case 1: BossReyburn_LandingUpdateTouchdown(self); break;
    }
}
