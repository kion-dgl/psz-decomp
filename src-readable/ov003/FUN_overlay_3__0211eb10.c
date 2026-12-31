// FUN_overlay_3__0211eb10 - readable. matched: src/ov003/FUN_overlay_3__0211eb10.c
/* Submit the animated busy-spinner sprite and base icon sprite to the sub HUD when loaded. */
#include "psz_ov003.h"

void NetConn_DrawBusyIndicator(NetConnContext *ctx)
{
    NetConnSpriteCmd cmd;

    if (ctx->sprite_handles[1] != -1) {
        vec16_zero(&cmd);
        cmd.header[0] = OV_U16(ctx->anim_tick / 7 + 10);
        cmd.pos[0] = 0xeb000;
        cmd.pos[1] = 0x16a000;
        SubHudSprite_Submit(&cmd, 1);
        cmd.header[0] = 10;
        cmd.pos[0] = 0xeb000;
        cmd.pos[1] = 0x16a000;
        SubHudSprite_Submit(&cmd, 1);
    }
}
