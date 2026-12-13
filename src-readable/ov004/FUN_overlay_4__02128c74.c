// FUN_overlay_4__02128c74 - readable. matched: src/ov004/FUN_overlay_4__02128c74.c
/* Copy active character level, playtime, and packed save timestamp from the save record. */
#define OV_SELF_02128C74
#include "psz_ov004.h"

void FieldHud_SaveMenuReadProfile(char *self)
{
    char *p;
    if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        p=SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        OV_U32_AT(self, 28)=OV_U8_AT(p, 86);
        OV_U32_AT(self, 32)=OV_U32_AT(p, 104);
        ((FieldHudTimestamp *)(self+36))->year_off=((FieldHudTimestamp *)(p+108))->year_off;
        ((FieldHudTimestamp *)(self+36))->month=((FieldHudTimestamp *)(p+108))->month;
        ((FieldHudTimestamp *)(self+36))->day=((FieldHudTimestamp *)(p+108))->day;
        ((FieldHudTimestamp *)(self+36))->hour=((FieldHudTimestamp *)(p+108))->hour;
        ((FieldHudTimestamp *)(self+36))->minute=((FieldHudTimestamp *)(p+108))->minute;
    }
}
