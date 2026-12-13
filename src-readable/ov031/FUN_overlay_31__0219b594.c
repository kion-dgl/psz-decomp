// FUN_overlay_31__0219b594 - readable. matched: src/ov031/FUN_overlay_31__0219b594.c
/* Select a Trinity combo formation based on surviving blades and launch their orbs. */
#define OV_SELF_0219B594
#include "psz_ov031.h"

void BossMother_CoreStartFormation(BossMotherCoreActor *core)
{
    void *blades[BOSS_MOTHER_BLADE_COUNT];
    const BossMotherComboSpec *spec;
    int *form_slot, count, idx;

    BossMother_CoreCollectBlades(core, blades);
    if (!blades[0])
        core->combo_id = 1;
    else if (!blades[1])
        core->combo_id = 0;
    else if (!blades[2])
        core->combo_id = 2;
    else if (StageQuest_GetDifficulty(core) >= 2)
        core->combo_id = 4;
    else
        core->combo_id = 3;

    spec = &g_BossMother_ComboSpecs[core->combo_id];
    count = spec->count;
    form_slot = OV_PTR(int *, &g_BossMother_ComboTriplePos0);
    if (count == 2)
        form_slot = OV_PTR(int *, &g_BossMother_ComboPairPos0);
    if (form_slot) {
        idx = 0;
        if (count > 0) {
            for (; idx < count; idx++, form_slot += 4) {
                void *blade = blades[spec->blade_indices[idx]];
                if (blade)
                    BossMother_BladeLaunchOrb(blade, form_slot, form_slot[3]);
            }
        }
    }
}
