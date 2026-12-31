// FUN_overlay_18__02120774 - readable. matched: src/ov018/FUN_overlay_18__02120774.c
/* Copy static GX quad command payloads for every quad in an animation layer. */
#define OV_SELF_02120774
#include "psz_ov018.h"

void *WirelessMenu_AnimCopyLayerCmds(void *unused_player, char *dst_cmd, unsigned int *layer_desc)
{
    char *src_entry = OV_CPTR(layer_desc[2]);
    char *src_end = src_entry + layer_desc[0] * 108;
    do {
        MI_CpuCopyFast(src_entry, dst_cmd + 52, 108);
        src_entry += 108;
        dst_cmd += 160;
    } while (src_entry < src_end);
    return dst_cmd;
}
