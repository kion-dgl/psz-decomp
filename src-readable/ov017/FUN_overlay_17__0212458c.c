// FUN_overlay_17__0212458c - readable. matched: src/ov017/FUN_overlay_17__0212458c.c
/* Script command SetCharaSaveWork(slot, val): write a byte to the character save-work table (slots 0..11). */
#define OV_SELF_0212458C
#include "psz_ov017.h"

void StoryCmd_SetCharaSaveWork(void *vm)
{
    unsigned int byte_val = StoryScript_PopInt(vm);
    int slot_idx = StoryScript_PopInt(vm);

    if (slot_idx >= 0 && slot_idx < 12) {
        char *save_rec = OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));

        OV_S8_AT(save_rec + slot_idx, 0xd40) = byte_val;
    }
}
