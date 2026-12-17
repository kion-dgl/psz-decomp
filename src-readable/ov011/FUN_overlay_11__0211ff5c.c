// FUN_overlay_11__0211ff5c - readable. matched: src/ov011/FUN_overlay_11__0211ff5c.c
/* Destruct a derived animation player and free its owned animation archive buffer. */
#define OV_SELF_0211FF5C
#include "psz_ov011.h"

void *CharCreate_AnimPlayerDtor(unsigned int *player_words)
{
    player_words[0] = OV_U32(g_CharCreate_AnimPlayerVtable);
    if (player_words[2809]) {
        psz_delete_array(OV_VPTR(player_words[2809]));
        player_words[2809] = 0;
    }
    return player_words;
}
