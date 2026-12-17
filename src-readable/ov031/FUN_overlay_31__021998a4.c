// FUN_overlay_31__021998a4 - readable. matched: src/ov031/FUN_overlay_31__021998a4.c
/* Play the per-blade jump sound effect at the Blade's position. */
#define OV_SELF_021998A4
#include "psz_ov031.h"

void BossMother_BladePlayJumpSfx(BossMotherBladeActor *blade)
{
    StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeJumpSfx[blade->blade_slot], &blade->pos, 1);
}
