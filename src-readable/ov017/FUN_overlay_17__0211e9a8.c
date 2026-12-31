// FUN_overlay_17__0211e9a8 - readable. matched: src/ov017/FUN_overlay_17__0211e9a8.c
/* Locate the node_ord-th depth-first node under part_idx in the active StorySprite scene. */
#define OV_SELF_0211E9A8
#include "psz_ov017.h"

void *StorySprite_FindNode(int *sprite, int part_idx, int node_ord)
{
    int *scene_hdr = OV17_S32PTR(sprite[0x38c / 4]);
    int *part_rec;
    int part_count = OV17_U16_DEREF(scene_hdr);

    if (part_idx < 0 || part_idx >= part_count)
        return 0;
    part_rec = OV_PTR(int **, scene_hdr[2])[part_idx];
    return StorySprite_FindNodeRecursive(sprite, OV_VPTR(part_rec[1]), &node_ord);
}
