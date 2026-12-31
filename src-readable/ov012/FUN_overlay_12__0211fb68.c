// FUN_overlay_12__0211fb68 - readable. matched: src/ov012/FUN_overlay_12__0211fb68.c
/* Dispatch per-frame update and rendering for the active guild menu page. */
#define OV_SELF_0211FB68
#include "psz_ov012_a.h"

void CityFacA_QuestListUpdatePage(char *self, unsigned mode){
    if(OV012A_DEREF_U32(self+3040))return;
    if(mode<=1){CityFacA_QuestListUpdateMain(self);return;}
    if(mode==2){
        if(OV012A_DEREF_U32(self+48)==2)CityFacA_QuestListUpdateQuest(self);
        else CityFacA_QuestListUpdateMain(self);
        return;
    }
    if(mode==3){
        if(OV012A_DEREF_U32(self+48)==3)CityFacA_QuestListUpdateMission(self);
        else CityFacA_QuestListUpdateMain(self);
        return;
    }
    if(mode==5)CityFacA_QuestListDrawNpcChild(self);
}
