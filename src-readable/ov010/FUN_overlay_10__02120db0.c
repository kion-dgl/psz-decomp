// FUN_overlay_10__02120db0 - readable. matched: src/ov010/FUN_overlay_10__02120db0.c
/* Per-frame update for nickname entry: handle L/R/Start shortcuts, update keyboard, and commit text. */
#define OV_SELF_02120DB0
#define OV10_FRIENDKEY_SPLIT
#include "psz_ov010.h"

int WifiMenu_NameEntry_Update(WifiMenuNameEntry *screen, WifiMenuEvent *outEvent)
{
    short nameBuf[10];
    int codeStr[3];
    void *kb = WifiMenu_Kb_GetOrCreate();

    if (screen->state == 0) {
        if (screen->inputHandled == 0) {
            if (Pad_IsRepeatPressed(0x100)) {
                WifiMenu_Kb_SwitchPage(kb, 1);
                StageAudio_PlayCue(0, 0, 0, 0, -1);
            } else if (Pad_IsRepeatPressed(0x200)) {
                WifiMenu_Kb_SwitchPage(kb, 0);
                StageAudio_PlayCue(0, 0, 0, 0, -1);
            } else if (Pad_IsRepeatPressed(8)) {
                WifiMenu_Kb_JumpToOkButton(kb);
                StageAudio_PlayCue(0, 2, 0, 0, -1);
            }
        }

        WifiMenu_Kb_Update(kb);
        screen->inputHandled = 0;

        switch (WifiMenu_Kb_GetFinishStatus(kb)) {
        case 1:
            if (WifiMenu_Kb_CopyWideText(kb, &nameBuf[1], 9) > 0) {
                if (screen->mode == 0)
                    WifiMenu_SaveLocalNickname(&nameBuf[1]);
                else if (screen->mode == 1)
                    WifiMenu_SaveFriendNickname(&nameBuf[1], screen->friendIndex);
                else if (screen->mode == 2) {
                    long long pendingKey = WifiMenu_GetPendingFriendCode();
                    DWC_FriendKeyToData(codeStr, OV_S32(pendingKey), OV_S32(pendingKey >> 32));
                    FriendList_RegisterByText(codeStr, 1);
                    WifiMenu_SaveNewFriendName(&nameBuf[1], screen->friendIndex);
                }
                screen->state = 1;
                WifiMenu_NameEntry_RefreshPrompt(screen);
            } else
                WifiMenu_Kb_ResetInput(kb, 0);
            break;
        case 2:
            outEvent->type = 5;
            if (screen->mode == 1) {
                outEvent->kind = 2;
                outEvent->payload = screen->friendIndex;
                WifiMenu_RequestReturnFriendList();
            } else {
                outEvent->kind = 0;
                WifiMenu_RequestReturnMain();
            }
            return screen->state = 1;
        }
    } else
        WifiMenu_Kb_Update(kb);

    return 0;
}
