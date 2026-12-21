// FUN_overlay_12__0212d9e4 - readable. matched: src/ov012/FUN_overlay_12__0212d9e4.c
/* Render the unlock notification frame, category title, and unlocked entries. */
#define OV_SELF_0212D9E4
#include "psz_ov012_b.h"

void CityFacB_UnlockPopup_Draw(int *self)
{
    Draw draw;char text[36];
    const signed char *title;
    int row,base,y;
    if(OV012B_EBOOL_Z(g_CityFacB_CatalogUiState==self[2]))return;
    CityFac_GfxBank_SyncReady();
    draw.a=0;draw.b=0;draw.c=0;draw.a=0;draw.b=0;draw.c=0;draw.x=0;draw.y=0;
    draw.x=0;draw.y=0x5000;draw.a=7;
    SubHudSprite_Submit(&draw,CityFac_GfxBank_GetHandle(4));
    draw.x=0x29000;draw.y=0x79000;draw.a=9;
    SubHudSprite_Submit(&draw,CityFac_GfxBank_GetHandle(4));
    draw.x=0x28000;draw.y=0x31000;draw.a=8;
    SubHudSprite_Submit(&draw,CityFac_GfxBank_GetHandle(4));
    if(self[19])return;
    self[19]=1;CityFacB_TextMgr_FillMainRect(40,53,177,89);
    y=63;
    base=5*self[18];
    for(row=0;row<5;row++){
        if(CityFacB_UnlockPopup_FormatEntry(self,text,row+base))CityFacB_TextMgr_DrawMainControlStr(text,46,y,2);
        y+=10;
    }
    title=CityFac_MsgTable_Lookup(2,2);
    {
        const signed char *ptr;
        int count;
        int width;
        ptr = title;
        width = 0;
        if (title) {
            for (count = 0; count < 256; count++, ptr++) {
                if (!*ptr) break;
                width += 5;
            }
        }
        CityFacB_TextMgr_DrawMainControlStr(title,126-width/2,122,2);
    }
}
