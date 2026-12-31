// FUN_overlay_11__02120f08 - readable. matched: src/ov011/FUN_overlay_11__02120f08.c
/* Relocate all part and track tables inside an animation clip header into pointers. */
#define OV_SELF_02120F08
#include "psz_ov011.h"

void CharCreate_AnimFixupClip(void *player, unsigned int *clip_base)
{
    unsigned int *entry_it;
    unsigned int *entry_end;

    OV_PTR_AT(char *, clip_base, 8) = OV_CPTR(clip_base) + OV_S32(clip_base[2]);
    OV_PTR_AT(char *, clip_base, 12) = OV_CPTR(clip_base) + OV_S32(clip_base[3]);
    if (OV_U16_AT(clip_base, 0)) {
        entry_it = OV_PTR(unsigned int *, clip_base[2]);
        entry_end = entry_it + OV_U16_AT(clip_base, 0);
        do {
            void *part_ptr = OV_CPTR(clip_base) + *entry_it;
            *entry_it++ = OV_U32(part_ptr);
            CharCreate_AnimFixupPart(player, part_ptr);
        } while (entry_it < entry_end);
    }
    if (OV_U16_AT(clip_base, 2)) {
        entry_it = OV_PTR(unsigned int *, clip_base[3]);
        entry_end = entry_it + OV_U16_AT(clip_base, 2) * clip_base[1];
        do {
            void *track_ptr = OV_CPTR(clip_base) + *entry_it;
            *entry_it++ = OV_U32(track_ptr);
            CharCreate_AnimFixupTrack(player, track_ptr);
        } while (entry_it < entry_end);
    }
}
