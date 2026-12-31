// FUN_overlay_12__0212d394 - readable. matched: src/ov012/FUN_overlay_12__0212d394.c
/* Read a quest's clear count for a given difficulty row from the play record. */
#define OV_SELF_0212D394
#include "psz_ov012_b.h"

int CityFacB_QuestRecord_GetClearCount(char *ctx, int index, int row) {
    if (index >= 0 && index < 29 && row >= 0 && row <= 2) return *OV_S16PTR((ctx + 14 + row * 58 + index * 2));
    return 0;
}
