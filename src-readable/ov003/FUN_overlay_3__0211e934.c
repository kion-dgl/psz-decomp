// FUN_overlay_3__0211e934 - readable. matched: src/ov003/FUN_overlay_3__0211e934.c
/* Handle confirm, cancel, and up/down cursor selection for the NetConn prompt menu. */
#include "psz_ov003.h"

void NetConn_HandleMenuInput(NetConnContext *ctx)
{
    if (Pad_IsRepeatPressed(NETCONN_BTN_B))
        NetConn_SetState(ctx, NETCONN_STATE_EXIT);
    else if (Pad_IsRepeatPressed(NETCONN_BTN_A)) {
        if (ctx->selection == 0)
            NetConn_SetState(ctx, NETCONN_STATE_START_CONNECT);
        else
            NetConn_SetState(ctx, NETCONN_STATE_EXIT);
    } else {
        if (Pad_IsRepeatPressed(NETCONN_BTN_UP)) {
            if (ctx->selection)
                StageAudio_PlayCue(0, NETCONN_SE_CURSOR, 0, 0, -1);
            ctx->selection = 0;
        }
        if (Pad_IsRepeatPressed(NETCONN_BTN_DOWN)) {
            if (ctx->selection != 1)
                StageAudio_PlayCue(0, NETCONN_SE_CURSOR, 0, 0, -1);
            ctx->selection = 1;
        }
    }
}
