// FUN_overlay_12__02130bbc - readable. matched: src/ov012/FUN_overlay_12__02130bbc.c
/* Render ranked play-record entries with player names, numeric scores, and rank icons. */
#define OV_SELF_02130BBC
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_DrawRecordList(int *self)
{
    int selection,index,row,rank,handle1,handle2;
    Rec *records;
    Draw draw;
    Point number,value,number_base,value_base;
    char *cur_name;
    CityFacC_PlayRecord_DrawHeaderTab(self);
    CityFacC_ScrollBar_Draw(self+33,0);
    CityFacC_ListCursor_DrawArrow(self+33,0);
    selection=(OV012C_S32PTR((OV_CPTR(self)+ 76)))[self[31]];
    records=(Rec *)(OV_CPTR(PlayRecord_GetActive())+604+60*selection);
    vec16_zero(&draw);G10_IconApplyDefaults(&draw);
    draw.x=7<<12;draw.y=29<<12;draw.glyph=16;
    SubHudSprite_Submit(&draw,CityFacC_SpriteMgr_GetHandle(4));
    index=self[36];
    number_base=*(const Point *)(g_CityFacC_PlayRecordLabelIds+4);
    value_base=*(const Point *)(g_CityFacC_PlayRecordLabelIds+2);
    for(row=0;row<5;row++,index++){
        rank=index+1;
        if(rank==1){
            draw.x=29<<12;draw.y=69<<12;draw.glyph=19;
            SubHudSprite_Submit(&draw,CityFacC_SpriteMgr_GetHandle(4));
        }else{
            number=number_base;number.y=(16*row+69)<<12;
            if(rank>=10)number.x=number_base.x+(1<<14);
            handle1=CityFacC_SpriteMgr_GetHandle(0);
            HudNumber_DrawCounter(G8TextHud_GetInstance(),&number,0,2,rank,handle1,-1,8,0);
        }
        if(index<self[18]){
            value=value_base;value.y=(16*row+69)<<12;
            handle2=CityFacC_SpriteMgr_GetHandle(1);
            HudNumber_DrawCounter(G8TextHud_GetInstance(),&value,2,7,records[index].val,handle2,-1,8,0);
        }
    }
    if(self[37]){
        self[37]=0;CityFacC_TextCanvas_Clear();
        CityFacC_TextCanvas_DrawControlStr(CityFacC_CatalogText_Lookup(7,selection),11,32,2);
        index=self[36];
        for(row=0;row<5&&index<self[18];row++,index++){
            cur_name=0;
            if(OV012C_BOOL_NEZ(records[index].flag))cur_name=WifiRoster_GetStatusBlockPtr();
            else{
                char *ptr=FriendRoster_FindByFriendId((OV012C_U16PTR(records))[20+index],0);
                if(ptr){cur_name=ptr;cur_name+=16;}
            }
            if(cur_name)CityFacC_TextCanvas_DrawWideStr(cur_name,50,16*row+69,2);
        }
    }
}
