// FUN_overlay_14__02121118 - readable. matched: src/ov014/FUN_overlay_14__02121118.c
/* Render the 3 upper and 2 lower main mode select button sprites on the sub-screen. */
#define OV_SELF_02121118
#include "psz_ov014.h"

int MainMenu_ModeSelectUpdate(MainMenuModeSelect *panel)
{
    void *hud_mgr = SubHudMgr_GetOrCreate();
    MainMenuSpriteDraw upper_spr;
    MainMenuSpriteDraw lower_spr;
    int btn_idx;

    NNS_G2dPushMtx();
    for (btn_idx = 0; btn_idx < 3; btn_idx++) {
        vec16_zero(&upper_spr);
        G10_IconApplyDefaults(&upper_spr);
        upper_spr.x = 0x80000;
        upper_spr.y = (OV_U32(btn_idx) * 27u + 228u) << 12;
        upper_spr.glyph = g_MainMenu_ModeSelectBtnGlyphs[btn_idx];
        if (btn_idx == panel->selected_idx)
            upper_spr.glyph++;
        SubHudSlot_SubmitSprite(hud_mgr, &upper_spr, 1);
    }
    for (btn_idx = 3; btn_idx < 5; btn_idx++) {
        vec16_zero(&lower_spr);
        G10_IconApplyDefaults(&lower_spr);
        lower_spr.x = 0x80000;
        lower_spr.y = ((OV_U32(btn_idx) - 3u) * 23u + 314u) << 12;
        lower_spr.glyph = g_MainMenu_ModeSelectBtnGlyphs[btn_idx];
        if (btn_idx == panel->selected_idx)
            lower_spr.glyph++;
        SubHudSlot_SubmitSprite(hud_mgr, &lower_spr, 1);
    }
    NNS_G2dPopMtx();
    FieldHudPrompt_RenderOverlays(hud_mgr);
    return 1;
}
