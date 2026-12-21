// FUN_overlay_17__0211e7bc - readable. matched: src/ov017/FUN_overlay_17__0211e7bc.c
/* Reload texture and/or palette files into an existing StorySprite's VRAM destinations. */
#define OV_SELF_0211E7BC
#include "psz_ov017.h"

void StorySprite_ReloadTexPltt(unsigned int *sprite, const void *tex_path, const void *pltt_path)
{
    int file_size = 0;
    void *file_buf = 0;

    if (tex_path) {
        StorySprite_LoadAssetFile(sprite, tex_path, &file_buf, &file_size);
        StorySprite_UploadTexture(sprite, file_buf, file_size, sprite[0x2bb4 / 4], 0);
        StorySprite_FreeAssetFile(sprite, &file_buf);
    }
    if (pltt_path) {
        StorySprite_LoadAssetFile(sprite, pltt_path, &file_buf, &file_size);
        StorySprite_UploadPalette(sprite, file_buf, file_size, sprite[0x2bc8 / 4], 1);
        StorySprite_FreeAssetFile(sprite, &file_buf);
    }
}
