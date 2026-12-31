// FUN_overlay_18__02120950 - readable. matched: src/ov018/FUN_overlay_18__02120950.c
/* Relocate every scene offset in an animation archive header. */
#define OV_SELF_02120950
#include "psz_ov018.h"

void WirelessMenu_AnimRelocateArchive(void *player, unsigned int *archive_base)
{
    unsigned int *iter = archive_base + 1;
    unsigned int *end_ptr = iter + archive_base[0];
    do {
        void *scene_ptr = OV_CPTR(archive_base) + *iter;
        *iter = OV_U32(scene_ptr);
        iter++;
        WirelessMenu_AnimRelocateScene(player, scene_ptr);
    } while (iter < end_ptr);
}
