// FUN_overlay_12__0211fd08 - readable. matched: src/ov012/FUN_overlay_12__0211fd08.c
/* Handle input and draw rows for the standard guild quest selection page. */
#define OV_SELF_0211FD08
#define OV012A_V_QUESTMANAGER_GETQUESTTEXT_3
#define OV012A_V_CITYFACA_OVERLAYTEXT_DRAWLINE_2
#include "psz_ov012_a.h"

void CityFacA_QuestListUpdateQuest(char *self){
    unsigned base;
    int total,limit,index,i;
    CityFacA_QuestListHandleScroll(self);
    base=OV012A_DEREF_U32(self+16);total=OV012A_DEREF_S32(self+3020);limit=OV012A_DEREF_S32(self+3024);
    if(OV012A_DEREF_U32(self+3036)){
        OV012A_DEREF_U32(self+3036)=0;
        CityFacA_QuestListSetClipRect(self);
        index=OV012A_DEREF_S32(self+3032);
        for(i=0;index<total && i<limit;i++,index++){
            unsigned *entry=OV_PTR(unsigned *, self+440+8*index);
            void *text=QuestManager_GetQuestText(CombatAudio_GetMgr(),entry[0],0,0,entry[1]);
            CityFacA_OverlayText_DrawLine(text,20*base+11,17*(base+(unsigned)i)+32,2);
        }
    }
    CityFacA_QuestListDrawRowCursor(self);
    CityFacA_QuestListDrawScrollArrows(self);
}
