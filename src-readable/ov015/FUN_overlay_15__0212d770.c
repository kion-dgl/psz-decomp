// FUN_overlay_15__0212d770 - readable. matched: src/ov015/FUN_overlay_15__0212d770.c
/* Draw the formatted value (SSID, WEP, or IP) for a settings row. */
#define OV_SELF_0212D770
#define OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_3
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsDrawItemValue(unsigned int item, int row)
{
    WifiPlayA_Settings_0212D770 *settings = WifiPlayB_ConfigGetActiveSlot();
    unsigned char text[33];
    int length;
    switch (item) {
    case 0:
        WifiPlayA_ManualSettingsDrawStringRow(settings->ssid, row);
        return;
    case 1:
        switch (settings->sec_type) {
        case 0: return;
        case 1: length = 10; break;
        case 2: length = 26; break;
        case 3: length = 32; break;
        }
        if (settings->sec_mode == 1) length /= 2;
        AT1_MI_CpuFill8(text, 0, 33);
        Mem_FillZeroBytes(text, '*', length);
        WifiPlayA_ManualSettingsDrawStringRow(text, row);
        return;
    case 3: if (!settings->auto_ip) WifiPlayA_ManualSettingsDrawIpRow(settings->ip, row); return;
    case 4: if (!settings->auto_ip) WifiPlayA_ManualSettingsDrawIpRow(settings->subnet, row); return;
    case 5: if (!settings->auto_ip) WifiPlayA_ManualSettingsDrawIpRow(settings->gw, row); return;
    case 7: if (!settings->auto_dns) WifiPlayA_ManualSettingsDrawIpRow(settings->dns1, row); return;
    case 8: if (!settings->auto_dns) WifiPlayA_ManualSettingsDrawIpRow(settings->dns2, row); return;
    default: return;
    }
}
