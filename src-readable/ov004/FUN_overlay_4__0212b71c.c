// FUN_overlay_4__0212b71c - readable. matched: src/ov004/FUN_overlay_4__0212b71c.c
/* Resolve a stage object by pair ID and lazily draw its name on the target banner. */
#define OV_SELF_0212B71C
#include "psz_ov004.h"

void FieldHud_TargetHudDrawObjectName(char *self, unsigned int id)
{
    short pair[2];
    const signed char *text;
    if (OV_S32_AT(self, 12)==2) {
        StageActor_GetScreenPos(pair, id);
        if (OV_S16_AT(self, 20)!=pair[0]||OV_S16_AT(self, 22)!=pair[1]) {
            OV_S16_AT(self, 20)=pair[0];
            OV_S16_AT(self, 22)=pair[1];
            FieldHud_TargetHudClearText(self);
        }
    }
    if (!OV_S32_AT(self, 4)) {
        text=StageMgr_FindByPairId(id);
        if (text) {
            TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), text, 0, 6, 2);
            OV_S32_AT(self, 4)=1;
        }
    }
}
