// FUN_overlay_14__02120a04 - readable. matched: src/ov014/FUN_overlay_14__02120a04.c
/* Construct the confirmation/save-read dialog panel, init its canvas, and display initial prompt. */
#define OV_SELF_02120A04
#include "psz_ov014.h"

void *MainMenu_ConfirmPanelCtor(MainMenuConfirmPanel *panel, int mode)
{
    ShopRangeCursor_Ctor(panel, 2, 1);
    panel->vtable = OV_U32(g_MainMenu_ConfirmPanelVtable);
    panel->dialog_state = 0;
    PaletteFade_Ctor(panel->text_canvas);
    panel->option_count = 2;
    panel->selected_idx = 1;
    MainMenu_ConfirmPanelSetupBg(panel);
    SubHudMgr_GetOrCreate()->hud_mode = 4;
    if (mode == 0)
        MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 1, 1));
    else {
        panel->dialog_state = 4;
        SaveMgr_StartSlotRead(EquipBag_GetInstance());
        MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 0, 0));
    }
    return panel;
}
