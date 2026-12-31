// FUN_overlay_12__021215fc - readable. matched: src/ov012/FUN_overlay_12__021215fc.c
/* Unload guild message bank and destroy detail canvas, quest list, and BG holders. */
#define OV_SELF_021215FC
#include "psz_ov012_a.h"

void *CityFacA_GuildSceneDtorBase(char *s){void *p;OV012A_DEREF_U32(s)=((unsigned int)g_CityFacA_GuildSceneVtbl);if(OV012A_DEREF_S32(s+3252)!=-1){p=Gp2_MsgMgrGetInstance();if(p)MsgMgr_UnloadBank(p,OV012A_DEREF_S32(s+3252));}CityFacA_QuestDetailCanvasDtor(s+3124);CityFacA_QuestListMenuDtor(s+72);CityFacA_GuildBgHolderDtor(s+64);CityFacA_DialogBase_Dtor(s); return s;}
