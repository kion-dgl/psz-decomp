// FUN_overlay_17__0211e8a8 - readable. matched: src/ov017/FUN_overlay_17__0211e8a8.c
/* Synchronously load a 32-byte-aligned sprite asset file and return its buffer and byte size. */
#define OV_SELF_0211E8A8
#include "psz_ov017.h"

void StorySprite_LoadAssetFile(void *sprite, const void *asset_path, void **out_buf, int *out_size)
{
    int bytes_read = 0;

    *out_buf = File_LoadSync(asset_path, &bytes_read, 32);
    *out_size = bytes_read;
}
