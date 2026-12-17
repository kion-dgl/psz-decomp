// FUN_overlay_15__02129280 - readable. matched: src/ov015/FUN_overlay_15__02129280.c
/* Handle touch regions and D-pad/button input on the options menu. */
#define OV_SELF_02129280
#define OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOTTOM_1
#define OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOX_1
#define OV015A_V_G_WIFIPLAYA_OPTIONSCURSORRIGHT_1
#define OV015A_V_G_WIFIPLAYA_OPTIONSCURSORTOP_1
#define OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_2
#define OV015A_V_WIFIPLAYA_CURSORSHOWBOX_1
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenInput(void)
{
    const unsigned short *region=g_WifiPlayA_OptionsTouchRects;
    unsigned int i;
    for(i=0;i<3;i++,region+=4) {
        if(WifiPlayB_TouchIsPressedInRect(region)) {
            unsigned int index;
            WifiPlayA_FooterBarSetResultIfEmpty(1);
            *g_WifiPlayA_OptionsState=(unsigned char)i;
            index=*g_WifiPlayA_OptionsState;
            WifiPlayA_CursorShowBox((g_WifiPlayA_OptionsCursorBox)[index*4],
                (g_WifiPlayA_OptionsCursorTop)[index*4],
                (g_WifiPlayA_OptionsCursorRight)[index*4],
                (g_WifiPlayA_OptionsCursorBottom)[index*4]);
            return;
        }
    }
    if(WifiPlayB_InputIsTriggered(1)) { WifiPlayA_FooterBarSetResultIfEmpty(1);return; }
    if(WifiPlayB_InputIsTriggered(2)) { WifiPlayA_FooterBarSetResultIfEmpty(0);return; }
    if(WifiPlayB_InputIsRepeat(0x40)) { WifiPlayA_OptionsScreenMoveCursor(1);return; }
    if(WifiPlayB_InputIsRepeat(0x80)) WifiPlayA_OptionsScreenMoveCursor(3);
}
