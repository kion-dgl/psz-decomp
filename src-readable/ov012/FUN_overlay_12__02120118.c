// FUN_overlay_12__02120118 - readable. matched: src/ov012/FUN_overlay_12__02120118.c
/* Draw difficulty and party-mode header icons for the guild counter list. */
#define OV_SELF_02120118
#include "psz_ov012_a.h"

void CityFacA_QuestListDrawHeaderIcons(unsigned char *self){CityFacA_D_02120118 d;int i;vec16_zero(&d);G10_IconApplyDefaults(&d);if(!CityFacA_GuildIsDialogActive()){for(i=0;i<8;i++){unsigned char *elem=self+ 712+288*i;if(OV012A_DEREF_S32(elem+ 284)){d.a=OV012A_DEREF_U16(elem);d.b=OV012A_DEREF_U16(elem+2);d.c=OV012A_DEREF_U16(elem+4);d.pos=*(const CityFacA_Coord_02120118 *)(elem+8);if(i==OV012A_DEREF_S32(self+12)&&OV012A_DEREF_S32(elem+ 280))d.a=1;SubHudSprite_Submit(&d,CityFacA_SharedRes_GetHandle(7));}}}d.a=10;G8Minimap_CopyBasePos(&d.pos,OV_CVPTR(g_CityFacA_HeaderIconPos));SubHudSprite_Submit(&d,CityFacA_SharedRes_GetHandle(6));if(GameConfig_IsWifiEnabled(OV_VPTR(g_GameConfig))){UiV6_PromptSpriteSetVisible(self+ 40,0);}else if(GameConfig_IsLocalMulti(OV_VPTR(g_GameConfig))){UiV6_PromptSpriteSetVisible(self+ 40,1);}}
