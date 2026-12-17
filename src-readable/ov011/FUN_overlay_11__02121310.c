// FUN_overlay_11__02121310 - readable. matched: src/ov011/FUN_overlay_11__02121310.c
/* Allocate and construct the race and class selection panel. */
#define OV_SELF_02121310
#include "psz_ov011.h"

void *CharCreate_CreateRaceClassPanel(void)
{
    void *panel = psz_new(40);
    if (panel)
        return CharCreate_RaceClassCtor(panel);
    return panel;
}
