// FUN_overlay_12__02121d70 - readable. matched: src/ov012/FUN_overlay_12__02121d70.c
/* Validate and accept the highlighted quest, playing feedback audio. */
#define OV_SELF_02121D70
#define OV012A_V_QUESTMANAGER_GETQUESTTEXT_1
#include "psz_ov012_a.h"

void CityFacA_GuildAcceptQuest(char *self, int mode)
{
    int first=CityFacA_QuestListGetSelectedQuestId(self+72,mode);
    int second=CityFacA_QuestListGetSelectedType(self+72,mode);
    int third=CityFacA_QuestListGetSelectedParam(self+72,mode);
    int selector,value;
    const char *format;
    switch(mode) {
    case 2: selector=0; StageAudio_PlayCue(6,8,0,0,-1); break;
    case 3: selector=1; StageAudio_PlayCue(6,6,0,0,-1); break;
    default: return;
    }
    value=QuestManager_GetQuestText(CombatAudio_GetMgr(),second,first,0,third);
    format=CityFacA_GuildLookupMessage(1,selector);
    CityFacA_GuildOpenPrompt(self,0,0,format,value,2,-1,1,CityFacA_GuildApplyPendingState);
    CityFacA_GuildEnqueueRoomSync(self,first,second);
}
