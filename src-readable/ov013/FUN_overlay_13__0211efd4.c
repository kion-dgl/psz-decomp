// FUN_overlay_13__0211efd4 - readable. matched: src/ov013/FUN_overlay_13__0211efd4.c
/* Clear the specified main-engine background layer enable bits in DISPCNT. */
#define OV_SELF_0211efd4
#include "psz_ov013.h"

void MpLobby_DisableMainBgLayers(unsigned int layer_mask)
{
    OvVu32 *dispcnt = OV_REG_DISPCNT_MAIN_PTR;
    unsigned int active_layers = (*dispcnt & 0x1f00u) >> 8;

    *dispcnt = (*dispcnt & 0xffffe0ffu) | ((~layer_mask & active_layers) << 8);
}
