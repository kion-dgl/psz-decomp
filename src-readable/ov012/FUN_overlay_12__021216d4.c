// FUN_overlay_12__021216d4 - readable. matched: src/ov012/FUN_overlay_12__021216d4.c
/* Drive the guild counter scene state machine, input, and page transitions. */
#define OV_SELF_021216D4
#include "psz_ov012_a.h"

void CityFacA_GuildSceneUpdate(int *s){if(s[804]!=7){if(s[803]==0){s[803]=1;CityFacA_QuestListSetPage(s+18,s[804]);}if(s[803]==1){if(s[804]==4)CityFacA_GuildUpdateActivePage(s);else CityFacA_GuildHandleConfirmCancel(s);}}else switch(s[805]){case 0:s[804]=5;break;case 5:s[805]=7;break;case 7:s[804]=0;break;}}
