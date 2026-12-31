// FUN_overlay_20__0219d59c - readable. matched: src/ov020/FUN_overlay_20__0219d59c.c
/* Spawn a flame pillar hazard effect and play spatial eruption SFX at the given position. */
#define OV_SELF_0219D59C
#include "psz_ov020.h"

void BossReyburn_FlamePillarSpawn(char *self, const BossReyburnVec3 *position, int scaled)
{
    int i = 0;
    int sentinel = g_BossReyburn_InvalidHandleA;
    for (; i < 6; i++) {
        char *record = *OV_PTR(char **, (self + 220)) + 28 * i;
        char *effect;
        short screen[2];
        unsigned busy = (*OV_PTR(int *, (record + 4)) != sentinel);
        if (busy) continue;
        *OV_PTR(int *, (record + 24)) = scaled != 0;
        *(BossReyburnVec3 *)(record + 12) = *position;
        *OV_PTR(int *, (record + 4)) = FieldPropMgr_SpawnActor(self, 6, 0, 0);
        effect = HandleTable_ResolveObject(self, *OV_PTR(int *, (record + 4)));
        if (effect) {
            *(BossReyburnVec3 *)(effect + 92) = *position;
            if (scaled) {
                if (!(g_BossReyburn_FlamePillarInitGuard & 1)) {
                    g_BossReyburn_FlamePillarParams[3] = g_BossReyburn_FlamePillarParams[0];
                    g_BossReyburn_FlamePillarParams[4] = g_BossReyburn_FlamePillarParams[0];
                    g_BossReyburn_FlamePillarParams[5] = g_BossReyburn_FlamePillarParams[0];
                    g_BossReyburn_FlamePillarInitGuard |= 1;
                }
                *(BossReyburnVec3 *)(effect + 80) = g_BossReyburn_FlamePillarScaleVec;
            }
        }
        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), position, 1);
        StageAudio_PlayCue(25, 11, screen[0], screen[1], 4);
        OV_U32_AT(self, 236) |= 1024;
        break;
    }
}
