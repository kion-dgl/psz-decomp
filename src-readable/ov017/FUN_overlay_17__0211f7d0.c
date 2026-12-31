// FUN_overlay_17__0211f7d0 - readable. matched: src/ov017/FUN_overlay_17__0211f7d0.c
/* Relocate a DSCSE part group's node tree and patch each quad's texture and palette VRAM offsets. */
#define OV_SELF_0211F7D0
#include "psz_ov017.h"

void StorySprite_RelocPartTable(unsigned char *sprite, StoryDscsePartGroup *part_group)
{
    StoryDscsePartQuad *quad_iter;
    StoryDscsePartQuad *quad_end;

    part_group->node_tree_off = OV_CPTR(part_group) + OV_S32(part_group->node_tree_off);
    part_group->quad_list_off = OV_CPTR(part_group) + OV_S32(part_group->quad_list_off);
    StorySprite_RelocNodeTree(sprite, part_group->node_tree_off);
    quad_iter = OV_PTR(StoryDscsePartQuad *, part_group->quad_list_off);
    quad_end = quad_iter + part_group->quad_count;
    do {
        unsigned int tex_param = quad_iter->tex_image_param;
        unsigned int tex_offset = OV_U16(tex_param) + OV_U16(OV_U32_AT(sprite, 0x2bd8) >> 3);
        unsigned int tex_fmt;
        unsigned int pltt_offset;

        tex_param &= 0xffff0000;
        tex_param |= OV_U16(tex_offset);
        quad_iter->tex_image_param = tex_param;
        tex_fmt = (tex_param & 0x1c000000) >> 26;
        tex_fmt = OV17_VOLATILE_U32_BARRIER(tex_fmt);
        pltt_offset = quad_iter->pltt_base & 0x1fff;
        pltt_offset += OV_U32_AT(sprite, 0x2bdc) >> (4 - (tex_fmt == 2));
        quad_iter->pltt_base = (quad_iter->pltt_base & 0xffffe000) | (pltt_offset & 0x1fff);
        quad_iter++;
    } while (quad_iter < quad_end);
}
