// FUN_overlay_17__0211f958 - readable. matched: src/ov017/FUN_overlay_17__0211f958.c
/* Invoke the VRAM bank begin-load callback for the specified transfer kind. */
#define OV_SELF_0211F958
#include "psz_ov017.h"

void StorySprite_BeginVramTransfer(void *sprite, int transfer_kind)
{
    StoryVramToggleFn begin_fn = OV17_VRAM_BEGIN_FN(transfer_kind);

    if (begin_fn)
        begin_fn();
}
