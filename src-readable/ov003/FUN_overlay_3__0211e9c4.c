// FUN_overlay_3__0211e9c4 - readable. matched: src/ov003/FUN_overlay_3__0211e9c4.c
/* Advance connection setup from start to wait, polling availability and cycling the 5-frame busy animation. */
#include "psz_ov003.h"

void NetConn_UpdateConnectProgress(NetConnContext *ctx)
{
    if (ctx->state == NETCONN_STATE_START_CONNECT) {
        ctx->state = NETCONN_STATE_WAIT_CONNECT;
        FaBoot_SetInitialMode();
        return;
    }
    if (ctx->state == NETCONN_STATE_WAIT_CONNECT) {
        if (SaveCardMgr_IsAvailable() == 1)
            NetConn_SetState(ctx, NETCONN_STATE_RESULT_CONFIRM);
        ctx->anim_tick++;
        if (ctx->anim_tick / 7 >= 5)
            ctx->anim_tick = 0;
    }
}
