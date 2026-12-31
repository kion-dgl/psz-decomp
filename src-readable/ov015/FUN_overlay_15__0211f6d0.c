// FUN_overlay_15__0211f6d0 - readable. matched: src/ov015/FUN_overlay_15__0211f6d0.c
/* Process an AOSS stage-1 key-exchange packet and verify session state. */
#define OV_SELF_0211F6D0
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_6
#include "psz_ov015_a.h"

int WifiPlayA_AossHandleKeyPacket(int state, unsigned char *pkt, int *err_cnt, unsigned char *ctx) {
    unsigned char *hdr;
    unsigned char *sub;

    if (state != 1) {
        (*err_cnt)++;
        return state;
    }
    hdr = pkt + 12;
    sub = pkt + 36;
    if (WifiPlayA_AossCheckSeqDelta(ctx + 8, hdr + 16) < 0) {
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
    WifiPlayA_MemSet(g_WifiPlayA_AossSessionKey, 0, 0x6a0);
    if (WifiPlayA_AossExtractApEntries(0, sub, WifiPlayA_Ntohs(OV_U16_AT(hdr, 10)), g_WifiPlayA_AossSessionKey, g_WifiPlayA_AossWorkBufA) < 0) {
        (*err_cnt)++;
        return state;
    }
    if ((g_WifiPlayA_AossContext.fld_30 & g_WifiPlayA_AossContext.f2c) == 0) {
        return state;
    }
    *err_cnt = 0;
    return 2;
}
