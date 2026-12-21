// FUN_overlay_17__0211e95c - readable. matched: src/ov017/FUN_overlay_17__0211e95c.c
/* Toggle visibility bit 0x8000 on a specific node within a StorySprite part hierarchy. */
#define OV_SELF_0211E95C
#include "psz_ov017.h"

void StorySprite_SetNodeHidden(void *sprite, int part_idx, int node_ord, int hidden)
{
    int *target_node = OV17_S32PTR(StorySprite_FindNode(sprite, part_idx, node_ord));

    if (target_node) {
        if (!hidden)
            target_node[10] &= ~0x8000;
        else
            target_node[10] |= 0x8000;
    }
}
