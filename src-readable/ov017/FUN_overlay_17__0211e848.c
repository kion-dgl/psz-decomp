// FUN_overlay_17__0211e848 - readable. matched: src/ov017/FUN_overlay_17__0211e848.c
/* Destroy a StorySprite, releasing its owned DSCSE file buffer and invoking base cleanup. */
#define OV_SELF_0211E848
#include "psz_ov017.h"

void *StorySprite_Dtor(unsigned int *sprite)
{
    sprite[0] = OV_U32(g_StorySprite_Vtable);
    if (sprite[2809]) {
        psz_delete_array(OV_VPTR(sprite[2809]));
        sprite[2809] = 0;
    }
    StorySpriteBase_Dtor(sprite);
    return sprite;
}
