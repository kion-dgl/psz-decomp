// FUN_overlay_15__0211f5f4 - readable. matched: src/ov015/FUN_overlay_15__0211f5f4.c
/* Process an AOSS stage-0/1 offer packet and extract challenge data. */
#define OV_SELF_0211F5F4
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_5
#include "psz_ov015_a.h"

int WifiPlayA_AossHandleOfferPacket(int state, unsigned char *pkt, int *err_cnt, unsigned char *ctx) {
    unsigned char *hdr;
    unsigned char *sub;
    int status_val;

    if (state) {
        (*err_cnt)++;
        return state;
    }
    hdr = pkt + 12;
    sub = pkt + 36;
    if (WifiPlayA_AossCheckSeqDelta(ctx, hdr + 16) < 0) {
        (*err_cnt)++;
        return state;
    }
    if (WifiPlayA_Ntohs(OV_U16_AT(sub, 2)) == 0) {
        (*err_cnt)++;
        return state;
    }
    if (sub[0] == 7) {
        if (WifiPlayA_Ntohl(OV_U32_AT(sub, 4)) == -2)
            WifiPlayA_AossSetStatus(0x14); else if (WifiPlayA_Ntohl(OV_U32_AT(sub, 4)) == -3)
                WifiPlayA_AossSetStatus(0x15); else
                    WifiPlayA_AossSetStatus(0x18);
        return -1;
    }
    if (sub[0] != 1) {
        (*err_cnt)++;
        return state;
    }
    status_val = WifiPlayA_AossParseKeyTlv(sub + 4, g_WifiPlayA_AossWorkBufA);
    if (status_val < 0) {
        if (status_val == -2) {
            WifiPlayA_AossSetStatus(0x16);
            return -1;
        }
        (*err_cnt)++;
        return state;
    }
    g_WifiPlayA_AossContext = WifiPlayA_AossHasFlagBit4(WifiPlayA_Ntohs(OV_U16_AT(hdr, 12)));
    *err_cnt = 0;
    return 1;
}
