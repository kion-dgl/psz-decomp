// FUN_overlay_20__0219e7e8 - readable. matched: src/ov020/FUN_overlay_20__0219e7e8.c
/* Trigger a ground shockwave ring effect and spatial SFX at the given position and yaw. */
#define OV_SELF_0219E7E8
#include "psz_ov020.h"

void BossReyburn_ShockwaveCtrlTrigger(char *self, const BossReyburnVec3 *position, unsigned angle)
{
    char *record = *OV_PTR(char **, (self + 228)), *effect;
    short screen[2];
    int handle;
    unsigned busy = (*OV_PTR(int *, (record + 28)) != -1);
    if (busy) return;
    *(BossReyburnVec3 *)(record + 12) = *position;
    *OV_PTR(int *, (record + 16)) = g_BossReyburn_ShockwaveParams[1];
    *OV_PTR(unsigned short *, (record + 24)) = angle;
    *OV_PTR(int *, (record + 4)) = FieldPropMgr_SpawnActor(self, 9, 1, 0);
    effect = HandleTable_ResolveObject(self, *OV_PTR(int *, (record + 4)));
    if (effect) {
        *(BossReyburnVec3 *)(effect + 92) = *(BossReyburnVec3 *)(record + 12);
        *OV_PTR(unsigned short *, (effect + 106)) = *OV_PTR(unsigned short *, (record + 24));
        EffectNode_RefreshTransform(effect);
    }
    handle = FieldPropMgr_SpawnActor(self, 11, 0, 0);
    effect = HandleTable_ResolveObject(self, handle);
    if (effect) {
        *(BossReyburnVec3 *)(effect + 92) = *position;
        *OV_PTR(unsigned short *, (effect + 106)) = angle;
        EffectNode_RefreshTransform(effect);
    }
    SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), position, 1);
    StageAudio_PlayCue(25, 11, screen[0], screen[1], 4);
    *OV_PTR(int *, (record + 28)) = 0;
}
