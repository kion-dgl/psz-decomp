// FUN_overlay_12__02121860 - readable. matched: src/ov012/FUN_overlay_12__02121860.c
/* Handle guild counter selection actions across categories, difficulties, and quests. */
#define OV_SELF_02121860
#define OV012A_V_G_GAMECONFIG_1
#include "psz_ov012_a.h"

#define CITYFACA_GUILD_WORD(n) OV_S32_AT(self, (n))
#define CITYFACA_GUILD_SHOW(id,style,choice,callback) CityFacA_GuildOpenPrompt(self,0,0,CityFacA_GuildLookupMessage(1,id),0,style,choice,1,callback)

int CityFacA_GuildProcessAction(char *self, int *event)
{
    int previous=CITYFACA_GUILD_WORD(3220),selected,accepted,state;
    CITYFACA_GUILD_WORD(3220)=*event;selected=CityFacA_QuestListGetCursorIndex(self+72,*event);
    accepted=1;
    switch((unsigned)*event) {
    case 0:
        if(!CityFacA_QuestListCountSelectable(self+72)){accepted=0;break;}
        CityFacA_QuestListSelectCategory(self+72,selected);CITYFACA_GUILD_WORD(3116)=selected;
        if(selected==0) {
            if(GameConfig_IsWifiEnabled(OV_VPTR(g_GameConfig)) && GameConfig_GetLinkState(OV_VPTR(g_GameConfig))==1){accepted=CityFacA_GuildRequestFieldExit(self);break;}
            if(G8NetMode_IsMultiplayer(OV_VPTR(g_GameConfig)) && !CityFacA_GuildGetActiveSubMenu()) {if(CITYFACA_GUILD_WORD(3260))*event=4;break;}
            if((g_QuestModeState[2]>=0)?CityFacA_E1_02121860:CityFacA_E0_02121860){CITYFACA_GUILD_SHOW(2,3,1,CityFacA_GuildExt_ClearPendingQuest);break;}
            if(!CityFacA_QuestListHasMissions(self+72)){CITYFACA_GUILD_SHOW(4,2,-1,CityFacA_GuildApplyPendingState);StageAudio_PlayCue(0,5,0,0,-1);break;}
            if(QuestSession_ValidateStart()==3){CITYFACA_GUILD_SHOW(15,2,-1,CityFacA_GuildApplyPendingState);StageAudio_PlayCue(0,5,0,0,-1);break;}
            CITYFACA_GUILD_WORD(3224)++;CITYFACA_GUILD_WORD(88)=CITYFACA_GUILD_WORD(3224);*event=1;
        }else if(selected==1) {
            if(GameConfig_IsWifiEnabled(OV_VPTR(g_GameConfig)) && GameConfig_GetLinkState(OV_VPTR(g_GameConfig))!=1 && !CityFacA_GuildGetActiveSubMenu()){accepted=CityFacA_GuildRequestFieldExit(self);break;}
            if(CITYFACA_GUILD_WORD(3260)){*event=4;break;}
            if(QuestSession_CanAbort() && !((g_StoryFlags&2)?CityFacA_E1_02121860:CityFacA_E0_02121860)){CITYFACA_GUILD_SHOW(3,3,1,CityFacA_GuildExt_ClearPendingQuest);break;}
            if(!CityFacA_QuestListHasQuests(self+72)){CITYFACA_GUILD_SHOW(5,2,-1,CityFacA_GuildApplyPendingState);StageAudio_PlayCue(0,5,0,0,-1);break;}
            if(QuestSession_ValidateStart()==3){CITYFACA_GUILD_SHOW(14,2,-1,CityFacA_GuildApplyPendingState);StageAudio_PlayCue(0,5,0,0,-1);break;}
            CITYFACA_GUILD_WORD(3224)++;CITYFACA_GUILD_WORD(88)=CITYFACA_GUILD_WORD(3224);*event=1;
        }else if(selected==2) {
            if(GameConfig_IsWifiEnabled(OV_VPTR(g_GameConfig)) && GameConfig_GetLinkState(OV_VPTR(g_GameConfig))!=1 && CityFacA_GuildGetActiveSubMenu()){accepted=CityFacA_GuildRequestFieldExit(self);break;}
            if(G8NetMode_CanRecruitNpc(OV_VPTR(g_GameConfig)))*event=7;else accepted=0;
        }
        break;
    case 1:
        CITYFACA_GUILD_WORD(3224)++;CITYFACA_GUILD_WORD(88)=CITYFACA_GUILD_WORD(3224);CITYFACA_GUILD_WORD(96)=selected;CITYFACA_GUILD_WORD(80)=0;
        if(CITYFACA_GUILD_WORD(92)==0)*event=2;else if(CITYFACA_GUILD_WORD(92)==1)*event=3;else CityFacA_GuildResetPromptState(self);
        break;
    case 2:case 3:
        CITYFACA_GUILD_WORD(80)=selected;state=QuestSession_ValidateStart();
        switch(state){
        case 4:CityFacA_GuildOpenPrompt(self,0,*event,CityFacA_GuildLookupMessage(1,16),0,3,1,1,CityFacA_GuildExt_SetPendingQuest);break;
        case 0:CityFacA_GuildAcceptQuest(self,*event);break;
        }
        break;
    case 5:
        if(!CityFacA_QuestListHasMinNpcCount(self+72)){accepted=0;break;}
        StageAudio_PlayCue(0,0,0,0,-1);CityFacA_QuestListCommitNpcParty(self+72);CityFacA_GuildDestroyNpcMenu(self+72);CityFacA_GuildResetPromptState(self);*event=7;break;
    case 6:break;
    }
    if(accepted)CITYFACA_GUILD_WORD(3212)=0;else CITYFACA_GUILD_WORD(3220)=previous;
    return accepted;
}
