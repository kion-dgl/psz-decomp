// FUN_overlay_12__02121fc8 - readable. matched: src/ov012/FUN_overlay_12__02121fc8.c
/* Look up a localized string from the guild counter message bank. */
#define OV_SELF_02121FC8
#define OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_1
#include "psz_ov012_a.h"

void *CityFacA_GuildLookupMessage(int subindex, int index) {int *p=g_CityFacA_GuildSceneInstance;if(p){void *m=Gp2_MsgMgrGetInstance();if(m){int h=p[813];if(h!=-1)return ResourceTable_LookupEntry(m,h,subindex,index);}}return 0;}
