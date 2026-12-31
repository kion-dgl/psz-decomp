// FUN_overlay_17__0211e8c4 - readable. matched: src/ov017/FUN_overlay_17__0211e8c4.c
/* Release a temporary asset file buffer allocated during sprite loading and null its pointer. */
#define OV_SELF_0211E8C4
#include "psz_ov017.h"

void StorySprite_FreeAssetFile(void *sprite, void **buf_slot)
{
    if (buf_slot && *buf_slot) {
        psz_delete_array(*buf_slot);
        *buf_slot = 0;
    }
}
