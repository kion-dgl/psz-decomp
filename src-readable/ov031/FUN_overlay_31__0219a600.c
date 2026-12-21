// FUN_overlay_31__0219a600 - readable. matched: src/ov031/FUN_overlay_31__0219a600.c
/* Apply stagger damage delta to the Blade AI and queue flinch/attack cmd 6 when depleted. */
#define OV_SELF_0219A600
#include "psz_ov031.h"

void BossMother_BladeAiAccumDamage(BossMotherBladeAi *ai, const short *damage_delta)
{
    if (ai->stagger_hp > 0) {
        ai->stagger_hp += *damage_delta;
        if (ai->stagger_hp <= 0)
            BossMother_BladeAiQueueCmd(ai, 6);
    }
}
