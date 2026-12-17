// FUN_overlay_21__0219d83c - readable. matched: src/ov021/FUN_overlay_21__0219d83c.c
/* Start the Phase 2 emergence sequence, reveal Phase 2 parts, and apply tentacle pattern. */
#define OV_SELF_0219D83C
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State01PhaseEmergeEnter(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *tentacles = OV_PTR_AT(char *, owner, 0xec);
    char *cam_mgr;
    int idx;

    for (idx = 0; idx < 4; idx++) {
        char *tentacle = tentacles + 188 * idx;
        OV_U16_AT(tentacle, 0x4e) = OV021_U16_TABLE_AT(g_BossOctoDiablo_StaticParam_021a00a0, idx);
        OV_U16_AT(tentacle, 0x4c) = OV021_VOL_U16_AT(tentacle, 0x4e);
        OV_S32_AT(tentacle, 0x44) = g_BossOctoDiablo_FxTable_021a1650[5];
        if (idx < 2) {
            BossOctoDiablo_TentacleApplyPattern(tentacle, 1);
            OV_S32_AT(tentacle, 0x18) = 0;
            OV_U16_AT(tentacle, 0x54) = 0x4000;
            {
                int sub_mode = 0;
            if (idx == 0)
                sub_mode = 1;
            else if (idx == 1)
                sub_mode = 2;
                OV_S32_AT(tentacle, 0x20) = sub_mode;
            }
        }
    }
    cam_mgr = g_BossOctoDiablo_CameraMgr;
    if (cam_mgr) {
        BossOctoComp24 *comp = OV_PTR_AT(BossOctoComp24 *, cam_mgr, 0x58);
        if (comp) {
            comp->v22(2);
            comp->v24(OV_U16_AT(owner, 0x108));
        }
    }
    StageEvent_StartTrack(owner, 6, 43, 4096, 0);
    ModelPartList_SetPartVisible(owner, 6, 1);
    OV_S32_AT(state, 12) = 0;
}
#ifdef __cplusplus
}
#endif
