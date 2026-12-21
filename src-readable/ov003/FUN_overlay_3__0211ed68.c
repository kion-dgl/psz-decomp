// FUN_overlay_3__0211ed68 - readable. matched: src/ov003/FUN_overlay_3__0211ed68.c
/* Clear the prompt text surface and draw the indexed message string when the archive and text box are valid. */
#define OV_SELF_0211ED68
#include "psz_ov003.h"

void NetConn_DrawPromptText(NetConnContext *ctx, int msg_index)
{
    void *msg_mgr;
    void *msg_str;

    TextBoxCanvas_ClearSurface(ctx->text_box, 0);
    msg_mgr = Gp2_MsgMgrGetInstance();
    if (msg_mgr && ctx->msg_archive_id != -1) {
        msg_str = ResourceTable_LookupEntry(msg_mgr, ctx->msg_archive_id, 0, msg_index);
        if (ctx->text_box)
            TextLayer_DrawControlStr(ctx->text_box, msg_str, 128, 70, 2);
    }
}
