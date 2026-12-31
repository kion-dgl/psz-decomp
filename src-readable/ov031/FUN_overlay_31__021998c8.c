// FUN_overlay_31__021998c8 - readable. matched: src/ov031/FUN_overlay_31__021998c8.c
/* Play the per-blade landing sound effect at the Blade's position. */
#define OV_SELF_021998C8
#include "psz_ov031.h"

void BossMother_BladePlayLandSfx(BossMotherBladeActor *blade)
{
    StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeLandSfx[blade->blade_slot], &blade->pos, 1);
}
