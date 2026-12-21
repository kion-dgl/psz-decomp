// FUN_overlay_21__0219a7e4 - readable. matched: src/ov021/FUN_overlay_21__0219a7e4.c
/* Return whether any player stands within Octo Diablo's close-range distance threshold. */
#define OV_SELF_0219A7E4
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
int BossOctoDiablo_AiHasPlayerInRange(char *ai)
{
    int slot;
    for (slot = 0; slot < 4; slot++) {
        if (OV021_U32_BASE_IDX(ai, 0x90, slot, 4) > 10) {
            BossOctoVec3 player_pos;
            if (G10_ActorGetWorldPos(slot, &player_pos)) {
                BossOctoVec3 origin = OV021_VEC_AT(OV_PTR_AT(char *, ai, 4), 0xfc);
                BossOctoVec3 diff;
                int dist_sq;
                G10_Vec3Sub(&diff, &player_pos, &origin);
                dist_sq = OV021_FX_MUL(diff.x, diff.x) + OV021_FX_MUL(diff.y, diff.y) + OV021_FX_MUL(diff.z, diff.z);
                dist_sq = OV021_VOL_S32_VAL(dist_sq);
                if (OV_BOOL_TEST(g_BossOctoDiablo_FxTable_021a12d4[1] > dist_sq))
                    return 1;
            }
        }
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
