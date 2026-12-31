// FUN_overlay_12__021206e0 - readable. matched: src/ov012/FUN_overlay_12__021206e0.c
/* Check difficulty eligibility from solo story flags or multiplayer party levels. */
#define OV_SELF_021206E0
#define OV012A_V_SAVEMGR_GETACTIVERECORD_1
#include "psz_ov012_a.h"

int CityFacA_QuestIsDifficultyUnlocked(void *unused, int difficulty){int level,flag,quest,i;char *player;switch(difficulty){case 0:return 1;case 1:level=30;flag=2;quest=41;break;case 2:level=60;flag=3;quest=42;break;default:return 0;}if(G8NetMode_CanRecruitNpc(OV_VPTR((unsigned int)g_GameConfig)))return CityFacA_StoryBitIsSet(SaveMgr_GetActiveRecord(EquipBag_GetInstance())+3368,quest);for(i=0;i<4;i++){player=G9PartySlot_GetState(i);if(player&&!PartyQuestFlags_TestBit(i,flag)&&(unsigned char)player[86]<level)return 0;}return 1;}
