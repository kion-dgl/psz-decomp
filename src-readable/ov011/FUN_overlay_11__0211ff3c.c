// FUN_overlay_11__0211ff3c - readable. matched: src/ov011/FUN_overlay_11__0211ff3c.c
/* Construct a derived animation player, installing its vtable and clearing its archive buffer pointer. */
#define OV_SELF_0211FF3C
#include "psz_ov011.h"

void *CharCreate_AnimPlayerCtor(char *player)
{
    CharCreate_AnimBaseCtor(player);
    OV_VPTR_AT(player, 0) = g_CharCreate_AnimPlayerVtable;
    OV_VPTR_AT(player, 0x2be4) = 0;
    return player;
}
