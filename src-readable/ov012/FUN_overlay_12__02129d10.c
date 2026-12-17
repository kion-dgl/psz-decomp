// FUN_overlay_12__02129d10 - readable. matched: src/ov012/FUN_overlay_12__02129d10.c
/* Verify that both sender and target party indices in a trade packet are valid. */
#define OV_SELF_02129D10
#include "psz_ov012_b.h"

int CityFacB_TradePacket_HasValidSlots(short *ctx) {
    if(ItemSlot_IsValid(ctx[2])&&ItemSlot_IsValid(ctx[3]))return 1;
    return 0;
}
