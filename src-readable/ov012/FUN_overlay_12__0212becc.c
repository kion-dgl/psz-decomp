// FUN_overlay_12__0212becc - readable. matched: src/ov012/FUN_overlay_12__0212becc.c
/* Validate and store a local inventory item into a trade offer slot. */
#define OV_SELF_0212BECC
#include "psz_ov012_b.h"

int CityFacB_TradeOfferTable_SetLocalSlot(struct Entry *obj, int slot, int index, struct Entry *record) {
    if (CityFacB_TradeOfferTable_ValidateSlot(obj, slot, index, record)) {
        obj[slot].h = record->h;
        obj[slot].v = record->v;
        obj[slot].index = index;
        return 1;
    }
    return 0;
}
