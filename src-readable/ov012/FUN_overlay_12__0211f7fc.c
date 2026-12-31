// FUN_overlay_12__0211f7fc - readable. matched: src/ov012/FUN_overlay_12__0211f7fc.c
/* Populate a quest list row with its ID, position, padded label, and flags. */
#define OV_SELF_0211F7FC
#define OV012A_V_G8MINIMAP_COPYBASEPOS_1
#include "psz_ov012_a.h"

void CityFacA_QuestRowSetContent(unsigned char *self, int id, const char *text, int owner, CityFacA_Pair_0211F7FC position, int option){OV012A_DEREF_U16(self)=id;G8Minimap_CopyBasePos(self+8,&position);OV012A_DEREF_S32(self+276)=owner;if(text)PSZ_StrCopyPadControl1(OV_CPTR(self)+16,text,255);else self[16]=0;OV012A_DEREF_S32(self+284)=1;OV012A_DEREF_S32(self+280)=option;}
