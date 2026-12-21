// FUN_overlay_12__0212be04 - readable. matched: src/ov012/FUN_overlay_12__0212be04.c
/* Return a pointer to trade offer slot 0..7, or null if out of range. */
#define OV_SELF_0212BE04
#include "psz_ov012_b.h"

void *CityFacB_TradeOfferTable_GetSlot(char *self, int index) {
    if(index>=0 && index<8) return self+20*index;
    return 0;
}
