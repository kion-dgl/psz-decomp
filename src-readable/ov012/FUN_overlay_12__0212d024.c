// FUN_overlay_12__0212d024 - readable. matched: src/ov012/FUN_overlay_12__0212d024.c
/* Evaluate player level, material usage, and character-stat title conditions. */
#define OV_SELF_0212D024
#include "psz_ov012_b.h"

int CityFacB_TitleCond_CheckPlayerStat(int *condition) {
 signed char descriptor[8]; char *player=SaveMgr_GetActiveRecord(EquipBag_GetInstance());
 if (condition[1]==6) return OV_U8(player[86])>=OV_U8(condition[3]);
 if (condition[1]==20 && CharStats_GetMaterialLimits(descriptor)==1) {
  unsigned total=0; int i;
  for(i=0;i<8;i++) total+=OV_U8(player[78+i]);
  return total>=OV_UINT(descriptor[5]);
 }
 return 0;
}
