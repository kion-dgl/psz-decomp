// FUN_overlay_18__0211f824 - readable. matched: src/ov018/FUN_overlay_18__0211f824.c
/* Allocate a 2D animation player, load archive/texture/palette assets, and register its pool slot. */
#define OV_SELF_0211F824
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimCreate(unsigned int tex_vram_off, unsigned int pltt_vram_off,
                                     const void *archive_path, const void *tex_path,
                                     const void *pltt_path, unsigned int render_layer)
{
    char *player = OV_CPTR(psz_new(0x2be8));
    unsigned int byte_len;
    void *temp_buf;
    unsigned int archive_size;
    unsigned int slot_idx;
    if (player)
        player = OV_CPTR(WirelessMenu_AnimPlayerCtor(player));
    byte_len = 0;
    temp_buf = 0;
    archive_size = 0;
    OV_VPTR_AT(player, 11236) = File_LoadSync(archive_path, &archive_size, 32);
    byte_len = archive_size;
    OV_VPTR_AT(player, 904) = OV_VPTR_AT(player, 11236);
    if (tex_path) {
        WirelessMenu_AnimLoadFile(player, tex_path, &temp_buf, &byte_len);
        WirelessMenu_AnimUploadTexture(player, temp_buf, byte_len, tex_vram_off, 0);
        WirelessMenu_AnimFreeBuffer(player, &temp_buf);
    } else
        OV_U32_AT(player, 11224) = tex_vram_off;
    if (pltt_path) {
        WirelessMenu_AnimLoadFile(player, pltt_path, &temp_buf, &byte_len);
        WirelessMenu_AnimUploadPalette(player, temp_buf, byte_len, pltt_vram_off, 1);
        WirelessMenu_AnimFreeBuffer(player, &temp_buf);
    } else
        OV_U32_AT(player, 11228) = pltt_vram_off;
    WirelessMenu_AnimBindArchive(player);
    for (slot_idx = 0; slot_idx < WIRELESSMENU_ANIM_POOL_COUNT; slot_idx++) {
        if (!g_WirelessMenu_AnimPool.slots[slot_idx]) {
            g_WirelessMenu_AnimPool.slots[slot_idx] = player;
            break;
        }
    }
    OV_U32_AT(player, 11232) = render_layer;
    return slot_idx;
}
