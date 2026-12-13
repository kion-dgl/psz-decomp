// FUN_overlay_11__02120f58 - readable. matched: src/ov011/FUN_overlay_11__02120f58.c
/* Relocate all clip table offsets in an animation archive header into pointers. */
#define OV_SELF_02120F58
#include "psz_ov011.h"

void CharCreate_AnimFixupArchive(void *player, unsigned int *archive_base)
{
    unsigned int *clip_it = archive_base + 1;
    unsigned int *clip_end = clip_it + archive_base[0];
    do {
        void *clip_ptr = OV_CPTR(archive_base) + *clip_it;
        *clip_it = OV_U32(clip_ptr);
        clip_it++;
        CharCreate_AnimFixupClip(player, clip_ptr);
    } while (clip_it < clip_end);
}
