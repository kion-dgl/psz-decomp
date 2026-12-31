// FUN_overlay_18__021208b4 - readable. matched: src/ov018/FUN_overlay_18__021208b4.c
/* Relocate all twelve relative keyframe-array pointers inside a node animation track. */
#define OV_SELF_021208B4
#include "psz_ov018.h"

void WirelessMenu_AnimRelocateTrack(void *unused_player, char **track_ptrs)
{
    track_ptrs[12] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[12]);
    track_ptrs[13] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[13]);
    track_ptrs[14] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[14]);
    track_ptrs[15] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[15]);
    track_ptrs[16] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[16]);
    track_ptrs[17] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[17]);
    track_ptrs[18] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[18]);
    track_ptrs[19] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[19]);
    track_ptrs[20] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[20]);
    track_ptrs[21] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[21]);
    track_ptrs[22] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[22]);
    track_ptrs[23] = OV_CPTR(track_ptrs) + OV_INT(track_ptrs[23]);
}
