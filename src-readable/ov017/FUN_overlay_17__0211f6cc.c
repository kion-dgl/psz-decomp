// FUN_overlay_17__0211f6cc - readable. matched: src/ov017/FUN_overlay_17__0211f6cc.c
/* Evaluate every part hierarchy in a DSCSE scene at track_idx and frame_fx into the GX command buffer. */
#define OV_SELF_0211F6CC
#include "psz_ov017.h"

void *StorySprite_EvalScene(
    unsigned int *sprite,
    void *quad_buf,
    unsigned int *scene_desc,
    unsigned int track_idx,
    int frame_fx)
{
    unsigned int **part_iter = OV_PTR(unsigned int **, scene_desc[2]);
    unsigned int **part_end = part_iter + OV17_U16_DEREF(scene_desc);
    unsigned int *track_ptr;

    sprite[0x2ba4 / 4] = 0;
    track_ptr = OV17_U32PTR(scene_desc[3]) + scene_desc[1] * track_idx;
    do {
        quad_buf = StorySprite_EvalNodeTree(sprite, quad_buf, OV_VPTR((*part_iter)[1]), &track_ptr, frame_fx, -1, 0);
        part_iter++;
    } while (part_iter < part_end);
    return quad_buf;
}
