// FUN_overlay_12__021308c8 - readable. matched: src/ov012/FUN_overlay_12__021308c8.c
/* Build the list of populated play-record categories and reset the category scroll list. */
#define OV_SELF_021308C8
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_EnterCategoryList(int *ctx)
{
    char *cur_base;
    int idx;
    ctx[18] = 0;
    cur_base = PlayRecord_GetActive() + 604;
    for (idx = 0; idx < 12; idx++) {
        if (CityFacC_FriendRecord_CountActive(cur_base + 60 * idx) > 0) {
            ctx[19 + ctx[18]] = idx;
            ++ctx[18];
        }
    }
    int cur_v32 = ctx[32]; int v31 = ctx[31]; int v18 = ctx[18]; ctx[36] = cur_v32; CityFacC_ScrollList_Init(ctx + 33, v18, 5, v31);
    ctx[17] = 0;
    ctx[37] = 1;
}
