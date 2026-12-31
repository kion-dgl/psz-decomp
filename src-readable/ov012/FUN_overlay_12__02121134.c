// FUN_overlay_12__02121134 - readable. matched: src/ov012/FUN_overlay_12__02121134.c
/* Tick the hub facility state machine, render icons, and handle transitions. */
#define OV_SELF_02121134
#define OV012A_V_G8FIELDMENU_OPENMODE_1
#include "psz_ov012_a.h"

void CityFacA_HubUpdateScene(int *self)
{
    int notify;
    void *resources;
    if (self[16]) {
        resources = G8PopupFont_GetBank();
        if (G9UiTexMgr_GetGaugeCtx(resources) != -1 && G9UiTexMgr_GetIconCtx(resources) != -1) StageObjTarget_Dispatch();
    }
    notify = 0;
    switch ((unsigned)self[4]) {
    case 0:
        if (ScreenFade_IsAnyActive()) { CityFacA_HubDrawMenuSprites(self); return; }
        if (CityFacA_HubHandleInput(self)) CityFacA_HubSetState(self, 2);
        if (Pad_IsRepeatPressed(2)) {
            StageAudio_PlayCue(0, 1, 0, 0, -1); self[18] = 1; ScreenFade_Start(0, 2, 0); CityFacA_HubSetState(self, 2);
        }
        break;
    case 1:
        if (CityFacA_HubUpdateSubPanels(self)) {
            CityFacA_HubSetState(self, 2);
            if (ScreenFade_IsAnyActive()) break;
        }
    case 2:
        if (ScreenFade_IsAnyActive()) return;
        if (self[18]) { CityFacA_HubSetState(self, 3); notify = 1; }
        else if (self[5] == 1) {
            ScreenFade_Start(CityFacA_HubIsLowerSelection(self), 1, 0);
            if (self[6] == 2) CityFacA_HubBgSetupMain(self);
            CityFacA_HubLoadAssets(self); CityFacA_HubSetState(self, 0);
        } else if (self[5] == 0) {
            if ((unsigned)self[6] <= 1) ScreenFade_Start(0, 1, 0);
            CityFacA_HubReleaseAssets(self); CityFacA_HubInitSubPanels(self); CityFacA_HubSetState(self, 1);
        }
        break;
    case 3:
        break;
    }
    CityFacA_HubDrawMenuSprites(self);
    if (notify) G8FieldMenu_OpenMode(g_FieldMenuCtrl, 14);
}
