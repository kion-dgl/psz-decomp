// FUN_overlay_11__02120f78 - readable. matched: src/ov011/FUN_overlay_11__02120f78.c
/* Configure the 3D GX orthographic projection matrix and reset the player's 2D matrix stack. */
#define OV_SELF_02120F78
#include "psz_ov011.h"

void CharCreate_AnimBeginRender(char *player)
{
    OvVu32 *gx_regs = OV011_REG_GX_MTX_MODE;
    gx_regs[0] = 0;
    gx_regs[1] = 0;
    G3_LoadMtx44(g_CharCreate_AnimOrthoMtx44);
    gx_regs[0] = 1;
    gx_regs[5] = 0;
    gx_regs[33] = 0;
    OV011_SLOT_VPTR_VOL(player, 0x384) = player + 4;
    CharCreate_AnimInitMatrix(player, OV011_SLOT_VPTR_VOL(player, 0x384));
}
