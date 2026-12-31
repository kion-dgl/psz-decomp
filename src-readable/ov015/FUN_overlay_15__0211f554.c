// FUN_overlay_15__0211f554 - readable. matched: src/ov015/FUN_overlay_15__0211f554.c
/* Validate an incoming AOSS stage-0 hello response packet. */
#define OV_SELF_0211F554
#include "psz_ov015_a.h"

int WifiPlayA_AossHandleHelloPacket(int state, unsigned char *pkt, int *err_cnt, void *ctx, int unused_socket) {
    unsigned char *hdr = pkt + 12;

    if (WifiPlayA_Ntohs(OV_U16_AT(pkt, 12)) < 1) {
        (*err_cnt)++;
        return state;
    }
    if (hdr[0xf] != 0x11) {
        (*err_cnt)++;
        return state;
    }
    if (WifiPlayA_AossDecryptPacket(pkt + 12) > 0) {
        (*err_cnt)++;
        return state;
    }
    switch (WifiPlayA_Ntohs(OV_U16_AT(hdr, 6))) {
    case 0x1010:
        state = WifiPlayA_AossHandleOfferPacket(state, pkt, err_cnt, ctx);
        break;
    case 0x2010:
        state = WifiPlayA_AossHandleKeyPacket(state, pkt, err_cnt, ctx);
        break;
    case 0x3010:
        state = WifiPlayA_AossHandleConfigPacket(state, pkt, err_cnt, ctx);
        break;
    }
    return state;
}
