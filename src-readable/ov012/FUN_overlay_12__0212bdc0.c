// FUN_overlay_12__0212bdc0 - readable. matched: src/ov012/FUN_overlay_12__0212bdc0.c
/* Initialize an 8-slot trade offer table including its Meseta slot. */
#define OV_SELF_0212BDC0
#include "psz_ov012_b.h"

char *CityFacB_TradeOfferTable_Ctor(char *ctx) {
    char *iter = ctx;
    do {
        *OV_S32PTR((iter + 16)) = -1;
        BattleItemEntry_Clear(iter);
        iter += 20;
    } while (iter < ctx + 160);
    *OV_S32PTR((ctx + 156)) = 127;
    BattleItemEntry_Clear(ctx + 140);
    ctx[140] = 4;
    G10_ItemSetStackCount(ctx + 140, 0);
    return ctx;
}
