// FUN_overlay_12__0212a0c8 - readable. matched: src/ov012/FUN_overlay_12__0212a0c8.c
/* Validate a Mag item's stat totals, sync, IQ, and photon blast fields. */
#define OV_SELF_0212A0C8
#include "psz_ov012_b.h"

int CityFacB_TradeItem_ValidateMag(const Desc *ctx) {
    int fields[4]; int a, b; int val_cur, i;
    Hdr gfx_handle = ctx->h; Hdr *hp = &gfx_handle; val_cur = hp->b[3]; if (val_cur < 0 || val_cur >= 33) return 0; val_cur = hp->b[2]; if (val_cur < 0 || val_cur >= 5) return 0;
    a = ctx->a;
    if ((((a & OV_S32(0xfe000000)) >> 25) & 0x7f) > 100) return 0;
    b = ctx->b;
    if (((b & 0x7f000000) >> 24) + (((a & 0x000007f0) >> 4) + (((a & 0x01fc0000) >> 18) + ((a & 0x0003f800) >> 11))) > 100) return 0;
    fields[0] = a & 0xf;
    fields[1] = (b & 0x000f0000) >> 16;
    fields[2] = (b & 0x00f00000) >> 20;
    fields[3] = (b & 0x0000f000) >> 12;
    for (i = 0; i < 4; i++) { if (fields[i] < 0 || fields[i] >= 10) return 0; }
    if (((b & 0x00000f00) >> 8) >= 12) return 0;
    if ((OV_S32((b & 0x1c)) >> 2) < 0 || (OV_S32((b & 0x1c)) >> 2) >= 5) return 0;
    return 1;
}
