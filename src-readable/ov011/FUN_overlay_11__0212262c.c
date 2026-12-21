// FUN_overlay_11__0212262c - readable. matched: src/ov011/FUN_overlay_11__0212262c.c
/* Destruct the top-screen banner controller, destroying its background and class animation players. */
#define OV_SELF_0212262C
#include "psz_ov011.h"

void *CharCreate_BannerDtor(CharCreateBanner *banner)
{
    banner->vtable = g_CharCreate_BannerVtable;
    if (banner->bg_anim_slot != -1)
        CharCreate_AnimDestroy(OV_U32(banner->bg_anim_slot));
    if (banner->class_anim_slot != -1)
        CharCreate_AnimDestroy(OV_U32(banner->class_anim_slot));
    UiV6_TouchMenuBaseDtor(&banner->bg_layer_ctx);
    return banner;
}
