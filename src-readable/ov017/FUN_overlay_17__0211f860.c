// FUN_overlay_17__0211f860 - readable. matched: src/ov017/FUN_overlay_17__0211f860.c
/* Relocate the twelve relative keyframe-channel offsets inside a DSCSE animation track record. */
#define OV_SELF_0211F860
#include "psz_ov017.h"

void StorySprite_RelocAnimTracks(void *sprite, char **track_rec)
{
    track_rec[12] = OV_CPTR(track_rec) + OV_S32(track_rec[12]);
    track_rec[13] = OV_CPTR(track_rec) + OV_S32(track_rec[13]);
    track_rec[14] = OV_CPTR(track_rec) + OV_S32(track_rec[14]);
    track_rec[15] = OV_CPTR(track_rec) + OV_S32(track_rec[15]);
    track_rec[16] = OV_CPTR(track_rec) + OV_S32(track_rec[16]);
    track_rec[17] = OV_CPTR(track_rec) + OV_S32(track_rec[17]);
    track_rec[18] = OV_CPTR(track_rec) + OV_S32(track_rec[18]);
    track_rec[19] = OV_CPTR(track_rec) + OV_S32(track_rec[19]);
    track_rec[20] = OV_CPTR(track_rec) + OV_S32(track_rec[20]);
    track_rec[21] = OV_CPTR(track_rec) + OV_S32(track_rec[21]);
    track_rec[22] = OV_CPTR(track_rec) + OV_S32(track_rec[22]);
    track_rec[23] = OV_CPTR(track_rec) + OV_S32(track_rec[23]);
}
