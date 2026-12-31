// FUN_overlay_18__02120900 - readable. matched: src/ov018/FUN_overlay_18__02120900.c
/* Relocate a scene's layer pointer table and all clip track tables in place. */
#define OV_SELF_02120900
#include "psz_ov018.h"

void WirelessMenu_AnimRelocateScene(void *player, unsigned int *scene_base)
{
    unsigned int *iter, *end_ptr;
    *OV_PTR(char **, scene_base + 2) = OV_CPTR(scene_base) + OV_INT(scene_base[2]);
    *OV_PTR(char **, scene_base + 3) = OV_CPTR(scene_base) + OV_INT(scene_base[3]);
    if (*OV_PTR(unsigned short *, scene_base)) {
        iter = OV_PTR(unsigned int *, scene_base[2]);
        end_ptr = iter + *OV_PTR(unsigned short *, scene_base);
        do {
            void *layer_ptr = OV_CPTR(scene_base) + *iter;
            *iter++ = OV_U32(layer_ptr);
            WirelessMenu_AnimRelocateLayer(player, layer_ptr);
        } while (iter < end_ptr);
    }
    if (OV_PTR(unsigned short *, scene_base)[1]) {
        iter = OV_PTR(unsigned int *, scene_base[3]);
        end_ptr = iter + OV_PTR(unsigned short *, scene_base)[1] * scene_base[1];
        do {
            void *track_ptr = OV_CPTR(scene_base) + *iter;
            *iter++ = OV_U32(track_ptr);
            WirelessMenu_AnimRelocateTrack(player, track_ptr);
        } while (iter < end_ptr);
    }
}
