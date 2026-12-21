// FUN_overlay_11__02120d7c - readable. matched: src/ov011/FUN_overlay_11__02120d7c.c
/* Copy each 108-byte quad GX payload of an animation part into 160-byte display-list slots. */
#define OV_SELF_02120D7C
#include "psz_ov011.h"

void *CharCreate_AnimCopyPartCmds(void *player_unused, char *dst_slot, CharCreateAnimPart *part)
{
    char *src_cmd = part->quad_cmds;
    char *src_end = src_cmd + part->quad_count * 108u;
    do {
        MI_CpuCopyFast(src_cmd, dst_slot + 52, 108);
        src_cmd += 108;
        dst_slot += 160;
    } while (src_cmd < src_end);
    return dst_slot;
}
