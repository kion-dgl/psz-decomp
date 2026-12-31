// FUN_overlay_21__0219fdb8 - readable. matched: src/ov021/FUN_overlay_21__0219fdb8.c
/* Disable boss hitboxes, spawn defeat props, and start the Octo Diablo defeat sequence. */
#define OV_SELF_0219FDB8
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State19DefeatEnter(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *tentacles, *effect, *cam_mgr;
    BossOctoComp24 *comp;
    BossOctoVec3 pos;
    int idx;

    StageEvent_StartTrack(owner, 0, 21, 4096, 0);
    OV_U16_AT(owner, 0x10a) = 0;
    tentacles = OV_PTR_AT(char *, owner, 0xec);
    for (idx = 0; idx < 2; idx++)
        OV021_S32_STRIDE(tentacles, idx, 188, 24) = 12;
    G9EnemyPart_SetHitFlag(owner, 0, 0);
    G9EnemyPart_SetHitFlag(owner, 1, 0);
    G9EnemyPart_SetHitFlag(owner, 2, 0);
    OV_S32_AT(state, 20) = FieldPropMgr_SpawnActor(owner, 9, 0, 0);
    pos = OV021_VEC_AT(owner, 0x38);
    effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 20)));
    if (effect) {
        OV021_VEC_AT(effect, 0x5c) = pos;
        OV_U32_AT(effect, 0xe4) |= 2;
        OV_U32_AT(effect, 0xe4) |= 65536;
    }
    StageAudio_PlayCue(26, 16, 0, 0, 4);
    cam_mgr = g_BossOctoDiablo_CameraMgr;
    if (cam_mgr) {
        comp = OV_PTR_AT(BossOctoComp24 *, cam_mgr, 0x5c);
        if (comp)
            comp->v21(0);
        comp = OV_PTR_AT(BossOctoComp24 *, cam_mgr, 0x58);
        if (comp) {
            comp->v22(3);
            comp->v24(OV_U16_AT(owner, 0x108));
        }
    }
    OV_S32_AT(state, 12) = 0;
    OV_S32_AT(state, 16) = 0;
}
#ifdef __cplusplus
}
#endif
