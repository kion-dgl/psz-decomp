// FUN_overlay_11__02120e2c - readable. matched: src/ov011/FUN_overlay_11__02120e2c.c
/* Relocate an animation part's node tree and patch its quad texture and palette VRAM offsets. */
#define OV_SELF_02120E2C
#include "psz_ov011.h"

#pragma opt_propagation off
void CharCreate_AnimFixupPart(char *player, CharCreateAnimPart *part)
{
    unsigned int *quad_cmd;
    unsigned int *quad_end;

    part->root_node = OV_CPTR(part) + OV_U32(part->root_node);
    part->quad_cmds = OV_CPTR(part) + OV_U32(part->quad_cmds);
    CharCreate_AnimFixupNodeTree(player, part->root_node);
    quad_cmd = OV_PTR(unsigned int *, part->quad_cmds);
    quad_end = OV_PTR(unsigned int *, OV_CPTR(quad_cmd) + part->quad_count * 108);
    do {
        unsigned int tex_addr = (quad_cmd[0] & 0xffffu) + ((OV011_ANIM_TEX_VRAM(player) >> 3) & 0xffffu);
        unsigned int tex_fmt, pltt_addr;
        quad_cmd[0] = (quad_cmd[0] & 0xffff0000u) | (tex_addr & 0xffffu);
        tex_fmt = (quad_cmd[0] & 0x1c000000u) >> 26;
        pltt_addr = quad_cmd[1] & 0x1fffu;
        pltt_addr += OV011_ANIM_PLTT_VRAM(player) >> (4 - (tex_fmt == 2));
        quad_cmd[1] = (quad_cmd[1] & 0xffffe000u) | (pltt_addr & 0x1fffu);
        quad_cmd = OV_PTR(unsigned int *, OV_CPTR(quad_cmd) + 108);
    } while (quad_cmd < quad_end);
}
