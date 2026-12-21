// FUN_overlay_12__0212007c - readable. matched: src/ov012/FUN_overlay_12__0212007c.c
/* Submit row highlight and cursor markers for the visible quest list entries. */
#define OV_SELF_0212007C
#define OV012A_V_VEC16_ZERO_3
#define OV012A_V_G10_ICONAPPLYDEFAULTS_3
#define OV012A_V_SUBHUDSPRITE_SUBMIT_3
#include "psz_ov012_a.h"

void CityFacA_QuestListDrawRowCursor(int *self){CityFacA_Draw_0212007C d;int total,page,start,offset,i;vec16_zero(&d);G10_IconApplyDefaults(&d);offset=self[4];total=self[755];page=self[756];start=self[758];i=0;d.x=(int)((unsigned)offset*0x14000u+ 28672u);while(start<total&&i<page){d.y=(int)(((unsigned)i+(unsigned)offset)*0x11000u+ 118784u);d.a=i==(int)((unsigned)self[757]-(unsigned)self[758]);SubHudSprite_Submit(&d,CityFacA_SharedRes_GetHandle(7));i++;start++;}}
