// FUN_overlay_17__0211f0f0 - readable. matched: src/ov017/FUN_overlay_17__0211f0f0.c
/* Copy texture image/palette parameters and four packed UV corners from a UV keyframe into a GX quad. */
#define OV_SELF_0211F0F0
#include "psz_ov017.h"

void StorySprite_ApplyUvKey(void *sprite, unsigned int *quad_words, const unsigned short *uv_key)
{
    quad_words[0] = OV17_CONST_U32PTR(uv_key)[1];
    quad_words[1] = OV17_CONST_U32PTR(uv_key)[2];
    quad_words[7] = uv_key[6] | (OV_U32(uv_key[7]) << 16);
    quad_words[13] = uv_key[6] | (OV_U32(uv_key[9]) << 16);
    quad_words[18] = uv_key[8] | (OV_U32(uv_key[9]) << 16);
    quad_words[23] = uv_key[8] | (OV_U32(uv_key[7]) << 16);
}
