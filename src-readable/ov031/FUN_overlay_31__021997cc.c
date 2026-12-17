// FUN_overlay_31__021997cc - readable. matched: src/ov031/FUN_overlay_31__021997cc.c
/* Per-frame Blade update: sync rage state, step orb, decay haste, and refresh aura. */
#define OV_SELF_021997CC
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_BladeUpdate(BossMotherBladeActor *blade)
{
    BossMother_BladeSyncRageState(blade);
    BossMother_OrbPartUpdate(&blade->orb);
    if (OV031_CPP_BOOL_NZ(g_BossMother_ZeroFx < blade->haste_timer)) {
        blade->haste_timer -= BOSS_MOTHER_FX_ONE;
        if (OV031_CPP_BOOL_NZ(g_BossMother_ZeroFx >= blade->haste_timer))
            StageActor_SetScaleAndRefresh(blade, BOSS_MOTHER_FX_ONE);
    }
    BossMother_BladeUpdateEnragedAura(blade);
}
#ifdef __cplusplus
}
#endif
