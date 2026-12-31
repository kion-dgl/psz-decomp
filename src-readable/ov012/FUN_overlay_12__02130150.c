// FUN_overlay_12__02130150 - readable. matched: src/ov012/FUN_overlay_12__02130150.c
/* Render the discovered item names, discovery placeholders, and selection highlight. */
#define OV_SELF_02130150
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_DrawItemList(int *self)
{
    Draw draw;
    unsigned cur_item[4];
    char cur_text[24];
    int cur_lower=self[18]==1,index,i;
    CityFacC_ItemCatalog_DrawHeaderTab(self);
    CityFacC_ScrollBar_Draw(self+42,cur_lower);CityFacC_ListCursor_DrawArrow(self+42,cur_lower);
    vec16_zero(&draw);G10_IconApplyDefaults(&draw);
    draw.x = 7 << 12;
    draw.y = (self[17] == 1 && self[18] == 1) ? (221 << 12) : (29 << 12);
    draw.glyph = 16;
    SubHudSprite_Submit(&draw,CityFacC_SpriteMgr_GetHandle(4));
    if(!cur_lower){
        if(self[39]){BattleItemEntry_Clear(cur_item);ItemIdKey_Copy(cur_item,OV_CPTR(self[39])+4*self[44]);CityFacC_ShopInfoWin_SetItem(cur_item);}
        CityFacC_ShopInfoWin_DrawFrameSprite();
    }else{
        CityFacC_WifiStatusIcon_Draw();
        if(self[46]!=-1){
            draw.x=51<<12;draw.y=172<<12;draw.glyph=0;SubHudSprite_Submit(&draw,self[46]);
            draw.x=0;draw.y=172<<12;draw.glyph=1;SubHudSprite_Submit(&draw,self[46]);
        }
    }
    if(self[47]){
        self[47]=0;CityFacC_TextCanvas_Clear();
        CityFacC_TextCanvas_DrawControlStr(CityFacC_CatalogText_Lookup(3,self[37]),11,32,2);
        if (self[39]) {
            index = self[45];
            for (i = 0; i < 5 && index < self[19]; i++, index++)
                if (ItemText_ReadDesc(cur_text, OV_CPTR(self[39])+ index * 4, 1)) CityFacC_TextCanvas_DrawControlStr(cur_text, 51, 69 + i * 16, 2);
        }
    }
}
