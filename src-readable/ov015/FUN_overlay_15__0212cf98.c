// FUN_overlay_15__0212cf98 - readable. matched: src/ov015/FUN_overlay_15__0212cf98.c
/* Handle touch and button input on the manual settings list screen. */
#define OV_SELF_0212CF98
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_3
#define OV015A_V_WIFIPLAYB_TASKCREATE_5
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsInput(void)
{
    unsigned char *owner=(g_WifiPlayA_ManualSettingsState.field_8);
    void *task;
    if(OV_VPTR_AT(owner, 56) || owner[0x45])return;
    if(WifiPlayA_ManualSettingsPollAction())return;
    if(WifiPlayB_InputIsTriggered(1)){
        WifiPlayA_ManualSettingsActivateItem(g_WifiPlayA_ManualSettingsState.field_0);return;
    }
    if(WifiPlayB_InputIsTriggered(2)){
        WifiPlayB_SoundPlaySe(7);(g_WifiPlayA_ManualSettingsState.field_8)[0x40]=13;
        WifiPlayA_SceneSetNext(WifiPlayA_ManualSettingsScrollAnim);return;
    }
    if(WifiPlayB_InputIsRepeat(0x200)){
        if(g_WifiPlayA_ManualSettingsState.field_4==145){
            if((g_WifiPlayA_ManualSettingsState.field_8)[0x47])return;
            WifiPlayB_SoundPlaySe(9);(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=1;return;
        }
        WifiPlayB_SoundPlaySe(19);
        task=WifiPlayB_TaskCreate(0,WifiPlayA_ManualSettingsOnScrollEvent,0,120);
        *OV_PTR(void **, ((g_WifiPlayA_ManualSettingsState.field_8)+ 56))=task;return;
    }
    if(WifiPlayB_InputIsHeld(0x200)){(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=0;return;}
    if(WifiPlayB_InputIsRepeat(0x100)){
        if(g_WifiPlayA_ManualSettingsState.field_4==0){
            if((g_WifiPlayA_ManualSettingsState.field_8)[0x47])return;
            WifiPlayB_SoundPlaySe(9);(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=1;return;
        }
        WifiPlayB_SoundPlaySe(19);
        task=WifiPlayB_TaskCreate(0,WifiPlayA_ManualSettingsScrollStep,0,120);
        *OV_PTR(void **, ((g_WifiPlayA_ManualSettingsState.field_8)+ 56))=task;return;
    }
    if(WifiPlayB_InputIsHeld(0x100)){(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=0;return;}
    if(WifiPlayB_InputIsRepeat(0x40)){WifiPlayA_ManualSettingsMoveCursor(1);return;}
    if(WifiPlayB_InputIsHeld(0x40)){(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=0;return;}
    if(WifiPlayB_InputIsRepeat(0x80)){WifiPlayA_ManualSettingsMoveCursor(3);return;}
    if(WifiPlayB_InputIsHeld(0x80)){(g_WifiPlayA_ManualSettingsState.field_8)[0x47]=0;return;}
    if(WifiPlayB_InputIsRepeat(0x20)){WifiPlayA_ManualSettingsMoveCursor(0);return;}
    if(WifiPlayB_InputIsRepeat(0x10))WifiPlayA_ManualSettingsMoveCursor(2);
}
