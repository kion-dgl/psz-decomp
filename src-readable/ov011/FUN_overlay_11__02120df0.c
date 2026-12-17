// FUN_overlay_11__02120df0 - readable. matched: src/ov011/FUN_overlay_11__02120df0.c
/* Recursively relocate child and sibling relative offsets in an animation node tree into pointers. */
#define OV_SELF_02120DF0
#include "psz_ov011.h"

void CharCreate_AnimFixupNodeTree(void *player, unsigned int *node_words)
{
    do {
        node_words[0] = node_words[0] ? OV_U32(node_words) + node_words[0] : 0;
        node_words[1] = node_words[1] ? OV_U32(node_words) + node_words[1] : 0;
        if (node_words[0])
            CharCreate_AnimFixupNodeTree(player, OV_PTR(unsigned int *, node_words[0]));
        node_words = OV_PTR(unsigned int *, node_words[1]);
    } while (node_words);
}
