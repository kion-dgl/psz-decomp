// FUN_overlay_15__0212b380 - readable. matched: src/ov015/FUN_overlay_15__0212b380.c
/* Render an access point SSID string onto its list row canvas. */
#define OV_SELF_0212B380
#define OV015A_V_G_WIFIPLAYA_APLISTSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_ApListDrawSsidRow(int entry, int row)
{
    unsigned char *owner = g_WifiPlayA_ApListState[1];
    int offset = entry * 42;
    int length = WifiPlayB_StrNLen(*OV_PTR(unsigned char **, owner) + offset, 32);
    int y = row * 28, i, count;
    unsigned short text[17];
    owner = g_WifiPlayA_ApListState[1];
    if (entry >= owner[0x51]) return;
    if (length <= 16) y += 6;
    AT1_MI_CpuFill8(text, 0, 34);
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) text[i] = (*OV_PTR(unsigned char **, g_WifiPlayA_ApListState[1]))[offset + i];
    WifiPlayB_CanvasDrawGlyph(OV_VPTR_AT(g_WifiPlayA_ApListState[1], 12), 10, y, 2, 10, text, 1);
    if (length > 16) {
        AT1_MI_CpuFill8(text, 0, 34);
        length -= 16;
        for (i = 0; i < length; i++) text[i] = (*OV_PTR(unsigned char **, g_WifiPlayA_ApListState[1]))[offset + i + 16];
        WifiPlayB_CanvasDrawGlyph(OV_VPTR_AT(g_WifiPlayA_ApListState[1], 12), 10, y + 12, 2, 10, text, 1);
    }
}
