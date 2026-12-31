// FUN_overlay_4__02124188 - readable. matched: src/ov004/FUN_overlay_4__02124188.c
/* Move and wrap the equipped-slot cursor, keeping a 5-row viewport and syncing info. */
#define OV_SELF_02124188
#include "psz_ov004.h"

void FieldHud_EquipMenuMoveSlotCursor(char *self, int *index, int count)
{
    void *manager;
    int context, delta;
    if (Pad_IsHeld(128)) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        (*index)++;
        if (*index>=count)*index=0;
        manager=ItemInfoWin_GetInstance();
        context=FieldHud_EquipMenuGetSlotCategory(self, *index);
        ItemInfoWin_SetItemDesc(manager, self+4+*index*28, 0, context);
    } else if (Pad_IsHeld(64)) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        (*index)--;
        if (*index<0)*index=count-1;
        manager=ItemInfoWin_GetInstance();
        context=FieldHud_EquipMenuGetSlotCategory(self, *index);
        ItemInfoWin_SetItemDesc(manager, self+4+*index*28, 0, context);
    }
    if (*index>=count)*index=0;
    OV_S32_AT(self, 236)=OV_S32_AT(self, 232);
    delta=*index-OV_S32_AT(self, 232);
    if (delta>=5)OV_S32_AT(self, 232)=*index-4;
    if (delta<0)OV_S32_AT(self, 232)=*index;
    if (OV_S32_AT(self, 232)<0)OV_S32_AT(self, 232)=4;
}
