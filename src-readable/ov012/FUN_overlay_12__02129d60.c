// FUN_overlay_12__02129d60 - readable. matched: src/ov012/FUN_overlay_12__02129d60.c
/* Initialize a 12-byte trade control packet header and metadata. */
#define OV_SELF_02129D60
#include "psz_ov012_b.h"

void *CityFacB_TradeNet_InitControlPacket(char *ctx) {
    NetPacket_InitHeader(ctx);
    *OV_S16PTR((ctx+4))=-1;
    *OV_S16PTR((ctx+6))=-1;
    *OV_S32PTR((ctx+8))=0;
    NetPacket_SetMeta(ctx,9,1,12);
    return ctx;
}
