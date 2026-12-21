// FUN_overlay_17__0211e6a8 - readable. matched: src/ov017/FUN_overlay_17__0211e6a8.c
/* Allocate a StorySprite, load its DSCSE/texture/palette assets, and register it in the pool. */
#define OV_SELF_0211E6A8
#include "psz_ov017.h"

unsigned int StorySpritePool_LoadEntry(
    unsigned int tex_vram,
    unsigned int pltt_vram,
    const void *dscse_path,
    const void *tex_path,
    const void *pltt_path,
    unsigned int render_layer)
{
    char *sprite = OV_CPTR(psz_new(0x2be8));
    int asset_size;
    void *asset_buf;
    int dscse_size;
    unsigned int slot_idx = 0;

    if (sprite)
        sprite = OV_CPTR(StorySprite_Ctor(sprite));
    asset_size = 0;
    asset_buf = 0;
    dscse_size = 0;
    OV17_VPTR_OFF(sprite, 0x2be4) = File_LoadSync(dscse_path, &dscse_size, 32);
    asset_size = dscse_size;
    StorySprite_SetDscseData(sprite, OV17_VPTR_OFF(sprite, 0x2be4));
    if (tex_path) {
        StorySprite_LoadAssetFile(sprite, tex_path, &asset_buf, &asset_size);
        StorySprite_UploadTexture(sprite, asset_buf, asset_size, tex_vram, 0);
        StorySprite_FreeAssetFile(sprite, &asset_buf);
    } else
        OV17_U32_OFF(sprite, 0x2bd8) = tex_vram;
    if (pltt_path) {
        StorySprite_LoadAssetFile(sprite, pltt_path, &asset_buf, &asset_size);
        StorySprite_UploadPalette(sprite, asset_buf, asset_size, pltt_vram, 1);
        StorySprite_FreeAssetFile(sprite, &asset_buf);
    } else
        OV17_U32_OFF(sprite, 0x2bdc) = pltt_vram;
    StorySprite_FinalizeLoad(sprite);
    for (slot_idx = 0; slot_idx < 32; slot_idx++) {
        if (!g_StorySprite_SlotTable[slot_idx]) {
            g_StorySprite_SlotTable[slot_idx] = sprite;
            break;
        }
    }
    OV17_U32_OFF(sprite, 0x2be0) = render_layer;
    return slot_idx;
}
