// FUN_overlay_11__02120fb4 - readable. matched: src/ov011/FUN_overlay_11__02120fb4.c
/* Invoke the VRAM bank begin-load callback for the specified transfer kind. */
#define OV_SELF_02120FB4
#include "psz_ov011.h"

void CharCreate_AnimBeginVramUpload(void *player_unused, unsigned int kind)
{
    CharCreateVoidFn begin_fn = g_CharCreate_VramBeginFns[kind];
    if (begin_fn)
        begin_fn();
}
