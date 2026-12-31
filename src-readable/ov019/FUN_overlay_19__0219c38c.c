// FUN_overlay_19__0219c38c - readable. matched: src/ov019/FUN_overlay_19__0219c38c.c
/* Step Dark Falz's altitude toward the configured min/max Y bounds during an ascent or descent. */
#define OV_SELF_0219C38C
#define OV019_CUSTOM_ALT_BOUNDS
#include "psz_ov019.h"

void BossDarkFalz_AltShiftStepHeight(unsigned char *state)
{
    unsigned char *actor = OV_PTR_AT(unsigned char *, state, 4);
    BossDarkFalzVec3 cur_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
    BossDarkFalzVec3 delta_pos;
    int cur_y = cur_pos.y;
    int step_dir = OV_S32_AT(state, 12);
    int next_y;
    const int *bound_ptr;
    unsigned int in_range;

    bound_ptr = (step_dir < 0) ? &g_BossDarkFalz_AltBounds.min_y : &g_BossDarkFalz_AltBounds.max_y;
    next_y = cur_y + *bound_ptr;
    in_range = (next_y > g_BossDarkFalz_AltBounds.min_y);
    bound_ptr = in_range ? &next_y : &g_BossDarkFalz_AltBounds.min_y;
    next_y = *bound_ptr;
    in_range = (next_y < g_BossDarkFalz_AltBounds.max_y);
    bound_ptr = in_range ? &next_y : &g_BossDarkFalz_AltBounds.max_y;
    next_y = *bound_ptr;
    delta_pos.x = 0;
    delta_pos.y = next_y - cur_y;
    delta_pos.z = 0;
    BossDarkFalz_ApplyScaledMotion(actor, &delta_pos);
}
