// FUN_overlay_17__0211e828 - readable. matched: src/ov017/FUN_overlay_17__0211e828.c
/* Construct a StorySprite, install its derived vtable, and clear the owned DSCSE buffer pointer. */
#define OV_SELF_0211E828
#include "psz_ov017.h"

void *StorySprite_Ctor(unsigned int *sprite)
{
    StorySpriteBase_Ctor(sprite);
    sprite[0] = OV_U32(g_StorySprite_Vtable);
    sprite[2809] = 0;
    return sprite;
}
