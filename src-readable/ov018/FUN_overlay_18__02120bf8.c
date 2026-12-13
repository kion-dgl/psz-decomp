// FUN_overlay_18__02120bf8 - readable. matched: src/ov018/FUN_overlay_18__02120bf8.c
/* Evaluate the active animation scene and submit its GX quad commands via FIFO DMA. */
#define OV_SELF_02120BF8
#include "psz_ov018.h"

void WirelessMenu_AnimRender(char *player)
{
    unsigned int prev_irq;
    ov_u64 start_tick, elapsed_ticks;
    if (OV_U32_AT(player, 11232) != g_WirelessMenu_AnimRenderState[1])
        return;
    NNS_G3dGeFlushBuffer();
    WirelessMenu_AnimBeginG3dPass(player);
    prev_irq = OS_SetIrqMask(2048);
    start_tick = OS_GetTick();
    WirelessMenu_AnimEvalScene(player, player + 928, OV_VPTR_AT(player, 908),
                               OV_U32_AT(player, 916), OV_S32_AT(player, 920));
    DC_FlushAll();
    MI_SendGXCommand(*g_WirelessMenu_GxDmaChannel, player + 928,
                     160 * OV_PTR(unsigned int *, OV_VPTR_AT(player, 908))[1]);
    elapsed_ticks = OS_GetTick() - start_tick;
    OS_SetIrqMask(prev_irq);
    OV_U32_AT(player, 924) = OV_U32((elapsed_ticks * 64000ull) / 33514ull);
    OV018_REG_GX_MTX_RAW[0] = 0;
    OV018_REG_GX_MTX_RAW[2] = 1;
}
