// FUN_overlay_12__02121f78 - readable. matched: src/ov012/FUN_overlay_12__02121f78.c
/* Test whether the active guild counter modal dialog handle is still open. */
#define OV_SELF_02121F78
#define OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_4
#include "psz_ov012_a.h"

int CityFacA_GuildIsDialogActive(void) {unsigned int *p=g_CityFacA_GuildSceneInstance;if(p){unsigned int handle=p[810];if(handle!=-1u)return CityFacA_DialogMgr_IsHandleOpen(handle,p);}return 0;}
