// FUN_overlay_15__0212df28 - readable. matched: src/ov015/FUN_overlay_15__0212df28.c
/* Apply a scrollbar event and redraw manual settings rows. */
#define OV_SELF_0212DF28
#define OV015A_V_FX_MODS32_2
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_15
#define OV015A_V_WIFIPLAYB_TASKDESTROYSELF_4
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsOnScrollEvent(unsigned event,unsigned unused_data){
    int remainder;
    WifiPlayB_ScrollbarSync();
    WifiPlayA_CursorClear();
    g_WifiPlayA_ManualSettingsState.field_4+=6;
    remainder=FX_ModS32(g_WifiPlayA_ManualSettingsState.field_4,29);
    if(remainder>=6){WifiPlayA_ManualSettingsUpdateScrollOam();return;}
    g_WifiPlayA_ManualSettingsState.field_4-=remainder;
    WifiPlayA_ManualSettingsRefreshRows();
    WifiPlayB_ScrollbarSetCallback(FixedMath_Div(g_WifiPlayA_ManualSettingsState.field_4*55,145));
    WifiPlayB_ScrollbarReset();
    WifiPlayA_ManualSettingsRefreshHighlight();
    OV_U32_AT(g_WifiPlayA_ManualSettingsState.field_8, 56)=0;
    WifiPlayB_TaskDestroySelf(0,event);
}
