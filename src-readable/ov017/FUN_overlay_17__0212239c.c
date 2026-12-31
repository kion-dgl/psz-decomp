// FUN_overlay_17__0212239c - readable. matched: src/ov017/FUN_overlay_17__0212239c.c
/* Look up a speaker name string by ID from the message manager, hiding placeholder '0' entries. */
#define OV_SELF_0212239C
#include "psz_ov017.h"

signed char *StoryDialog_LookupSpeakerName(int *dialog_ctrl, int speaker_id)
{
    void *msg_mgr;
    signed char *name_str;

    if (speaker_id < 0)
        speaker_id = 0;
    msg_mgr = Gp2_MsgMgrGetInstance();
    if (!msg_mgr)
        return 0;
    name_str = OV17_S8PTR(ResourceTable_LookupEntry(msg_mgr, dialog_ctrl[68], 0, speaker_id));
    if (*name_str == 48)
        return 0;
    return name_str;
}
