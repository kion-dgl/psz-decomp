// FUN_overlay_17__0211f980 - readable. matched: src/ov017/FUN_overlay_17__0211f980.c
/* Dispatch the GX VRAM DMA load routine for a transfer descriptor if its source is non-null. */
#define OV_SELF_0211F980
#include "psz_ov017.h"

void StorySprite_DispatchVramLoad(void *sprite, unsigned int *xfer_words)
{
    if (xfer_words[2])
        OV17_VRAM_LOAD_FN(xfer_words[0])(OV_CVPTR(xfer_words[2]), xfer_words[1], xfer_words[3]);
}
