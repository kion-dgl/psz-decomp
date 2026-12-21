// FUN_overlay_3__0211e684 - readable. matched: src/ov003/FUN_overlay_3__0211e684.c
/* Construct the NetConn setup context, initialize its BG layers and sprite handles, and reset menu state. */
#define OV_SELF_0211E684
#include "psz_ov003.h"

NetConnContext *NetConn_Ctor(NetConnContext *ctx)
{
    int slot_idx;

    ctx->update_cb = g_StaticZeroPair64;
    ctx->draw_cb = g_StaticZeroPair64;
    ctx->state = NETCONN_STATE_PROMPT_PRIMARY;
    crt_construct_array(ctx->bg_layers, 2, 4, G2dBgLayer_Ctor, UiV6_TouchMenuBaseDtor);
    FbMem_ZeroBytes(ctx->sprite_handles, 8);
    ctx->selection = 1;
    ctx->text_box = 0;
    ctx->msg_archive_id = -1;
    ctx->anim_tick = 0;
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        ctx->sprite_handles[slot_idx] = -1;
    return ctx;
}
