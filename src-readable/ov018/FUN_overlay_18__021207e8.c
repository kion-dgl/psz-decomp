// FUN_overlay_18__021207e8 - readable. matched: src/ov018/FUN_overlay_18__021207e8.c
/* Fix up relative child and sibling offsets inside an animation node tree in place. */
#define OV_SELF_021207E8
#include "psz_ov018.h"

void WirelessMenu_AnimRelocateNodeTree(void *player, unsigned int *node_words)
{
    do {
        node_words[0] = node_words[0] ? OV_U32(node_words) + node_words[0] : 0;
        node_words[1] = node_words[1] ? OV_U32(node_words) + node_words[1] : 0;
        if (node_words[0])
            WirelessMenu_AnimRelocateNodeTree(player, OV_PTR(unsigned int *, node_words[0]));
        node_words = OV_PTR(unsigned int *, node_words[1]);
    } while (node_words);
}
