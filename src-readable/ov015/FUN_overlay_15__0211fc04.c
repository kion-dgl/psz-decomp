// FUN_overlay_15__0211fc04 - readable. matched: src/ov015/FUN_overlay_15__0211fc04.c
/* Parse security mode and key strings from an AOSS TLV stream. */
#define OV_SELF_0211FC04
#include "psz_ov015_a.h"

int WifiPlayA_AossParseSecurityTlv(unsigned char *src, struct WifiPlayA_DstFc04_0211FC04 *dst) {
    unsigned char *p = src + 6;

    for (;;) {
        unsigned int len = WifiPlayA_Ntohs(OV_U16_AT(p, 2));
        unsigned short next;

        switch (p[0]) {
        case 0x30:
        case 0x40:
            if (len > 0x40)
                return -1;
            break;
        case 0x35:
        case 0x45:
            if (len > 0x21)
                return -1;
            break;
        }
        switch (p[0]) {
        case 0x30:
        case 0x40:
            WifiPlayA_MemCpy(dst->bin, p + 6, len);
            dst->len = len;
            break;
        case 0x35:
        case 0x45:
            if (len && p[len + 5])
                return -1;
            WifiPlayA_MemCpy(dst->str, p + 6, len);
            break;
        default:
            return -1;
        }
        next = OV_U16_AT(p, 4);
        if (next == 0) {
            break;
        }
        p = (src + 6) + WifiPlayA_Ntohs(next);
    }
    return 0;
}
