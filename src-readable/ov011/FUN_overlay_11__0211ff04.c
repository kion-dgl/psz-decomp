// FUN_overlay_11__0211ff04 - readable. matched: src/ov011/FUN_overlay_11__0211ff04.c
/* Virtually destroy and clear the animation player at the given global slot index. */
#define OV_SELF_0211FF04
#include "psz_ov011.h"

void CharCreate_AnimDestroy(unsigned int slot_idx)
{
    if (slot_idx < CHARCREATE_ANIM_SLOT_COUNT) {
        void *player = g_CharCreate_AnimSlots[slot_idx];
        if (player) {
            if (player)
                OV011_VCALL_SLOT(player, 1);
            g_CharCreate_AnimSlots[slot_idx] = 0;
        }
    }
}
