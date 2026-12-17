// FUN_overlay_17__0211e998 - readable. matched: src/ov017/FUN_overlay_17__0211e998.c
/* Set the packed RGBA8888 tint color of a specific node within a StorySprite part hierarchy. */
#define OV_SELF_0211E998
#include "psz_ov017.h"

void StorySprite_SetNodeColor(void *sprite, int part_idx, int node_ord, int rgba_color)
{
    int *target_node = OV17_S32PTR(StorySprite_FindNode(sprite, part_idx, node_ord));

    if (target_node)
        target_node[9] = rgba_color;
}
