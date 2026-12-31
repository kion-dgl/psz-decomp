// FUN_overlay_17__0211e69c - readable. matched: src/ov017/FUN_overlay_17__0211e69c.c
/* Return the active StorySprite render layer index from global render state. */
#define OV_SELF_0211E69C
#include "psz_ov017.h"

int StorySpritePool_GetRenderLayer(void)
{
    return g_StorySprite_RenderState[1];
}
