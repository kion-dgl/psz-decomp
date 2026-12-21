// FUN_overlay_12__0211f7e0 - readable. matched: src/ov012/FUN_overlay_12__0211f7e0.c
/* Return the active guild counter sub-menu pointer from the singleton instance. */
#define OV_SELF_0211F7E0
#include "psz_ov012_a.h"

void *CityFacA_GuildGetActiveSubMenu(void) { char *object=g_CityFacA_GuildSceneInstance; if(object) return OV012A_DEREF_VPTR(object+ 3256); return 0; }
