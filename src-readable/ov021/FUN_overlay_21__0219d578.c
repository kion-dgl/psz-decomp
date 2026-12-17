// FUN_overlay_21__0219d578 - readable. matched: src/ov021/FUN_overlay_21__0219d578.c
/* Initialize boss intro: lock party actors, set initial tentacle pattern, and reset flags. */
#define OV_SELF_0219D578
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State00IntroEnter(char *self) {
    char *owner = OV_PTR_AT(char *, self, 4), *records = OV_PTR_AT(char *, owner, 0xec), *component;
    int i;
    for (i = 0; i < 4; i++) {
        char *record = records + 188 * i;
        BossOctoDiablo_TentacleApplyPattern(record, 0);
        OV_U16_AT(record, 0x54) = 0x4000;
        OV_U16_AT(record, 0x56) = 0x3c71;
        OV_S32_AT(record, 0x18) = 0;
    }
    component = g_BossOctoDiablo_CameraMgr;
    if (component) {
        BossOctoComp24 *comp = OV_PTR_AT(BossOctoComp24 *, component, 0x58);
        if (comp) {
            comp->v22(1);
            comp->v24(OV_U16_AT(owner, 0x108));
        }
    }
    OV021_VEC_AT(owner, 0x38) = OV021_VEC_AT(owner, 0xfc);
    StageActor_LockFxBit(owner, 1);
    StageActor_ClearStateFlagBit3(owner);
    EnemyPoolMgr_LockPartyActors(g_BossOctoDiablo_EffectPool);
    OV_S32_AT(self, 12) = 0;
    OV_S32_AT(self, 16) = 0;
}
#ifdef __cplusplus
}
#endif
