// FUN_overlay_17__0211f720 - readable. matched: src/ov017/FUN_overlay_17__0211f720.c
/* Copy each 108-byte quad payload from a part descriptor into 160-byte GX command packet slots. */
#define OV_SELF_0211F720
#include "psz_ov017.h"

void *StorySprite_CopyQuadList(void *sprite, char *dst_pkt, unsigned int *part_desc)
{
    char *src_quad = OV_CPTR(part_desc[2]);
    char *src_end = src_quad + part_desc[0] * 108;

    do {
        MI_CpuCopyFast(src_quad, dst_pkt + 52, 108);
        src_quad += 108;
        dst_pkt += 160;
    } while (src_quad < src_end);
    return dst_pkt;
}
