// FUN_overlay_15__0211f7a8 - readable. matched: src/ov015/FUN_overlay_15__0211f7a8.c
/* Process an AOSS stage-2 configuration packet and extract payload. */
#define OV_SELF_0211F7A8
#include "psz_ov015_a.h"

int WifiPlayA_AossHandleConfigPacket(int state, unsigned char *pkt, int *err_cnt, unsigned char *ctx) {
    unsigned char *sub;

    if (state != 2) {
        (*err_cnt)++;
        return state;
    }
    sub = pkt + 36;
    if (WifiPlayA_AossCheckSeqDelta(ctx + 16, ((struct WifiPlayA_Hdr_0211F7A8 *)(pkt + 12))->data) < 0) {
        (*err_cnt)++;
        return state;
    }
    if (sub[0] != 7) {
        (*err_cnt)++;
        return state;
    }
    if (WifiPlayA_Ntohs(OV_U16_AT(sub, 2)) == 0) {
        (*err_cnt)++;
        return state;
    }
    if (WifiPlayA_Ntohl(OV_U32_AT(sub, 4)) == 0) {
        return 100;
    }
    if (WifiPlayA_Ntohl(OV_U32_AT(sub, 4)) == -2) {
        WifiPlayA_AossSetStatus(0x14);
        return -1;
    }
    if (WifiPlayA_Ntohl(OV_U32_AT(sub, 4)) == -3) {
        WifiPlayA_AossSetStatus(0x15);
        return -1;
    }
    WifiPlayA_AossSetStatus(0x18);
    return -1;
}
