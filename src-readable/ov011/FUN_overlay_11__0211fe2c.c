// FUN_overlay_11__0211fe2c - readable. matched: src/ov011/FUN_overlay_11__0211fe2c.c
/* Allocate and construct a 2D-in-3D animation player, upload texture/palette VRAM, and register its slot. */
#define OV_SELF_0211FE2C
#include "psz_ov011.h"

unsigned int CharCreate_AnimCreate(unsigned int tex_offset, unsigned int pltt_offset,
                                   void *anim_path, void *tex_path, void *pltt_path,
                                   unsigned int render_pass)
{
    char *player = OV_CPTR(psz_new(0x2be8));
    unsigned int file_len;
    void *tmp_buf;
    unsigned int loaded_size, slot_idx;

    if (player)
        player = OV_CPTR(CharCreate_AnimPlayerCtor(player));
    file_len = 0;
    tmp_buf = 0;
    loaded_size = 0;
    OV_VPTR_AT(player, 0x2be4) = File_LoadSync(anim_path, &loaded_size, 32);
    file_len = loaded_size;
    OV_VPTR_AT(player, 904) = OV_VPTR_AT(player, 0x2be4);
    if (tex_path) {
        CharCreate_AnimLoadFile(player, tex_path, &tmp_buf, &file_len);
        CharCreate_AnimUploadTex(player, tmp_buf, file_len, tex_offset, 0);
        CharCreate_AnimFreeFile(player, &tmp_buf);
    } else
        OV_U32_AT(player, 0x2bd8) = tex_offset;
    if (pltt_path) {
        CharCreate_AnimLoadFile(player, pltt_path, &tmp_buf, &file_len);
        CharCreate_AnimUploadPltt(player, tmp_buf, file_len, pltt_offset, 1);
        CharCreate_AnimFreeFile(player, &tmp_buf);
    } else
        OV_U32_AT(player, 0x2bdc) = pltt_offset;
    CharCreate_AnimBindArchive(player);
    for (slot_idx = 0; slot_idx < CHARCREATE_ANIM_SLOT_COUNT; slot_idx++) {
        if (!g_CharCreate_AnimSlots[slot_idx]) {
            g_CharCreate_AnimSlots[slot_idx] = player;
            break;
        }
    }
    OV_U32_AT(player, 0x2be0) = render_pass;
    return slot_idx;
}
