// FUN_overlay_11__02120ebc - readable. matched: src/ov011/FUN_overlay_11__02120ebc.c
/* Relocate all 12 keyframe array offsets inside an animation track block into pointers. */
#define OV_SELF_02120EBC
#include "psz_ov011.h"

void CharCreate_AnimFixupTrack(void *player_unused, char **track_words)
{
    track_words[12] = OV_CPTR(track_words) + OV_S32(track_words[12]);
    track_words[13] = OV_CPTR(track_words) + OV_S32(track_words[13]);
    track_words[14] = OV_CPTR(track_words) + OV_S32(track_words[14]);
    track_words[15] = OV_CPTR(track_words) + OV_S32(track_words[15]);
    track_words[16] = OV_CPTR(track_words) + OV_S32(track_words[16]);
    track_words[17] = OV_CPTR(track_words) + OV_S32(track_words[17]);
    track_words[18] = OV_CPTR(track_words) + OV_S32(track_words[18]);
    track_words[19] = OV_CPTR(track_words) + OV_S32(track_words[19]);
    track_words[20] = OV_CPTR(track_words) + OV_S32(track_words[20]);
    track_words[21] = OV_CPTR(track_words) + OV_S32(track_words[21]);
    track_words[22] = OV_CPTR(track_words) + OV_S32(track_words[22]);
    track_words[23] = OV_CPTR(track_words) + OV_S32(track_words[23]);
}
