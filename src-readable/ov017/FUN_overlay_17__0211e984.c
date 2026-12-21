// FUN_overlay_17__0211e984 - readable. matched: src/ov017/FUN_overlay_17__0211e984.c
/* Set the X/Y translation offset of a specific node within a StorySprite part hierarchy. */
#define OV_SELF_0211E984
#include "psz_ov017.h"

void StorySprite_SetNodePos(void *sprite, int part_idx, int node_ord, int pos_x, int pos_y)
{
    int *target_node = OV17_S32PTR(StorySprite_FindNode(sprite, part_idx, node_ord));

    if (target_node) {
        target_node[2] = pos_x;
        target_node[3] = pos_y;
    }
}
