// FUN_overlay_12__02121e84 - readable. matched: src/ov012/FUN_overlay_12__02121e84.c
/* Apply the queued next state stored on the active guild counter singleton. */
#define OV_SELF_02121E84
#include "psz_ov012_a.h"

void CityFacA_GuildApplyPendingState(void) { char *object=g_CityFacA_GuildSceneInstance; if(object) CityFacA_GuildChangeState(object,OV012A_DEREF_S32(object+ 3244)); }
