// FUN_overlay_18__02120ba8 - readable. matched: src/ov018/FUN_overlay_18__02120ba8.c
/* Relocate the loaded animation archive, initialize 64 quad headers, and bind the initial scene. */
#define OV_SELF_02120BA8
#include "psz_ov018.h"

void WirelessMenu_AnimBindArchive(unsigned int *player)
{
    WirelessMenu_AnimRelocateArchive(player, OV_VPTR(player[226]));
    WirelessMenu_AnimInitQuadCmds(player, player + 232, 64);
    WirelessMenu_AnimCopySceneCmds(player, player + 232,
                                   OV_VPTR_AT(OV_OFF_PTR(OV_VPTR(player[226]), player[228] * 4), 4));
    player[227] = OV_U32_AT(OV_OFF_PTR(OV_VPTR(player[226]), player[228] * 4), 4);
}
