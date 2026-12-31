// FUN_overlay_3__0211ea3c - readable. matched: src/ov003/FUN_overlay_3__0211ea3c.c
/* Submit the primary prompt window sprite and selection cursor sprite to the sub HUD when loaded. */
#include "psz_ov003.h"

void NetConn_DrawPromptCursorPrimary(NetConnContext *ctx)
{
    NetConnSpriteCmd cmd;
    int coord;
    unsigned int scaled;

    if (ctx->sprite_handles[0] != -1) {
        vec16_zero(&cmd);
        cmd.header[0] = 0;
        cmd.pos[0] = SoftFloat_ToInt(SoftFloat_Mul(NETCONN_FLOAT_HALF, SoftFloat_FromInt(0x70000)));
        cmd.pos[1] = SoftFloat_ToInt(SoftFloat_Mul(NETCONN_FLOAT_HALF, SoftFloat_FromInt(0x133000)));
        SubHudSprite_Submit(&cmd, 0);
        cmd.header[0] = 3;
        coord = g_NetConn_CursorPosX[ctx->selection];
        if (coord > 0)
            scaled = SoftFloat_Mul(NETCONN_FLOAT_HALF, SoftFloat_FromInt(OV_S32(OV_U32(coord) << 12)));
        else
            scaled = SoftFloat_Div(SoftFloat_FromInt(OV_S32(OV_U32(coord) << 12)), NETCONN_FLOAT_HALF);
        cmd.pos[0] = SoftFloat_ToInt(scaled);
        coord = g_NetConn_CursorPosY[ctx->selection];
        if (coord > 0)
            scaled = SoftFloat_Mul(NETCONN_FLOAT_HALF, SoftFloat_FromInt(OV_S32(OV_U32(coord) << 12)));
        else
            scaled = SoftFloat_Div(SoftFloat_FromInt(OV_S32(OV_U32(coord) << 12)), NETCONN_FLOAT_HALF);
        cmd.pos[1] = SoftFloat_ToInt(scaled);
        SubHudSprite_Submit(&cmd, 0);
    }
}
