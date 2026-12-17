// FUN_overlay_11__021233b4 - readable. matched: src/ov011/FUN_overlay_11__021233b4.c
/* Update the name entry panel: handle L/R/Start keyboard shortcuts, export confirmed name, or return on cancel. */
#define OV_SELF_021233B4
#include "psz_ov011.h"

int CharCreate_NamePanelUpdate(unsigned int *panel, unsigned short *out_event)
{
    unsigned int exported_name[4];
    int transitioned = 0;

    if (panel[1] == 0) {
        if (panel[2] == 0) {
            if (Pad_IsRepeatPressed(256)) {
                if (CharCreate_KbSwitchPage(CharCreate_KbGetInstance(), 1))
                    StageAudio_PlayCue(0, 0, 0, 0, -1);
            } else if (Pad_IsRepeatPressed(512)) {
                if (CharCreate_KbSwitchPage(CharCreate_KbGetInstance(), 0))
                    StageAudio_PlayCue(0, 0, 0, 0, -1);
            } else if (Pad_IsRepeatPressed(8)) {
                CharCreate_KbJumpToConfirm(CharCreate_KbGetInstance());
                StageAudio_PlayCue(0, 2, 0, 0, -1);
            }
        }
        CharCreate_KbUpdate(CharCreate_KbGetInstance());
        panel[2] = 0;
        switch (CharCreate_KbGetCloseStatus(CharCreate_KbGetInstance())) {
        case 1:
            PSZ_Str16_Init(exported_name);
            if (CharCreate_KbExportTaggedName(CharCreate_KbGetInstance(), exported_name) > 0) {
                TaggedName_Copy(&g_CharCreate_Draft, exported_name);
                TaggedName_Copy(&g_CharCreate_DraftBackupName, exported_name);
                out_event[0] = 7;
                out_event[1] = 3;
                panel[1] = 2;
                transitioned = 1;
            } else
                CharCreate_KbResetInput(CharCreate_KbGetInstance(), 0);
            break;
        case 2:
            out_event[0] = 5;
            out_event[1] = 1;
            panel[1] = 2;
            transitioned = 1;
            break;
        }
    } else if (panel[1] == 1) {
        CharCreate_KbUpdate(CharCreate_KbGetInstance());
        if (!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
            out_event[0] = 12;
            out_event[1] = 3;
            panel[1] = 2;
            transitioned = 1;
        }
    } else
        CharCreate_KbUpdate(CharCreate_KbGetInstance());
    return transitioned;
}
