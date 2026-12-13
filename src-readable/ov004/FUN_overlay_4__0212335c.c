// FUN_overlay_4__0212335c - readable. matched: src/ov004/FUN_overlay_4__0212335c.c
/* Initialize the equip menu, clear 80 candidate slots and 7 equip slots, and play SFX. */
#define OV_SELF_0212335C
#include "psz_ov004.h"

void *FieldHud_EquipMenuCtor(int *self)
{
    int i;
    self[0]=-1;
    self[50]=0;
    self[51]=1;
    self[52]=0;
    self[53]=7;
    self[54]=0;
    self[55]=0;
    self[56]=0;
    self[57]=0;
    self[58]=0;
    self[59]=0;
    self[60]=0;
    self[61]=0;
    self[62]=0;
    BattleItemEntry_Clear(g_FieldHud_EquipSelectedItem);
    for (i=0; i<80; i++) FieldHud_EquipCandidateClear(g_FieldHud_EquipCandidates+i*40);
    for (i=0; i<7; i++) FieldHud_EquipSlotClear(OV_CPTR(self)+4+i*28);
    StageAudio_PlayCue(0, 4, 0, 0, -1);
    return self;
}
