// FUN_overlay_12__02120364 - readable. matched: src/ov012/FUN_overlay_12__02120364.c
/* Copy active player save summary records into the guild counter display slots. */
#define OV_SELF_02120364
#define OV012A_V_G8NETMODE_ISMULTIPLAYER_1
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_SAVEMGR_GETACTIVERECORD_2
#define OV012A_V_PSZ_STR16_INIT_1
#include "psz_ov012_a.h"

void CityFacA_QuestListFillPartySummary(int *self, const CityFacA_Owner_02120364 *owner)
{
    unsigned player[25];
    char *progress;
    int level;
    self[8]=0;self[9]=0;self[109]=0;self[174]=0;
    progress=OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()))+3368;level=OV012A_DEREF_S32(progress+16);
    PSZ_Str16_Init(player);PSZ_Str16_Init(player+4);
    if(!SaveSlot_CopySummaryRecord(EquipBag_GetInstance(),player))return;
    if(!G8NetMode_IsMultiplayer(g_GameConfig)){
        const CityFacA_List_02120364 *list=&owner->lists[1];
        const char *rows=list->rows;
        if(rows){
            int count=list->count;
            int i;
            for(i=0;i<count;i++){
                const char *row=rows+i*56;
                if(level>=*(const short *)(row+40)&&level<=*(const short *)(row+42))
                    if(CityFacA_QuestListFindMatchRow(self,*(const int *)(row+36),1,*OV_PTR(const signed char *, row+50)))self[8]++;
            }
        }
    }
    {
        const CityFacA_List_02120364 *list=&owner->lists[2];
        const char *rows=list->rows;
        if(rows){
            int count=list->count;
            int i;
            for(i=0;i<count;i++){
                const char *row=rows+i*56;
                if((*(const short *)(row+40)==-1&&*(const short *)(row+42)==-1)||(level>=*(const short *)(row+40)&&level<=*(const short *)(row+42)))
                    if(CityFacA_StoryBitIsSet(progress,*OV_PTR(const signed char *, row+44)))
                        if(CityFacA_QuestListFindMatchRow(self,*(const int *)(row+36),2,*OV_PTR(const signed char *, row+50)))self[9]++;
            }
        }
    }
    {
        const CityFacA_List_02120364 *list=&owner->lists[0];
        const char *rows=list->rows;
        if(rows){
            int count=list->count;
            int i;
            for(i=0;i<count;i++){
                const char *row=rows+i*56;
                if(CityFacA_QuestIsRestrictedMulti(self,*(const int *)(row+36))||CityFacA_StoryBitIsSet(progress,*OV_PTR(const signed char *, row+44)))
                    CityFacA_QuestListFindMatchRow(self,*(const int *)(row+36),0,*OV_PTR(const signed char *, row+50));
            }
        }
    }
}
