// FUN_overlay_11__02120d28 - readable. matched: src/ov011/FUN_overlay_11__02120d28.c
/* Evaluate all parts of an animation clip for a given track set and fixed-point frame time. */
#define OV_SELF_02120D28
#include "psz_ov011.h"

unsigned char *CharCreate_AnimEvalClip(unsigned char *player, unsigned char *cmd_out,
                                       CharCreateAnimClip *clip, int track_idx, int frame_fx)
{
    void **part_it = clip->parts;
    void **part_end = part_it + clip->part_count;
    void **track_cursor;

    OV_S32_AT(player, 11172) = 0;
    track_cursor = clip->tracks + clip->track_stride * track_idx;
    do {
        cmd_out = CharCreate_AnimEvalNode(player, cmd_out, OV_PTR(void **, *part_it)[1],
                                          &track_cursor, frame_fx, ~0u, 0);
        part_it++;
    } while (part_it < part_end);
    return cmd_out;
}
