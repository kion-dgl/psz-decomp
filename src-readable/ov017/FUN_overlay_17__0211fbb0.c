// FUN_overlay_17__0211fbb0 - readable. matched: src/ov017/FUN_overlay_17__0211fbb0.c
/* Evaluate and DMA-submit a StorySprite's GX quad list when its layer matches, recording elapsed time. */
#define OV_SELF_0211FBB0
#include "psz_ov017.h"

void StorySprite_Render(char *sprite)
{
    unsigned int prev_irq;
    unsigned long long start_tick;
    unsigned long long elapsed_ticks;

    if (OV_U32_AT(sprite, 0x2be0) != StorySpritePool_GetRenderLayer())
        return;
    NNS_G3dGeFlushBuffer();
    StorySprite_SetupOrthoGx(sprite);
    prev_irq = OS_SetIrqMask(2048);
    start_tick = OS_GetTick();
    StorySprite_EvalScene(sprite, OV_OFF_PTR(sprite, 0x3a0), OV_VPTR_AT(sprite, 0x38c), OV_U32_AT(sprite, 0x394), OV_S32_AT(sprite, 0x398));
    DC_FlushAll();
    MI_SendGXCommand(OV17_U32_DEREF(g_StoryEvent_GxDefaultDmaNo), OV_OFF_PTR(sprite, 0x3a0), 160 * OV17_U32PTR(OV_VPTR_AT(sprite, 0x38c))[1]);
    elapsed_ticks = OS_GetTick() - start_tick;
    OS_SetIrqMask(prev_irq);
    OV_U32_AT(sprite, 0x39c) = OV_U32((elapsed_ticks * 64000ULL) / 33514ULL);
    OV17_GX_CMD_WORDS[0] = 0;
    OV17_GX_CMD_WORDS[2] = 1;
}
