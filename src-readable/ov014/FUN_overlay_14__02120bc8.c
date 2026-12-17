// FUN_overlay_14__02120bc8 - readable. matched: src/ov014/FUN_overlay_14__02120bc8.c
/* Poll async save/delete completion, refresh character preview, and render dialog sprites. */
#define OV_SELF_02120BC8
#include "psz_ov014.h"

int MainMenu_ConfirmPanelUpdate(MainMenuConfirmPanel *panel)
{
    MainMenuCharRecord summary_rec;
    MainMenuSpriteDrawSigned btn_spr;
    MainMenuSpriteDrawSigned box_spr;
    void *hud_mgr = SubHudMgr_GetOrCreate();
    int state = panel->dialog_state;

    if (state == 2) {
        if (Gp3_SaveMgrIsBusy(EquipBag_GetInstance()) == 0) {
            void *preview;
            panel->dialog_state = 3;
            MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 1, 3));
            preview = MainMenu_PreviewGetInstance();
            if (preview)
                MainMenu_PreviewClearStaged(preview);
        }
    } else if (state == 4) {
        if (Gp3_SaveMgrIsBusy(EquipBag_GetInstance()) == 0) {
            void *preview;
            panel->dialog_state = 5;
            MainMenu_ConfirmPanelSetMsg(panel, MsgTableMgr_LookupEntry(0, 0, 1));
            PSZ_Str16_Init(&summary_rec.primary_name);
            PSZ_Str16_Init(&summary_rec.secondary_name);
            MainMenu_CharRecClear(&summary_rec);
            MainMenu_CharRecPackFromSave(&summary_rec, SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
            preview = MainMenu_PreviewGetInstance();
            if (preview)
                MainMenu_PreviewDrawInfo(preview, &summary_rec);
        }
    }

    NNS_G2dPushMtx();
    if (OV_U32(panel->dialog_state) <= 1u) {
        int opt_idx;
        for (opt_idx = 0; opt_idx < 2; opt_idx++) {
            vec16_zero(&btn_spr);
            G10_IconApplyDefaults(&btn_spr);
            btn_spr.glyph = g_MainMenu_ConfirmBtnGlyphs[opt_idx];
            if (opt_idx == panel->selected_idx)
                btn_spr.glyph++;
            btn_spr.x = 0x80000;
            btn_spr.y = (opt_idx * 23 + 314) << 12;
            SubHudSlot_SubmitSprite(hud_mgr, &btn_spr, 1);
        }
    }

    vec16_zero(&box_spr);
    G10_IconApplyDefaults(&box_spr);
    box_spr.glyph = 5;
    box_spr.x = 0x80000;
    box_spr.y = 0x107000;
    SubHudSlot_SubmitSprite(hud_mgr, &box_spr, 2);
    NNS_G2dPopMtx();
    FieldHudPrompt_RenderOverlays(hud_mgr);
    return 1;
}
