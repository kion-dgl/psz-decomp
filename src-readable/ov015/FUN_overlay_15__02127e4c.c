// FUN_overlay_15__02127e4c - readable. matched: src/ov015/FUN_overlay_15__02127e4c.c
/* Return the low 4-bit language/region nibble from scene flags. */
#define OV_SELF_02127E4C
#define OV015A_V_G_WIFIPLAYA_SCENESTATE_4
#include "psz_ov015_a.h"

unsigned int WifiPlayA_SceneGetLanguageNibble(void) { return g_WifiPlayA_SceneState.nib; }
