// FUN_overlay_15__0211fcec - readable. matched: src/ov015/FUN_overlay_15__0211fcec.c
/* Extract AP list records and auxiliary metadata from an AOSS packet. */
#define OV_SELF_0211FCEC
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_1
#include "psz_ov015_a.h"

int WifiPlayA_AossExtractApEntries(int index, unsigned char *packet, int remaining,
    unsigned char *records, unsigned char *extras) {
    int flags = 0, result, amount, inner_len;
    unsigned char *record, *hdr;
    if (remaining <= 0) return -2;
    do {
        hdr = packet;
        if (packet[0] == g_WifiPlayA_AossPacketTypeIds[index]) goto found; /* note: shared exit path */
        amount = WifiPlayA_Ntohs(OV_U16_AT(packet, 2)) + 4;
        remaining -= amount;
        packet += amount;
    } while (remaining > 0);
    return -4;
found: /* note: shared exit label */
    packet += 4;
    inner_len = WifiPlayA_Ntohs(OV_U16_AT(hdr, 2));
    record = records + index * 0x350;
    do {
        switch (packet[0]) {
        case 3: result = WifiPlayA_AossParseConfigTlv(packet, record + 8); flags |= 1; break;
        case 4: result = WifiPlayA_AossParseConfigTlv(packet, record + 312); flags |= 2; break;
        case 5: result = WifiPlayA_AossParseSecurityTlv(packet, record + 616); flags |= 4; break;
        case 6: result = WifiPlayA_AossParseSecurityTlv(packet, record + 728); flags |= 8; break;
        case 10: result = WifiPlayA_AossReadSubRecord(packet, extras + ((index + 3) << 7)); break;
        default: result = -3; break;
        }
        if (result) return result;
        amount = WifiPlayA_Ntohs(OV_U16_AT(packet, 2)) + 4;
        inner_len -= amount;
        packet += amount;
    } while (inner_len > 0);
    g_WifiPlayA_AossContext[12] |= flags;
    return 0;
}
