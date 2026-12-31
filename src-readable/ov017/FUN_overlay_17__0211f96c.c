// FUN_overlay_17__0211f96c - readable. matched: src/ov017/FUN_overlay_17__0211f96c.c
/* Invoke the VRAM bank end-load callback for the specified transfer kind. */
#define OV_SELF_0211F96C
#include "psz_ov017.h"

void StorySprite_EndVramTransfer(void *sprite, int transfer_kind)
{
    StoryVramToggleFn end_fn = OV17_VRAM_END_FN(transfer_kind);

    if (end_fn)
        end_fn();
}
