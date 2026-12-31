// FUN_overlay_6__0211ea48 - readable. matched: src/ov006/FUN_overlay_6__0211ea48.c
/* Construct the nine-line staff credits roll, set its default scroll speed, and reset all lines. */
#define OV_SELF_0211EA48
#include "psz_ov006.h"

void *EndingCredits_RollCtor(unsigned char *roll)
{
    int line_idx;

    OV_S32_AT(roll, 0) = 0;
    OV_S32_AT(roll, 4) = 0;
    crt_construct_array(roll + 8, OV006_LINE_COUNT, OV006_LINE_STRIDE,
                        OV_PTR(Ov006LifecycleFn, OV_UINT(g_EndingCredits_LineCtorThumb) + 0u),
                        OV_PTR(Ov006LifecycleFn, OV_UINT(g_EndingCredits_LineDtorThumb) + 0u));
    OV_S32_AT(roll, 2600) = 0;
    OV_S32_AT(roll, 2604) = OV006_DEFAULT_SCROLL_SPEED;
    OV_S32_AT(roll, 2608) = -1;
    for (line_idx = 0; line_idx < OV006_LINE_COUNT; line_idx++)
        EndingCredits_LineReset(roll + 8 + OV006_LINE_STRIDE * line_idx);
    return roll;
}
