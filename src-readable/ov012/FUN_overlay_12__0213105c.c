// FUN_overlay_12__0213105c - readable. matched: src/ov012/FUN_overlay_12__0213105c.c
/* Render the title list, unlock status, descriptions, completion ratio, and badges. */
#define OV_SELF_0213105C
#include "psz_ov012_c.h"

void CityFacC_TitleList_Render(int *self)
{
    Draw draw;
    int handle,index,row,id,style;
    const char *text;
    if(((g_CityFacC_FocusedTaskId[0]==self[2])?E1:E0)==0)return;
    CityFacC_SpriteMgr_ApplyCommonCells();
    CityFacC_ScrollBar_Draw(self+220,0);
    draw.glyph=0;draw.a=0;draw.b=0;
    draw.glyph=0;draw.a=0;draw.b=0;
    draw.x=0;draw.y=0;draw.x=0;draw.y=5<<12;draw.glyph=5;
    SubHudSprite_Submit(&draw,CityFacC_SpriteMgr_GetHandle(4));
    CityFacC_Completion_DrawPercent(15,self[19],self[18],0);
    if(self[17]>0){
        draw.x=27<<12;draw.y=(unsigned)(26*(self[222]-self[223])+66)*4096u;draw.glyph=14;
        SubHudSprite_Submit(&draw,CityFacC_SpriteMgr_GetHandle(4));
        draw.x=29<<12;draw.glyph=18;handle=CityFacC_SpriteMgr_GetHandle(4);
        index=self[223];
        for(row=0;row<3&&index<self[17];row++,index++)
            if(CityFacC_TitleList_HasUnlockedId(self,self[20+2*index])){
                draw.y=(26*row+69)<<12;SubHudSprite_Submit(&draw,handle);
            }
        if(self[224]){
            self[224]=0;CityFacC_TextCanvas_Clear();index=self[223];
            for(row=0;row<3&&index<self[17];row++,index++){
                id=self[20+2*index];
                if(self[21+2*index])text=CityFacC_CatalogText_Lookup(5,id);
                else text=CityFacC_CatalogText_Lookup(0,11);
                style=self[21+2*index]?2:9;
                CityFacC_TextCanvas_DrawControlStr(text,51,26*row+69,style);
                text=CityFacC_CatalogText_Lookup(6,id);
                CityFacC_TextCanvas_DrawControlStr(text,51,26*row+79,style);
            }
        }
    }else if(self[224]){
        self[224]=0;CityFacC_TextCanvas_Clear();
        CityFacC_TextCanvas_DrawCentered(CityFacC_CatalogText_Lookup(0,19),2);
    }
}
