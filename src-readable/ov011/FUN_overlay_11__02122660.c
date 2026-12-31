// FUN_overlay_11__02122660 - readable. matched: src/ov011/FUN_overlay_11__02122660.c
/* Deleting destructor for the top-screen banner controller. */
#define OV_SELF_02122660
#include "psz_ov011.h"

void *CharCreate_BannerDelDtor(CharCreateBanner *banner)
{
    banner->vtable = g_CharCreate_BannerVtable;
    if (banner->bg_anim_slot != -1)
        CharCreate_AnimDestroy(OV_U32(banner->bg_anim_slot));
    if (banner->class_anim_slot != -1)
        CharCreate_AnimDestroy(OV_U32(banner->class_anim_slot));
    UiV6_TouchMenuBaseDtor(&banner->bg_layer_ctx);
    psz_delete(banner);
    return banner;
}
