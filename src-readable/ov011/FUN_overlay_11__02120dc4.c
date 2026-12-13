// FUN_overlay_11__02120dc4 - readable. matched: src/ov011/FUN_overlay_11__02120dc4.c
/* Initialize the fixed GX command header and identity Z-axis words of each 160-byte quad slot. */
#define OV_SELF_02120DC4
#include "psz_ov011.h"

void CharCreate_AnimInitCmdSlots(void *player_unused, CharCreateAnimCmdSlot *slots, unsigned int slot_count)
{
    CharCreateAnimCmdSlot *slot_end = slots + slot_count;
    do {
        slots->words[0] = CHARCREATE_ANIM_CMD_HEADER;
        slots->words[3] = 0;
        slots->words[6] = 0;
        slots->words[7] = 0;
        slots->words[8] = 0;
        slots->words[9] = 0x1000u;
        slots->words[12] = 0;
        slots++;
    } while (slots < slot_end);
}
