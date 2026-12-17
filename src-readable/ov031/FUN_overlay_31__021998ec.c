// FUN_overlay_31__021998ec - readable. matched: src/ov031/FUN_overlay_31__021998ec.c
/* Play the per-blade turn sound effect at the Blade's position. */
#define OV_SELF_021998EC
#include "psz_ov031.h"

void BossMother_BladePlayTurnSfx(BossMotherBladeActor *blade)
{
    StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeTurnSfx[blade->blade_slot], &blade->pos, 1);
}
