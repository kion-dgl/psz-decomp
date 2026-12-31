// FUN_overlay_18__02120824 - readable. matched: src/ov018/FUN_overlay_18__02120824.c
/* Relocate a layer's node tree and patch each quad's texture and palette VRAM offsets. */
#define OV_SELF_02120824
#include "psz_ov018.h"

#pragma opt_propagation off

void WirelessMenu_AnimRelocateLayer(WirelessMenuAnimVramState *player, WirelessMenuAnimLayerHeader *layer)
{
    unsigned int *entry_words;
    unsigned int *entry_end;
    layer->tree = OV_CPTR(layer) + OV_U32(layer->tree);
    layer->entries = OV_CPTR(layer) + OV_U32(layer->entries);
    WirelessMenu_AnimRelocateNodeTree(player, layer->tree);
    entry_words = OV_PTR(unsigned int *, layer->entries);
    entry_end = OV_PTR(unsigned int *, OV_CPTR(entry_words) + layer->count * 108);
    do {
        unsigned int tex_addr = (entry_words[0] & 0xffff) + ((player->tex_vram_off >> 3) & 0xffff);
        unsigned int tex_fmt, pltt_addr;
        entry_words[0] = (entry_words[0] & 0xffff0000) | (tex_addr & 0xffff);
        tex_fmt = (entry_words[0] & 0x1c000000) >> 26;
        pltt_addr = entry_words[1] & 0x1fff;
        pltt_addr += player->pltt_vram_off >> (4 - (tex_fmt == 2));
        entry_words[1] = (entry_words[1] & 0xffffe000) | (pltt_addr & 0x1fff);
        entry_words = OV_PTR(unsigned int *, OV_CPTR(entry_words) + 108);
    } while (entry_words < entry_end);
}
