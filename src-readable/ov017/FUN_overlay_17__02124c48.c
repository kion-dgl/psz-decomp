// FUN_overlay_17__02124c48 - readable. matched: src/ov017/FUN_overlay_17__02124c48.c
/* Script command GetPlayerJob(): push the active player character's class/job byte from save data. */
#define OV_SELF_02124C48
#include "psz_ov017.h"

void StoryCmd_GetPlayerJob(void *vm)
{
    signed char *save_rec = OV17_S8PTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));

    StoryScript_PushInt(vm, save_rec[34]);
}
