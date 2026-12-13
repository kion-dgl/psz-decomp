// FUN_overlay_17__0211fb60 - readable. matched: src/ov017/FUN_overlay_17__0211fb60.c
/* Relocate the loaded DSCSE data, initialize 64 GX quad templates, and populate the initial scene. */
#define OV_SELF_0211FB60
#include "psz_ov017.h"

void StorySprite_FinalizeLoad(unsigned int *sprite)
{
    StorySprite_RelocDscse(sprite, OV_VPTR(sprite[226]));
    StorySprite_InitGxCmdTemplates(sprite, sprite + 232, 64);
    StorySprite_BuildSceneQuads(sprite, sprite + 232, OV17_VPTR_OFF2(sprite[226], sprite[228] * 4, 4));
    sprite[227] = OV17_U32_OFF2(sprite[226], sprite[228] * 4, 4);
}
