// FUN_overlay_17__0211f8ac - readable. matched: src/ov017/FUN_overlay_17__0211f8ac.c
/* Relocate all part groups and animation track records belonging to a DSCSE scene descriptor. */
#define OV_SELF_0211F8AC
#include "psz_ov017.h"

void StorySprite_RelocScene(void *sprite, unsigned int *scene_hdr)
{
    unsigned int *entry_iter;
    unsigned int *entry_end;

    OV_PTR_AT(char *, scene_hdr, 8) = OV_CPTR(scene_hdr) + OV_S32(scene_hdr[2]);
    OV_PTR_AT(char *, scene_hdr, 12) = OV_CPTR(scene_hdr) + OV_S32(scene_hdr[3]);
    if (OV17_U16_DEREF(scene_hdr)) {
        entry_iter = OV17_U32PTR(scene_hdr[2]);
        entry_end = entry_iter + OV17_U16_DEREF(scene_hdr);
        do {
            void *part_ptr = OV_CPTR(scene_hdr) + *entry_iter;

            *entry_iter++ = OV_U32(part_ptr);
            StorySprite_RelocPartTable(sprite, part_ptr);
        } while (entry_iter < entry_end);
    }
    if (OV17_U16PTR(scene_hdr)[1]) {
        entry_iter = OV17_U32PTR(scene_hdr[3]);
        entry_end = entry_iter + OV17_U16PTR(scene_hdr)[1] * scene_hdr[1];
        do {
            void *track_ptr = OV_CPTR(scene_hdr) + *entry_iter;

            *entry_iter++ = OV_U32(track_ptr);
            StorySprite_RelocAnimTracks(sprite, track_ptr);
        } while (entry_iter < entry_end);
    }
}
