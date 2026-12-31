// FUN_overlay_18__0211f090 - readable. matched: src/ov018/FUN_overlay_18__0211f090.c
/* Poll keyboard page shortcuts, update the soft keyboard, and commit the entered name. */
#define OV_SELF_0211F090
#include "psz_ov018.h"

int WirelessMenu_NamePanelUpdate(int *panel, short *out_event)
{
    int transitioned = 0, name_valid;
    unsigned short tagged_name[8];
    if (panel[1] == 0) {
        Ov018VCharPtr dst_profile = OV_CPTR(&g_WirelessMenu_DraftProfile);
        if (Pad_IsRepeatPressed(256)) {
            WirelessMenu_KbSwitchPage(WirelessMenu_KbGetInstance(), 1);
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        } else if (Pad_IsRepeatPressed(512)) {
            WirelessMenu_KbSwitchPage(WirelessMenu_KbGetInstance(), 0);
            StageAudio_PlayCue(0, 0, 0, 0, -1);
        } else if (Pad_IsRepeatPressed(8)) {
            WirelessMenu_KbJumpToConfirm(WirelessMenu_KbGetInstance());
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
        if (!WirelessMenu_KbUpdate(WirelessMenu_KbGetInstance())) {
            name_valid = 1;
            if (WirelessMenu_KbGetCloseStatus(WirelessMenu_KbGetInstance()) == 1) {
                PSZ_Str16_Init(tagged_name);
                if (WirelessMenu_KbExportTaggedName(WirelessMenu_KbGetInstance(), tagged_name) > 0) {
                    TaggedName_Copy(dst_profile, tagged_name);
                    {
                        char *second_name = dst_profile + 16;
                        dst_profile = second_name;
                        TaggedName_Copy(second_name, tagged_name);
                    }
                    out_event[0] = 7;
                    out_event[1] = 3;
                    panel[1] = 2;
                    transitioned = 1;
                } else {
                    StageAudio_PlayCue(0, 5, 0, 0, -1);
                    name_valid = 0;
                }
            } else {
                out_event[0] = 5;
                out_event[1] = 1;
                panel[1] = 2;
                transitioned = 1;
            }
            if (!name_valid)
                WirelessMenu_KbResetInput(WirelessMenu_KbGetInstance(), 0);
        }
    } else if (panel[1] == 1) {
        WirelessMenu_KbUpdate(WirelessMenu_KbGetInstance());
        if (!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
            out_event[0] = 12;
            out_event[1] = 3;
            panel[1] = 2;
            transitioned = 1;
        }
    } else
        WirelessMenu_KbUpdate(WirelessMenu_KbGetInstance());
    return transitioned;
}
