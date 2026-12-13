// FUN_overlay_18__0212079c - readable. matched: src/ov018/FUN_overlay_18__0212079c.c
/* Copy static GX quad command payloads for all layers in an animation scene. */
#define OV_SELF_0212079C
#include "psz_ov018.h"

char *WirelessMenu_AnimCopySceneCmds(void *player, char *dst_cmd, unsigned int *scene_desc)
{
    void **layer_iter = OV_PTR(void **, scene_desc[2]);
    void **layer_end = layer_iter + *OV_PTR(unsigned short *, scene_desc);
    do {
        dst_cmd = WirelessMenu_AnimCopyLayerCmds(player, dst_cmd, *layer_iter);
        ++layer_iter;
    } while (layer_iter < layer_end);
    return dst_cmd;
}
