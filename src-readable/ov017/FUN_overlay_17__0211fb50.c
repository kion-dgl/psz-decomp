// FUN_overlay_17__0211fb50 - readable. matched: src/ov017/FUN_overlay_17__0211fb50.c
/* Base deleting destructor for StorySpriteBase: free the object allocation and return its pointer. */
#define OV_SELF_0211FB50
#include "psz_ov017.h"

char *StorySpriteBase_DeletingDtor(char *sprite)
{
    psz_delete(sprite);
    return sprite;
}
