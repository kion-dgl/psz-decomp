// FUN_overlay_14__02120f7c - readable. matched: src/ov014/FUN_overlay_14__02120f7c.c
/* Sync focused slot with the preview stage and render all 3 slot cards and 2 lower buttons. */
#define OV_SELF_02120F7C
#define OV014_ARM_G2D_MTX
#include "psz_ov014.h"

int MainMenu_CharSelectUpdate(MainMenuCharSelect *panel)
{
    int card_idx;
    unsigned int btn_idx;
    int selected = panel->selected_idx;
    void *hud_mgr;
    MainMenuSpriteDraw btn_spr;

    if (panel->prev_selected != selected) {
        int showed_hint = 0;
        void *preview = MainMenu_PreviewGetInstance();
        if (preview) {
            if (selected >= 0 && selected < 3) {
                MainMenuSlotCard *card = &panel->cards[selected];
                MainMenu_PreviewStageSlot(preview, selected, &card->record);
            } else {
                MainMenu_PreviewClearStaged(preview);
                if (selected == 4) {
                    showed_hint = 1;
                    MainMenu_PreviewShowDeleteHint(preview);
                }
                if (!showed_hint)
                    MainMenu_PreviewHideDeleteHint(preview);
            }
        }
        panel->prev_selected = selected;
    }

    hud_mgr = SubHudMgr_GetOrCreate();
    NNS_G2dPushMtx();
    card_idx = 0;
    do {
        if (card_idx == selected)
            MainMenu_SlotCardRender(&panel->cards[card_idx], 1);
        else
            MainMenu_SlotCardRender(&panel->cards[card_idx], 0);
        card_idx++;
    } while (card_idx < 3);

    for (btn_idx = 0; btn_idx < 2u; btn_idx++) {
        btn_spr.glyph = 0;
        btn_spr.attr = 0;
        btn_spr.prio = 0;
        btn_spr.glyph = 0;
        btn_spr.attr = 0;
        btn_spr.prio = 0;
        btn_spr.y = 0;
        btn_spr.x = 0;
        btn_spr.glyph = g_MainMenu_CharSelectBtnGlyphs[btn_idx];
        if (OV_S32(btn_idx) + 3 == selected)
            btn_spr.glyph++;
        btn_spr.x = 0x80000;
        btn_spr.y = (btn_idx * 23u + 314u) << 12;
        SubHudSlot_SubmitSprite(hud_mgr, &btn_spr, 1);
    }
    NNS_G2dPopMtx();
    FieldHudPrompt_RenderOverlays(hud_mgr);
    return 1;
}
