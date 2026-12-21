// FUN_overlay_12__02121808 - readable. matched: src/ov012/FUN_overlay_12__02121808.c
/* Tick the active quest list page and check for pending modal actions. */
#define OV_SELF_02121808
#define OV012A_V_CITYFACA_GUILDPROCESSSUBSTATE_1
#include "psz_ov012_a.h"

void CityFacA_GuildUpdateActivePage(char *self) { if(!CityFacA_QuestExt_IsPreviewBusy()){CityFacA_QuestExt_DestroyPreview();CityFacA_GuildProcessSubState(self,self+ 3216);}CityFacA_QuestListUpdatePage(self+ 72,OV012A_DEREF_S32(self+ 3216)); }
