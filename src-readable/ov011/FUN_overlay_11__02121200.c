// FUN_overlay_11__02121200 - readable. matched: src/ov011/FUN_overlay_11__02121200.c
/* Evaluate the current animation clip and DMA its GX display-list commands to the geometry FIFO. */
#define OV_SELF_02121200
#include "psz_ov011.h"

void CharCreate_AnimRender(char *player)
{
    unsigned int prev_irq;
    unsigned long long start_tick;
    unsigned long long elapsed_ticks;

    if (OV_U32_AT(player, 0x2be0) != g_CharCreate_AnimRenderState[1])
        return;
    NNS_G3dGeFlushBuffer();
    CharCreate_AnimBeginRender(player);
    prev_irq = OS_SetIrqMask(2048);
    start_tick = OS_GetTick();
    CharCreate_AnimEvalClip(player, OV_OFF_PTR(player, 0x3a0), OV_VPTR_AT(player, 0x38c),
                            OV_U32_AT(player, 0x394), OV_S32_AT(player, 0x398));
    DC_FlushAll();
    MI_SendGXCommand(*g_CharCreate_GxDmaChannel, OV_OFF_PTR(player, 0x3a0),
                     160u * OV_PTR(unsigned int *, OV_VPTR_AT(player, 0x38c))[1]);
    elapsed_ticks = OS_GetTick() - start_tick;
    OS_SetIrqMask(prev_irq);
    OV_U32_AT(player, 0x39c) = OV_U32((elapsed_ticks * 64000ULL) / 33514ULL);
    *OV011_REG_GX_MTX_MODE = 0;
    OV011_REG_GX_MTX_MODE[2] = 1;
}
