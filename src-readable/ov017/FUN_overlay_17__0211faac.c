// FUN_overlay_17__0211faac - readable. matched: src/ov017/FUN_overlay_17__0211faac.c
/* Base constructor for StorySprite: install base vtable and zero matrix, GX command, and transfer state. */
#define OV_SELF_0211FAAC
#include "psz_ov017.h"

void *StorySpriteBase_Ctor(unsigned char *sprite)
{
    OV17_U32_DEREF(sprite) = OV_U32(g_StorySpriteBase_Vtable);
    OV_U32_AT(sprite, 904) = 0;
    OV_U32_AT(sprite, 908) = 0;
    OV_U32_AT(sprite, 912) = 0;
    OV_U32_AT(sprite, 916) = 0;
    OV_U32_AT(sprite, 920) = 0;
    OV_U32_AT(sprite, 924) = 0;
    OV_U32_AT(sprite, 11168) = 0;
    OV_U32_AT(sprite, 11172) = 0;
    OV_U32_AT(sprite, 11176) = 0;
    OV_U32_AT(sprite, 11180) = 0;
    Mem_FillZeroBytes(OV_OFF_PTR(sprite, 0x3a0), 0, 0x2800);
    Mem_FillZeroBytes(OV_OFF_PTR(sprite, 0x2bb0), 0, 20);
    Mem_FillZeroBytes(OV_OFF_PTR(sprite, 0x2bc4), 0, 20);
    OV_U32_AT(sprite, 0x2bd8) = 0;
    OV_U32_AT(sprite, 0x2bdc) = 0;
    Mem_FillZeroBytes(sprite + 4, 0, 896);
    OV_U32_AT(sprite, 0x384) = 0;
    OV_U32_AT(sprite, 0x2be0) = 0;
    return sprite;
}
