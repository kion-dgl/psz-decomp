// FUN_overlay_31__02198e0c - readable. matched: src/ov031/FUN_overlay_31__02198e0c.c
/* Update Blade death state: sink to ground, hide mesh when anim ends, mark dead. */
#define OV_SELF_02198E0C
#include "psz_ov031.h"

void BossMother_BladeDeathUpdate(BossMotherTimedState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    BossMotherVec3 pos = blade->pos;
    int height = pos.y;
    int channel;

    if (OV031_ENUM_BOOL(height > 0)) {
        height -= g_BossMother_DeathSinkSpeed;
        if (OV031_ENUM_BOOL(height < 0))
            height = 0;
        pos.y = height;
        blade->pos = pos;
    }
    channel = blade->anim_channel;
    switch (state->timer) {
    case 0:
        if (StageEvent_IsTrackEmpty(blade, channel)) {
            ModelPartList_SetPartVisible(blade, channel, 0);
            StageActor_LockFxBit(blade, 1);
            state->timer = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(blade))
            blade->actor_flags |= BOSS_MOTHER_FLAG_DEAD_DONE;
        break;
    }
}
