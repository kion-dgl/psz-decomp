// FUN_overlay_12__0212e34c - readable. matched: src/ov012/FUN_overlay_12__0212e34c.c
/* Draw the Item Collection scrollbar, category labels, counts, and percentage. */
#define OV_SELF_0212E34C
#include "psz_ov012_b.h"

void CityFacB_ItemCatalog_Draw(int *self)
{
    Draw draw;
    Pair pos, base2, base;
    int end, end2, handle, index, scroll, row, y;
    if(OV012B_EBOOL_Z(g_CityFacB_CatalogUiState==self[2]))return;
    CityFac_GfxBank_SyncReady();CityFacB_CatalogUi_DrawListScrollbar(self+42,0);CityFacB_CatalogUi_DrawListCursor(self+42,0);
    draw.glyph=0;draw.a=0;draw.b=0;draw.glyph=0;draw.a=0;draw.b=0;draw.x=0;draw.y=0;
    draw.x=0;draw.y=5<<12;draw.glyph=0;SubHudSprite_Submit(&draw,CityFac_GfxBank_GetHandle(4));
    handle=CityFac_GfxBank_GetHandle(1);scroll=self[45];end=scroll+5;row=0;
    base=g_CityFacB_ItemCatalogHeaderPos;
    base2=base;
    for(index=0;index<12;index++)if(self[30+index]){
        if(scroll<=row&&row<end){
            pos=base;y=((row-scroll)*16+69)<<12;pos.y=y;
            if(g_CityFacB_ItemCatalogRowTable[index]){draw.x=216<<12;draw.y=y;draw.glyph=2;SubHudSprite_Submit(&draw,handle);pos.x=159<<12;}
            HudNumber_DrawCounter(G8TextHud_GetInstance(),&pos,2,7,self[18+index],handle,-1,8,0);
        }
        row++;
    }
    if(self[46]){
        int scroll2, row2, index2;
        self[46]=0;CityFacB_TextMgr_ClearMain();scroll2=self[45];end2=scroll2+5;row2=0;
        for(index2=0;index2<12;index2++)if(self[30+index2]){
            if(scroll2<=row2&&row2<end2)CityFacB_TextMgr_DrawMainControlStr(CityFacB_CatalogMgr_LookupMsg(1,index2),30,69+(row2-scroll2)*16,2);
            row2++;
        }
    }
}
