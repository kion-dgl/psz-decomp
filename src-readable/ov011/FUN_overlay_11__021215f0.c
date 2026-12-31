// FUN_overlay_11__021215f0 - readable. matched: src/ov011/FUN_overlay_11__021215f0.c
/* Construct the appearance customization panel, resetting draft appearance on class change and setting up UI. */
#define OV_SELF_021215F0
#define OV011_CUSTOMIZE_INIT_GFX_2ARG
#include "psz_ov011.h"

void *CharCreate_CustomizeCtor(CharCreateCustomizePanel *panel)
{
    CharCreateDraft *draft;

    panel->vtable = g_CharCreate_CustomizeVtable;
    G2dBgLayer_Ctor(&panel->bg_layer_ctx);
    PaletteFade_Ctor(panel->text_canvas);
    panel->sprite_handle = -1;
    CharCreate_RowListCtor(&panel->rows);
    panel->arrow_anim = 0;
    panel->text_dirty = 1;
    panel->visible_row_count = 6;
    draft = &g_CharCreate_Draft;
    if (g_CharCreate_ModeFlags[1] != 1) {
        unsigned char cur_class = draft->appearance[0];
        if (g_CharCreate_LastClassId != cur_class) {
            CharCreateCameraMgr *cam_mgr;
            CharCreate_DraftResetAppearance(draft);
            draft->appearance[0] = cur_class;
            g_CharCreate_LastClassId = draft->appearance[0];
            cam_mgr = g_CharCreate_CameraMgr;
            if (cam_mgr) {
                void *camera = cam_mgr->cameras[cam_mgr->active_idx];
                if (camera)
                    QuestCamera_ResetAndRefresh(camera);
            }
        }
    } else
        panel->visible_row_count = 5;
    CharCreate_CustomizeInitGraphics(panel, draft);
    CharCreate_CustomizeLoadFromDraft(panel, draft);
    CharCreate_CustomizeSetupTextCanvas(panel, 0x1e, 0x90, 0xac, 0xc);
    {
        void *preview = CharCreate_PreviewGetInstanceAlt();
        if (preview)
            CharCreate_PreviewExitNameCamera(preview);
    }
    return panel;
}
