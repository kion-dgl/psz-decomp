// FUN_overlay_17__0211e874 - readable. matched: src/ov017/FUN_overlay_17__0211e874.c
/* Deleting destructor for StorySprite: free the DSCSE buffer, run base cleanup, and delete self. */
#define OV_SELF_0211E874
#include "psz_ov017.h"

void *StorySprite_DeletingDtor(unsigned int *sprite)
{
    sprite[0] = OV_U32(g_StorySprite_Vtable);
    if (sprite[0x2be4 / 4]) {
        psz_delete_array(OV_VPTR(sprite[0x2be4 / 4]));
        sprite[0x2be4 / 4] = 0;
    }
    StorySpriteBase_Dtor(sprite);
    psz_delete(sprite);
    return sprite;
}
