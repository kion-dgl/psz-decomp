// FUN_overlay_4__0212b20c - readable. matched: src/ov004/FUN_overlay_4__0212b20c.c
/* Poll the active Mag pickup entry and update the target HUD item display. */
#define OV_SELF_0212B20C
#include "psz_ov004.h"

typedef struct { unsigned int x, y, z; } FieldHud_TargetHudUpdateMag_Triple;
typedef struct { FieldHudKey4 tag; FieldHud_TargetHudUpdateMag_Triple values; } FieldHud_TargetHudUpdateMag_Record;

int FieldHud_TargetHudUpdateMag(char *self) {
    FieldHud_TargetHudUpdateMag_Record record;
    if (MagMgr_IsStageActive(MagMgr_GetInstance())) {
        MagMgr_CopyActiveEntry(MagMgr_GetInstance(), &record);
        FieldHud_TargetHudDrawItemInfo(self, &record);
        *(FieldHudKey4 *)(self + 76) = record.tag;
        *(FieldHud_TargetHudUpdateMag_Triple *)(self + 80) = record.values;
        OV_S32_AT(self, 0x44) = 0;
        return 1;
    }
    return 0;
}
