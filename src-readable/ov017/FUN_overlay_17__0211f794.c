// FUN_overlay_17__0211f794 - readable. matched: src/ov017/FUN_overlay_17__0211f794.c
/* Recursively fix up relative child and sibling offsets inside a DSCSE node tree to absolute pointers. */
#define OV_SELF_0211F794
#include "psz_ov017.h"

void StorySprite_RelocNodeTree(void *sprite, unsigned int *cur_node)
{
    do {
        cur_node[0] = cur_node[0] ? OV_U32(cur_node) + cur_node[0] : 0;
        cur_node[1] = cur_node[1] ? OV_U32(cur_node) + cur_node[1] : 0;
        if (cur_node[0])
            StorySprite_RelocNodeTree(sprite, OV17_U32PTR(cur_node[0]));
        cur_node = OV17_U32PTR(cur_node[1]);
    } while (cur_node);
}
