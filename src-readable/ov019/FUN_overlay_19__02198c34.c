// FUN_overlay_19__02198c34 - readable. matched: src/ov019/FUN_overlay_19__02198c34.c
/* Return 1 if the game is in online mode (mode 1) and the local console is the authoritative context. */
#define OV_SELF_02198C34
#include "psz_ov019.h"

int BossDarkFalz_IsOnlineHost(void)
{
    if (GameConfig_GetMode(g_BossDarkFalz_GameConfig) != 1)
        return 0;
    return GameConfig_IsLocalPlayerContext(g_BossDarkFalz_GameConfig) != 0;
}
