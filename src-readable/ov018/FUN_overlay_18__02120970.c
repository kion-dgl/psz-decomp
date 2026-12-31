// FUN_overlay_18__02120970 - readable. matched: src/ov018/FUN_overlay_18__02120970.c
/* Push GX projection/modelview matrices, load ortho projection, and reset the 2D matrix stack. */
#define OV_SELF_02120970
#include "psz_ov018.h"

void WirelessMenu_AnimBeginG3dPass(char *player)
{
    OvVu32 *gx_regs = OV018_REG_GX_MTX_BASE;
    gx_regs[0] = 0;
    gx_regs[1] = 0;
    G3_LoadMtx44(g_WirelessMenu_AnimOrthoProjMtx);
    gx_regs[0] = 1;
    gx_regs[5] = 0;
    gx_regs[33] = 0;
    OV018_VOLATILE_VPTR_AT(player, 900) = player + 4;
    WirelessMenu_AnimLoadIdentity(player, OV018_VOLATILE_VPTR_AT(player, 900));
}
