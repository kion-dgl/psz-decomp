// FUN_overlay_12__0212bd78 - readable. matched: src/ov012/FUN_overlay_12__0212bd78.c
/* Mark traded Mag flags in the play record and sync inventory statistics. */
#define OV_SELF_0212BD78
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_RecordTradedMags(char *obj) {
    int i;
    unsigned char *entry;
    for(i=0;i<7;i++) {
        entry=OV_U8PTR(obj)+112+20*i;
        if((EquipItem_IsEmpty(entry)?0:1)&&CombatItem_HasCategory(entry,0)&&entry[1]==17)PlayRecord_SetVisitedFlag();
    }
    SaveStats_SyncInventoryRecs();
}
