// FUN_overlay_18__02120720 - readable. matched: src/ov018/FUN_overlay_18__02120720.c
/* Evaluate all layer node trees in a scene for the active clip and frame time. */
#define OV_SELF_02120720
#include "psz_ov018.h"

void *WirelessMenu_AnimEvalScene(unsigned int *player, void *out_cmd, unsigned int *scene_desc,
                                 unsigned int clip_idx, int frame_fx)
{
    unsigned int **layer_iter = OV_PTR(unsigned int **, scene_desc[2]);
    unsigned int **layer_end = layer_iter + *OV_PTR(unsigned short *, scene_desc);
    unsigned int *track_cursor;
    player[2793] = 0;
    track_cursor = OV_PTR(unsigned int *, scene_desc[3]) + scene_desc[1] * clip_idx;
    do {
        out_cmd = WirelessMenu_AnimEvalNodeTree(player, out_cmd, OV_VPTR((*layer_iter)[1]),
                                                &track_cursor, frame_fx, ~0u, 0);
        layer_iter++;
    } while (layer_iter < layer_end);
    return out_cmd;
}
