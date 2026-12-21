// FUN_overlay_12__02121fa0 - readable. matched: src/ov012/FUN_overlay_12__02121fa0.c
/* Close the active guild counter modal dialog handle and reset it to -1. */
#define OV_SELF_02121FA0
#define OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_1
#include "psz_ov012_a.h"

void CityFacA_GuildCloseDialog(void)
{
    int *self=g_CityFacA_GuildSceneInstance;
    if(self){CityFacA_DialogMgr_CloseHandle(self[810],self);self[810]=-1;}
}
