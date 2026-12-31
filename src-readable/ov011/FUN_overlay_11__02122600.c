// FUN_overlay_11__02122600 - readable. matched: src/ov011/FUN_overlay_11__02122600.c
/* Construct the top-screen banner controller, initializing its BG layer and display registers. */
#define OV_SELF_02122600
#include "psz_ov011.h"

void *CharCreate_BannerCtor(CharCreateBanner *banner)
{
    banner->vtable = g_CharCreate_BannerVtable;
    G2dBgLayer_Ctor(&banner->bg_layer_ctx);
    banner->state = 0;
    banner->bg_anim_slot = -1;
    banner->class_anim_slot = -1;
    banner->cur_category = -1;
    banner->cur_frame = 0;
    CharCreate_BannerInitDisplay(banner);
    return banner;
}
