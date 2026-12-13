// FUN_overlay_12__0212be18 - readable. matched: src/ov012/FUN_overlay_12__0212be18.c
/* Search an 8-slot trade offer table for a matching inventory index. */
#define OV_SELF_0212BE18
#include "psz_ov012_b.h"

#pragma opt_strength_reduction off

int CityFacB_TradeOfferTable_FindByBagIdx(struct Entry *ctx, unsigned int value) {
    int i;
    for (i = 0; i < 8; i++) {
        if (value == ctx[i].key)
            return i;
    }
    return -1;
}
