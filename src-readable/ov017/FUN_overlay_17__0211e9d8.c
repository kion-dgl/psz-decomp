// FUN_overlay_17__0211e9d8 - readable. matched: src/ov017/FUN_overlay_17__0211e9d8.c
/* Depth-first search across a node subtree and sibling chain, decrementing the ordinal counter. */
#define OV_SELF_0211E9D8
#include "psz_ov017.h"

StorySpriteNodeLink *StorySprite_FindNodeRecursive(
    void *sprite,
    StorySpriteNodeLink *cur_node,
    int *remaining_ord)
{
    do {
        StorySpriteNodeLink *found;

        --*remaining_ord;
        if (*remaining_ord < 0)
            return cur_node;
        if (cur_node->child) {
            found = OV_PTR(StorySpriteNodeLink *, StorySprite_FindNodeRecursive(sprite, cur_node->child, remaining_ord));
            if (found)
                return found;
        }
        cur_node = cur_node->next;
    } while (cur_node);
    return 0;
}
