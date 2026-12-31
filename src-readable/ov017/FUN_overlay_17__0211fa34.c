// FUN_overlay_17__0211fa34 - readable. matched: src/ov017/FUN_overlay_17__0211fa34.c
/* Bind the loaded DSCSE binary pointer to the StorySprite and return the sprite pointer. */
#define OV_SELF_0211FA34
#include "psz_ov017.h"

void *StorySprite_SetDscseData(char *sprite, unsigned int dscse_addr)
{
    OV_U32_AT(sprite, 0x388) = dscse_addr;
    return sprite;
}
