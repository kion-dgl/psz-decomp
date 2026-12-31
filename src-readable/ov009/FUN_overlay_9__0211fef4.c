// FUN_overlay_9__0211fef4 - readable. matched: src/ov009/FUN_overlay_9__0211fef4.c
/* Return 1 when the host lobby-wait menu is idle and at least two peers are connected. */
#include "psz_ov009.h"

int OptionMenu_LobbyWaitCanStart(unsigned int *menu)
{
    int can_start = 0;

    if (!menu[2] && !menu[1] && NetSession_GetMaxPeerCount() >= 2)
        can_start = 1;
    return can_start;
}
