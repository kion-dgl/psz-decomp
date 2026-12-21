// FUN_overlay_20__0219ca7c - readable. matched: src/ov020/FUN_overlay_20__0219ca7c.c
/* Read the arena center reference position from the global stage object. */
#define OV_SELF_0219CA7C
#include "psz_ov020.h"

void BossReyburn_AerialFlybyGetCenterPos(void *unused_ctx, BossReyburnVec3 *out_pos)
{
    BossReyburnStageCenter *stage_obj;
    *out_pos = g_BossReyburn_ZeroVec3;
    stage_obj = OV020_PTR_STAGE_CENTER(g_BossReyburn_StageContext);
    if (stage_obj) {
        BossReyburnVec3 center_vec;
        const int *src_coords = &stage_obj->x;
        center_vec.x = src_coords[0];
        center_vec.y = src_coords[1];
        center_vec.z = src_coords[2];
        *out_pos = center_vec;
    }
}
