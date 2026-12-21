// FUN_overlay_15__02127e40 - readable. matched: src/ov015/FUN_overlay_15__02127e40.c
/* Return the current WFC utility scene identifier. */
#define OV_SELF_02127E40
#define OV015A_V_G_WIFIPLAYA_SCENESTATE_3
#include "psz_ov015_a.h"

int WifiPlayA_SceneGetCurrent(void)
{
    return g_WifiPlayA_SceneState[0];
}
