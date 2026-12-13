// FUN_overlay_17__0211f8fc - readable. matched: src/ov017/FUN_overlay_17__0211f8fc.c
/* Relocate the top-level DSCSE scene pointer table and every scene inside the file. */
#define OV_SELF_0211F8FC
#include "psz_ov017.h"

void StorySprite_RelocDscse(void *sprite, unsigned int *dscse_root)
{
    unsigned int *scene_iter = dscse_root + 1;
    unsigned int *scene_end = scene_iter + dscse_root[0];

    do {
        void *scene_ptr = OV_CPTR(dscse_root) + *scene_iter;

        *scene_iter = OV_U32(scene_ptr);
        scene_iter++;
        StorySprite_RelocScene(sprite, scene_ptr);
    } while (scene_iter < scene_end);
}
