// FUN_overlay_15__021294f8 - readable. matched: src/ov015/FUN_overlay_15__021294f8.c
/* Update the highlight palette for the selected options menu button. */
#define OV_SELF_021294F8
#define OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_5
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenApplyPalette(void) {
    unsigned index = g_WifiPlayA_OptionsState.idx;
    void *pal = g_WifiPlayA_OptionsState.pal;
    unsigned slot = g_WifiPlayA_OptionsPalSlots[index];
    WifiPlayB_BgPaletteCopySlot(pal, slot, slot);
}
