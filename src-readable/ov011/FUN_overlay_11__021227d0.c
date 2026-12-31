// FUN_overlay_11__021227d0 - readable. matched: src/ov011/FUN_overlay_11__021227d0.c
/* Put the top-screen banner state machine into the halted state (state 4). */
#define OV_SELF_021227D0
#include "psz_ov011.h"

void CharCreate_BannerStop(CharCreateBanner *banner)
{
    banner->state = 4;
}
