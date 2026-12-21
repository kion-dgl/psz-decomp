// FUN_overlay_31__0219bf6c - readable. matched: src/ov031/FUN_overlay_31__0219bf6c.c
/* Apply stagger damage delta to the Mother Core AI and queue flinch cmd 1 on depletion. */
#define OV_SELF_0219BF6C
#include "psz_ov031.h"

void BossMother_CoreAiAccumDamage(BossMotherCoreAi *ai, short *damage_delta)
{
    if (ai->stagger_hp > 0) {
        ai->stagger_hp += *damage_delta;
        if (ai->stagger_hp <= 0)
            ai->pending_cmd = 1;
    }
}
