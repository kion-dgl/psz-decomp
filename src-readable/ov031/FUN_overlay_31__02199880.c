// FUN_overlay_31__02199880 - readable. matched: src/ov031/FUN_overlay_31__02199880.c
/* Play the per-blade rise sound effect at the Blade's position. */
#define OV_SELF_02199880
#include "psz_ov031.h"

void BossMother_BladePlayRiseSfx(BossMotherBladeActor *blade)
{
    StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeRiseSfx[blade->blade_slot], &blade->pos, 1);
}
