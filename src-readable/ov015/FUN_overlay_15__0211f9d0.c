// FUN_overlay_15__0211f9d0 - readable. matched: src/ov015/FUN_overlay_15__0211f9d0.c
/* Parse TLV fields from an AOSS key-exchange response block. */
#define OV_SELF_0211F9D0
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_7
#define OV015A_V_WIFIPLAYA_NTOHS_2
#include "psz_ov015_a.h"

int WifiPlayA_AossParseKeyTlv(unsigned char *src, struct WifiPlayA_Dst_0211F9D0 *dst) {
    unsigned char *p;

    WifiPlayA_MemSet(dst, 0, sizeof(struct WifiPlayA_Dst_0211F9D0));
    p = src;
    for (;;) {
        int len = WifiPlayA_Ntohs(OV_U16_AT(p, 2));
        unsigned short next;
        if (len <= 0)
            return -1;
        switch (p[0]) {
        case 0:
            WifiPlayA_MemCpy(dst->fld_0, p + 6, len);
            break;
        case 1:
            WifiPlayA_MemCpy(dst->fld_80, p + 6, len);
            break;
        case 2:
            WifiPlayA_MemCpy(dst->fld_100, p + 6, len);
            break;
        case 3:
        case 4:
            if (WifiPlayA_Ntohs(p[6]) <= 0)
                return -2;
            break;
        case 5:
            g_WifiPlayA_AossContext.fld_34 = WifiPlayA_Ntohl(WifiPlayA_ReadBeUint(p + 6, len));
            break;
        case 6:
            g_WifiPlayA_AossContext.fld_38 = WifiPlayA_Ntohl(WifiPlayA_ReadBeUint(p + 6, len));
            break;
        default:
            return -1;
        }
        next = OV_U16_AT(p, 4);
        if (next == 0) {
            break;
        }
        p = src + WifiPlayA_Ntohs(next);
    }
    return 0;
}
