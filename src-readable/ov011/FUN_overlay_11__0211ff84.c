// FUN_overlay_11__0211ff84 - readable. matched: src/ov011/FUN_overlay_11__0211ff84.c
/* Deleting destructor for a derived animation player, freeing its archive buffer and itself. */
#define OV_SELF_0211FF84
#include "psz_ov011.h"

void *CharCreate_AnimPlayerDelDtor(unsigned int *player_words)
{
    player_words[0] = OV_U32(g_CharCreate_AnimPlayerVtable);
    if (player_words[2809]) {
        psz_delete_array(OV_VPTR(player_words[2809]));
        player_words[2809] = 0;
    }
    psz_delete(player_words);
    return player_words;
}
