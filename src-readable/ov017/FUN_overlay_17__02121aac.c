// FUN_overlay_17__02121aac - readable. matched: src/ov017/FUN_overlay_17__02121aac.c
/* Populate the dialogue box speaker nameplate and first message page from the active message bank. */
#define OV_SELF_02121AAC
#include "psz_ov017.h"

void StoryDialog_SetMessage(int *dialog_ctrl, int speaker_id, int msg_id, unsigned int msg_flags)
{
    void *msg_text;

    dialog_ctrl[65] = 1;
    dialog_ctrl[69] = speaker_id;
    if (msg_flags & 16)
        speaker_id = 26;
    dialog_ctrl[70] = speaker_id;
    dialog_ctrl[71] = msg_id;
    dialog_ctrl[73] = 1;
    dialog_ctrl[74] = OV_BOOL_TEST(msg_flags & 8);
    dialog_ctrl[75] = OV_BOOL_TEST(msg_flags & 4);
    TextBoxCanvas_ClearSurface(dialog_ctrl + 15, 0);
    msg_text = StoryDialog_LookupSpeakerName(dialog_ctrl, dialog_ctrl[70]);
    if (msg_text)
        TextLayer_DrawControlStr(dialog_ctrl + 15, msg_text, 0, 0, 2);
    msg_text = OV_VPTR(StoryDialog_LookupMessageText(dialog_ctrl, msg_id));
    StoryDialog_LoadNextPage(dialog_ctrl, msg_text);
    if (dialog_ctrl[74] == 1)
        dialog_ctrl[72] = 4095;
}
