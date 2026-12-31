// FUN_overlay_17__0211f91c - readable. matched: src/ov017/FUN_overlay_17__0211f91c.c
/* Configure GX orthographic projection and reset the StorySprite 2D matrix stack to identity. */
#define OV_SELF_0211F91C
#include "psz_ov017.h"

void StorySprite_SetupOrthoGx(char *sprite)
{
    OvVu32 *gx_regs = OV17_GX_CMD_REGS;

    gx_regs[0] = 0;
    gx_regs[1] = 0;
    G3_LoadMtx44(g_StorySprite_OrthoProjMtx);
    gx_regs[0] = 1;
    gx_regs[5] = 0;
    gx_regs[33] = 0;
    OV17_VPTR_VOLATILE_AT(sprite, 0x384) = sprite + 4;
    StorySprite_InitIdentityMtx(sprite, OV17_VPTR_VOLATILE_AT(sprite, 0x384));
}
