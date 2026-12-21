// FUN_overlay_12__0212be3c - readable. matched: src/ov012/FUN_overlay_12__0212be3c.c
/* Return the Meseta value or stack count of a staged trade slot. */
#define OV_SELF_0212BE3C
#include "psz_ov012_b.h"

unsigned int CityFacB_TradeOfferTable_GetSlotValue(char *ctx, int index) {
    if(index>=0 && index<8)return G8Item_GetMesetaValue(ctx+20*index);
    return 0;
}
