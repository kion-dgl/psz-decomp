// FUN_overlay_11__02120fc8 - readable. matched: src/ov011/FUN_overlay_11__02120fc8.c
/* Invoke the VRAM bank end-load callback for the specified transfer kind. */
#define OV_SELF_02120FC8
#include "psz_ov011.h"

void CharCreate_AnimEndVramUpload(void *player_unused, unsigned int kind)
{
    CharCreateVoidFn end_fn = g_CharCreate_VramEndFns[kind];
    if (end_fn)
        end_fn();
}
