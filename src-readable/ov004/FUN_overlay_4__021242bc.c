// FUN_overlay_4__021242bc - readable. matched: src/ov004/FUN_overlay_4__021242bc.c
/* Move the equip candidate cursor by 1 or 4 rows (with L-page jump) and sync info. */
#define OV_SELF_021242BC
#include "psz_ov004.h"

void FieldHud_EquipMenuMoveCandCursor(char *self, int *index, int count)
{
    int offset, context, delta;
    void *manager;
    if (count>0) {
        if (InputPad_TestHeldMask(1024)) {
            if (Pad_IsHeld(128)) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                *index+=4;
                OV_S32_AT(self, 232)=*index+4;
                if (*index>=count)*index=0;
                OV_S32_AT(self, 204)=1;
                offset=*index*40;
                manager=ItemInfoWin_GetInstance();
                context=FieldHud_EquipMenuGetSlotCategory(self, OV_S32_AT(self, 220));
                ItemInfoWin_SetItemDesc(manager, g_FieldHud_EquipCandidates+offset, OV_S32_AT(g_FieldHud_EquipCandKindCol, offset), context);
            } else if (Pad_IsHeld(64)) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                *index-=4;
                OV_S32_AT(self, 232)=count-1;
                if (*index<0)*index=count-1;
                OV_S32_AT(self, 204)=1;
                offset=*index*40;
                manager=ItemInfoWin_GetInstance();
                context=FieldHud_EquipMenuGetSlotCategory(self, OV_S32_AT(self, 220));
                ItemInfoWin_SetItemDesc(manager, g_FieldHud_EquipCandidates+offset, OV_S32_AT(g_FieldHud_EquipCandKindCol, offset), context);
            }
        } else {
            if (Pad_IsHeld(128)) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                (*index)++;
                if (*index>=count)*index=0;
                offset=*index*40;
                manager=ItemInfoWin_GetInstance();
                context=FieldHud_EquipMenuGetSlotCategory(self, OV_S32_AT(self, 220));
                ItemInfoWin_SetItemDesc(manager, g_FieldHud_EquipCandidates+offset, OV_S32_AT(g_FieldHud_EquipCandKindCol, offset), context);
            } else if (Pad_IsHeld(64)) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                (*index)--;
                if (*index<0)*index=count-1;
                offset=*index*40;
                manager=ItemInfoWin_GetInstance();
                context=FieldHud_EquipMenuGetSlotCategory(self, OV_S32_AT(self, 220));
                ItemInfoWin_SetItemDesc(manager, g_FieldHud_EquipCandidates+offset, OV_S32_AT(g_FieldHud_EquipCandKindCol, offset), context);
            }
        }
    }
    if (*index>=count)*index=0;
    OV_S32_AT(self, 236)=OV_S32_AT(self, 232);
    delta=*index-OV_S32_AT(self, 232);
    if (delta>=4)OV_S32_AT(self, 232)=*index-3;
    if (delta<0)OV_S32_AT(self, 232)=*index;
    if (OV_S32_AT(self, 232)<0)OV_S32_AT(self, 232)=3;
}
