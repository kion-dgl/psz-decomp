// FUN_overlay_3__0211ec3c - readable. matched: src/ov003/FUN_overlay_3__0211ec3c.c
/* Transition the NetConn UI state, bind its update/draw callbacks, refresh text or fade, and play feedback. */
#define OV_SELF_0211EC3C
#include "psz_ov003.h"

void NetConn_SetState(NetConnContext *ctx, unsigned int next_state)
{
    int is_cancel;

    ctx->state = next_state;
    TextBoxCanvas_ClearSurface(ctx->text_box, 0);
    switch (next_state) {
    case NETCONN_STATE_PROMPT_PRIMARY:
        ctx->selection = 1;
        ctx->draw_cb = g_NetConn_StateCallbacks[0];
        ctx->update_cb = g_NetConn_StateCallbacks[1];
        NetConn_DrawPromptText(ctx, 0);
        break;
    case NETCONN_STATE_PROMPT_ALT:
        ctx->selection = 1;
        ctx->draw_cb = g_NetConn_StateCallbacks[4];
        ctx->update_cb = g_NetConn_StateCallbacks[7];
        NetConn_DrawPromptText(ctx, 1);
        break;
    case NETCONN_STATE_START_CONNECT:
        ctx->anim_tick = 0;
        ctx->draw_cb = g_NetConn_StateCallbacks[3];
        ctx->update_cb = g_NetConn_StateCallbacks[5];
        NetConn_DrawPromptText(ctx, 2);
        break;
    case NETCONN_STATE_RESULT_CONFIRM:
        ctx->selection = 2;
        ctx->draw_cb = g_NetConn_StateCallbacks[2];
        ctx->update_cb = g_NetConn_StateCallbacks[6];
        NetConn_DrawPromptText(ctx, 3);
        break;
    case NETCONN_STATE_EXIT:
        ScreenFade_Start(0, 2, 2);
        break;
    default:
        ctx->state = NETCONN_STATE_EXIT;
        ScreenFade_Start(0, 2, 2);
        break;
    }
    if (ctx->state != NETCONN_STATE_EXIT)
        StageAudio_PlayCue(0, NETCONN_SE_CONFIRM, 0, 0, -1);
    else {
        is_cancel = ctx->selection == 1;
        is_cancel |= Pad_IsRepeatPressed(NETCONN_BTN_B) == 1;
        if (is_cancel == 1)
            StageAudio_PlayCue(0, NETCONN_SE_CANCEL, 0, 0, -1);
        else
            StageAudio_PlayCue(0, NETCONN_SE_CONFIRM, 0, 0, -1);
    }
}
