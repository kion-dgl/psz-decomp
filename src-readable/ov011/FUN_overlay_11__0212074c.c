// FUN_overlay_11__0212074c - readable. matched: src/ov011/FUN_overlay_11__0212074c.c
/* Write texture parameter, palette base, and 4 quad UV pairs from a UV keyframe into a GX quad command block. */
#define OV_SELF_0212074C
#include "psz_ov011.h"

void CharCreate_AnimApplyUvKey(void *player_unused, unsigned int *cmd_words, const unsigned short *uv_key)
{
    cmd_words[0] = OV_PTR(const unsigned int *, uv_key)[1];
    cmd_words[1] = OV_PTR(const unsigned int *, uv_key)[2];
    cmd_words[7] = uv_key[6] | (OV_U32(uv_key[7]) << 16);
    cmd_words[13] = uv_key[6] | (OV_U32(uv_key[9]) << 16);
    cmd_words[18] = uv_key[8] | (OV_U32(uv_key[9]) << 16);
    cmd_words[23] = uv_key[8] | (OV_U32(uv_key[7]) << 16);
}
