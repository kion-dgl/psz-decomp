// FUN_overlay_31__0219b640 - readable. matched: src/ov031/FUN_overlay_31__0219b640.c
/* Verify participating orbs are in formation and commit the Trinity combo on all blades. */
#define OV_SELF_0219B640
#include "psz_ov031.h"

void BossMother_CoreCommitCombo(BossMotherCoreActor *core)
{
    void *blades[BOSS_MOTHER_BLADE_COUNT];
    const BossMotherComboSpec *spec;
    int count, idx;

    if (core->combo_id >= 5)
        return;
    BossMother_CoreCollectBlades(core, blades);
    spec = &g_BossMother_ComboSpecs[core->combo_id];
    count = spec->count;
    for (idx = 0; idx < count; idx++) {
        BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, blades[spec->blade_indices[idx]]);
        if (!blade || !BossMother_OrbPartIsReady(&blade->orb))
            core->combo_id = 5;
    }
    for (idx = 0; idx < BOSS_MOTHER_BLADE_COUNT; idx++) {
        if (blades[idx])
            BossMother_BladeResolveCombo(blades[idx], core->combo_id);
    }
    core->combo_id = 6;
}
