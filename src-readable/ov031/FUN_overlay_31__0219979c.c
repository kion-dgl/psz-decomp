// FUN_overlay_31__0219979c - readable. matched: src/ov031/FUN_overlay_31__0219979c.c
/* Play the per-blade sound cue when event mode 2 is signaled. */
#define OV_SELF_0219979C
#include "psz_ov031.h"

void BossMother_BladePlayModeSfx(BossMotherBladeActor *blade, int mode)
{
    if (mode == 2)
        StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeModeSfx[blade->blade_slot], &blade->pos, 1);
}
