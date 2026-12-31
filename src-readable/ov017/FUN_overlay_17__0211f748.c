// FUN_overlay_17__0211f748 - readable. matched: src/ov017/FUN_overlay_17__0211f748.c
/* Copy all part quad payloads of a DSCSE scene into consecutive GX command packets. */
#define OV_SELF_0211F748
#include "psz_ov017.h"

char *StorySprite_BuildSceneQuads(void *sprite, char *dst_pkt, unsigned int *scene_desc)
{
    void **part_iter = OV_PTR(void **, scene_desc[2]);
    void **part_end = part_iter + OV17_U16_DEREF(scene_desc);

    do {
        dst_pkt = StorySprite_CopyQuadList(sprite, dst_pkt, *part_iter);
        ++part_iter;
    } while (part_iter < part_end);
    return dst_pkt;
}
