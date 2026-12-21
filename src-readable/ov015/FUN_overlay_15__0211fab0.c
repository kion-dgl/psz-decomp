// FUN_overlay_15__0211fab0 - readable. matched: src/ov015/FUN_overlay_15__0211fab0.c
/* Parse TLV entries from an AOSS configuration payload. */
#define OV_SELF_0211FAB0
#include "psz_ov015_a.h"

int WifiPlayA_AossParseConfigTlv(const unsigned char *packet, unsigned char *output) {
    const unsigned char *record = packet + 6;
    unsigned int length;
    for (;;) {
        length = WifiPlayA_Ntohs(OV015A_CU16_AT(record, 2));
        switch (record[0]) {
        case 16:
        case 17:
        case 18:
        case 19:
            if (length > 5) return -1;
            break;
        case 32:
        case 33:
        case 34:
        case 35:
            if (length > 13) return -1;
            break;
        case 21:
        case 37:
            if (length > 33) return -1;
            break;
        }
        switch (record[0]) {
        case 16:
        case 32:
            WifiPlayA_MemCpy(output + 48, record + 6, length);
            OV_U32_AT(output, 4) = length;
            break;
        case 17:
        case 33:
            WifiPlayA_MemCpy(output + 112, record + 6, length);
            OV_U32_AT(output, 4) = length;
            break;
        case 18:
        case 34:
            WifiPlayA_MemCpy(output + 176, record + 6, length);
            OV_U32_AT(output, 4) = length;
            break;
        case 19:
        case 35:
            WifiPlayA_MemCpy(output + 240, record + 6, length);
            OV_U32_AT(output, 4) = length;
            break;
        case 21:
        case 37:
            if (length && record[length + 5]) return -1;
            WifiPlayA_MemCpy(output + 8, record + 6, length);
            break;
        default:
            return -1;
        }
        if (OV015A_CU16_AT(record, 4) == 0) break;
        record = packet + 6 + WifiPlayA_Ntohs(OV015A_CU16_AT(record, 4));
    }
    return 0;
}
