// FUN_overlay_17__02124c2c - readable. matched: src/ov017/FUN_overlay_17__02124c2c.c
/* Script command GetPlayerRace(): push the active player character's race byte from save data. */
#define OV_SELF_02124C2C
#include "psz_ov017.h"

void StoryCmd_GetPlayerRace(void *vm)
{
    signed char *save_rec = OV17_S8PTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));

    StoryScript_PushInt(vm, save_rec[32]);
}
