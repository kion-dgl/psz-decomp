// FUN_overlay_11__02120da4 - readable. matched: src/ov011/FUN_overlay_11__02120da4.c
/* Copy base GX quad payloads for every part in an animation clip into the command buffer. */
#define OV_SELF_02120DA4
#include "psz_ov011.h"

void *CharCreate_AnimCopyClipCmds(void *player, void *cmd_cursor, CharCreateAnimClip *clip)
{
    void **part_it = clip->parts;
    void **part_end = part_it + clip->part_count;
    do {
        cmd_cursor = CharCreate_AnimCopyPartCmds(player, cmd_cursor, *part_it);
        part_it++;
    } while (part_it < part_end);
    return cmd_cursor;
}
