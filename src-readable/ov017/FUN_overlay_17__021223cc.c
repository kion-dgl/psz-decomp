// FUN_overlay_17__021223cc - readable. matched: src/ov017/FUN_overlay_17__021223cc.c
/* Look up a dialogue message string by ID from the currently bound story message bank. */
#define OV_SELF_021223CC
#include "psz_ov017.h"

void *StoryDialog_LookupMessageText(int *dialog_ctrl, int msg_id)
{
    void *msg_mgr;

    if (msg_id < 0)
        msg_id = 0;
    msg_mgr = Gp2_MsgMgrGetInstance();
    if (!msg_mgr)
        return 0;
    return ResourceTable_LookupEntry(msg_mgr, dialog_ctrl[67], dialog_ctrl[66], msg_id);
}
