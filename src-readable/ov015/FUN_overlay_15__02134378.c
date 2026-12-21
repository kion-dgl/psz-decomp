// FUN_overlay_15__02134378 - readable. matched: src/ov015/FUN_overlay_15__02134378.c
/* Find the next allowed Wi-Fi channel and start channel noise measurement. */
#define OV_SELF_02134378
#include "psz_ov015_b.h"

unsigned short WifiPlayB_WmMeasureNextChannel(unsigned short channel) {
    unsigned int mask = WM_GetAllowedChannel();
    if (mask == 0x8000) {
        WifiPlayB_WmRecordError(3);
        WifiPlayB_WmSetState(9);
        return 3;
    }
    if (mask == 0) {
        WifiPlayB_WmRecordError(22);
        WifiPlayB_WmSetState(9);
        return 24;
    }
    while (!((1U << (channel - 1)) & mask)) {
        channel++;
        if (channel > 16) return 24;
    }
    return WifiPlayB_WmStartMeasureChannel(WifiPlayB_WmMeasureChannelCb, channel);
}
