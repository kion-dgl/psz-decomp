// FUN_overlay_14__0211ff10 - readable. matched: src/ov014/FUN_overlay_14__0211ff10.c
/* Poll page/start shortcuts, tick keyboard, save entered name on confirm, and emit menu event. */
#define OV_SELF_0211FF10
#include "psz_ov014.h"

int MainMenu_KbPanelUpdate(MainMenuKbPanel *panel, unsigned short *out_event)
{
    MainMenuTaggedName entered_name;
    int emitted = 0;

    if (panel->closed == 0) {
        if (Pad_IsRepeatPressed(256)) {
            MainMenu_KbSwitchPage(MainMenu_KbGetInstance(), 1);
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        } else if (Pad_IsRepeatPressed(512)) {
            MainMenu_KbSwitchPage(MainMenu_KbGetInstance(), 0);
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        } else if (Pad_IsRepeatPressed(8)) {
            MainMenu_KbJumpToConfirm(MainMenu_KbGetInstance());
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
        if (!MainMenu_KbUpdate(MainMenu_KbGetInstance())) {
            if (MainMenu_KbGetCloseStatus(MainMenu_KbGetInstance()) == 1u) {
                PSZ_Str16_Init(&entered_name);
                if (MainMenu_KbExportTaggedName(MainMenu_KbGetInstance(), &entered_name) > 0
                    && G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
                    char *save_record = OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
                    TaggedName_Copy(save_record, &entered_name);
                    TaggedName_Copy(save_record + 16, &entered_name);
                    out_event[0] = 7;
                    out_event[1] = 4;
                    panel->closed = 1;
                    emitted = 1;
                } else {
                    StageAudio_PlayCue(0, 5, 0, 0, -1);
                    MainMenu_KbResetInput(MainMenu_KbGetInstance(), 0);
                }
            } else {
                out_event[0] = 7;
                out_event[1] = 2;
                panel->closed = 1;
                emitted = 1;
            }
        }
    } else
        MainMenu_KbUpdate(MainMenu_KbGetInstance());
    return emitted;
}
