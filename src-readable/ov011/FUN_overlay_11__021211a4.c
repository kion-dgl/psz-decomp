// FUN_overlay_11__021211a4 - readable. matched: src/ov011/FUN_overlay_11__021211a4.c
/* Deleting destructor for the base 2D-in-3D animation player. */
#define OV_SELF_021211A4
#include "psz_ov011.h"

char *CharCreate_AnimBaseDelDtor(char *player)
{
    psz_delete(player);
    return player;
}
