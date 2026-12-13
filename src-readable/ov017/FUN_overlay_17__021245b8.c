// FUN_overlay_17__021245b8 - readable. matched: src/ov017/FUN_overlay_17__021245b8.c
/* Script command GetCharaSaveFlag(bit_idx): test a story flag bit in the active save record. */
#define OV_SELF_021245B8
#include "psz_ov017.h"

void StoryCmd_GetCharaSaveFlag(void *vm)
{
    int bit_idx = StoryScript_PopInt(vm);
    char *save_rec = OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
    int flag_set;

    if (G8MissionBits_CanSet(OV_OFF_PTR(save_rec, 0xd4c), bit_idx))
        flag_set = OV_BOOL_TEST(OV_OFF_T(unsigned int, save_rec, 0xd4c)[bit_idx / 32] & (1u << (bit_idx % 32)));
    else
        flag_set = 0;
    StoryScript_PushInt(vm, flag_set);
}
