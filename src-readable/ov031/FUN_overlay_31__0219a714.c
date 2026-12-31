// FUN_overlay_31__0219a714 - readable. matched: src/ov031/FUN_overlay_31__0219a714.c
/* Scale the Blade actor's base HP by a fixed-point ratio to set its stagger threshold. */
#define OV_SELF_0219A714
#include "psz_ov031.h"

void BossMother_BladeAiScaleStagger(BossMotherBladeAi *ai, const void *ratio_fx)
{
    short *hp_ptr = OV_OFF_T(short, ai->actor, 24);

    if (hp_ptr) {
        int scaled;
        int base_fx = *hp_ptr << 12;
        Fx32_MulToDst(&scaled, &base_fx, ratio_fx);
        ai->stagger_hp = scaled >> 12;
    }
}
