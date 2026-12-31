// FUN_overlay_12__0211f8f0 - readable. matched: src/ov012/FUN_overlay_12__0211f8f0.c
/* Fill visible quest list rows with localized labels and clear unused rows. */
#define OV_SELF_0211F8F0
#include "psz_ov012_a.h"

void CityFacA_QuestListPopulateRows(int *self)
{
    CityFacA_Seven_0211F8F0 copy7;
    CityFacA_Three_0211F8F0 copy3;
    int row = 0;
    CityFacA_Seven_0211F8F0 base7=*(const CityFacA_Seven_0211F8F0 *)g_CityFacA_QuestRowColors;
    CityFacA_Three_0211F8F0 base3=*(const CityFacA_Three_0211F8F0 *)g_CityFacA_RowBasePos;
    CityFacA_Pair_0211F8F0 position;
    int group, id;
    for(;row<self[4] && row<2;row++) {
        position.x=row*0x14000+(7<<12);
        position.y=row*0x11000+(29<<12);
        switch(row) {
        case 0:{copy7=base7;group=0;id=copy7.v[self[5]];break;}
        case 1:{copy3=base3;group=0;id=copy3.v[self[174+self[6]]];break;}
        default:continue;
        }
        CityFacA_QuestRowSetContent(OV_CPTR(self)+712+row*288,0,CityFacA_GuildLookupMessage(group,id),row,position,0);
        CityFacA_OverlayText_DrawLine(OV_CPTR(self)+728+row*288,row*20+11,row*17+32,2);
    }
    self[1]=row;
    for(;row<8;row++)CityFacA_QuestRowItemClear(OV_CPTR(self)+712+row*288);
}
