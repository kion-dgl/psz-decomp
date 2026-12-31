// FUN_overlay_12__02127bec - readable. matched: src/ov012/FUN_overlay_12__02127bec.c
/* Step the Custom Shop menu state machine, child panels, and fade transitions. */
#define OV_SELF_02127BEC
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_CustomMenu_Update(char *self) {
    void *handles = G8PopupFont_GetBank();
    if (G9UiTexMgr_GetGaugeCtx(handles) != -1 && G9UiTexMgr_GetIconCtx(handles) != -1) StageObjTarget_Dispatch();
    int done = 0;
    Child *child;
    if (ScreenFade_IsAnyActive()) {
        if (*OV_S32PTR((self + 4)) == 0) CityFacB_CustomMenu_DrawButtons(self);
        return 0;
    }
    switch (*OV_S32PTR((self + 4))) {
    case 0:
        CityFacB_CustomMenu_DrawButtons(self);
        if (CityFacB_CustomMenu_PollNavInput(self)) {
            ScreenFade_Start(0, 2, 0);
            *OV_S32PTR((self + 8)) = *OV_S32PTR((self + 4));
            *OV_S32PTR((self + 4)) = 2;
        }
        if (Pad_IsRepeatPressed(2)) {
            ScreenFade_Start(0, 2, 0);
            StageAudio_PlayCue(0, 1, 0, 0, -1);
            done = 1;
        }
        break;
    case 1:
        child = *OV_PTR(Child **, (self + 16));
        if (child && child->update()) {
            ScreenFade_Start(0, 2, 0);
            *OV_S32PTR((self + 8)) = *OV_S32PTR((self + 4));
            *OV_S32PTR((self + 4)) = 2;
        }
        break;
    case 2:
        ScreenFade_Start(0, 1, 0);
        if (*OV_S32PTR((self + 8)) == 1) {
            child = *OV_PTR(Child **, (self + 16));
            if (child) {
                delete child;
                *OV_PTR(Child **, (self + 16)) = 0;
            }
            G2dBgLayer_LoadSync(self + 40, g_CityFacB_CustomMainBgPath, 3, 1, 4);
            G2dBgLayer_LoadSync(self + 44, g_CityFacB_CustomTopBgPath, 7, 1, 4);
            CityFacB_CustomMenu_LoadSprites(self + 20);
            CityFacB_CustomMenu_RecreateTextCanvas(self + 20);
            CityFacB_CustomMenu_DrawLabels(self);
            *OV_S32PTR((self + 8)) = *OV_S32PTR((self + 4));
            *OV_S32PTR((self + 4)) = 0;
        } else if (*OV_S32PTR((self + 8)) == 0) {
            CityFac_CustomRes_ReleaseGfx(self + 20);
            G2dBgLayer_LoadSync(self + 40, g_CityFacB_CustomSubBgPath, 3, 1, 4);
            if (*OV012B_VPPTR((self + 36))) TextBoxCanvas_ClearSurface(*OV012B_VPPTR((self + 36)), 0);
            if (!*OV_PTR(Child **, (self + 16))) *OV_PTR(Child **, (self + 16)) = CityFacB_CustomMenu_CreateSubPanel(self, *OV_S32PTR((self + 12)));
            *OV_S32PTR((self + 8)) = *OV_S32PTR((self + 4));
            *OV_S32PTR((self + 4)) = 1;
        }
        break;
    }
    return done;
}

#ifdef __cplusplus
}
#endif
