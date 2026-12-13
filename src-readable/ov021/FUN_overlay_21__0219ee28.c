// FUN_overlay_21__0219ee28 - readable. matched: src/ov021/FUN_overlay_21__0219ee28.c
/* Clear transform state flags, show Phase 2 model parts, and switch sub-components. */
#define OV_SELF_0219EE28
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State15PhaseTransformExit(char *self) {
    char *owner = OV_PTR_AT(char *, self, 4), *state = OV_PTR_AT(char *, self, 8), *records = OV_PTR_AT(char *, owner, 0xec), *component;
    int i;
    ModelPartList_SetPartVisible(owner, 0, 0);
    OV021_VEC_AT(owner, 0xf0) = g_BossOctoDiablo_ZeroVec;
    StageActor_ClearStateFlagBit3(owner);
    for (i = 0; i < 4; i++) {
        char *record = records + 188 * i;
        OV_S32_AT(record, 0x1c) = 0;
        OV_S32_AT(record, 0x24) = 0;
    }
    OV_S32_AT(owner, 0xd4) = 1;
    OV_S32_AT(owner, 0x10c) = g_BossOctoDiablo_FxTable_021a1880[2];
    OV_U16_AT(owner, 0x108) = 0;
    OV_U16_AT(owner, 0x44) = OV_U16_AT(owner, 0x108);
    OV_S32_AT(state, 0x80) = 18;
    component = g_BossOctoDiablo_CameraMgr;
    if (component) {
        BossOctoComp24 *comp = OV_PTR_AT(BossOctoComp24 *, component, 0x5c);
        if (comp) {
            comp->v21(2);
            comp->v5(0);
        }
    }
}
#ifdef __cplusplus
}
#endif
