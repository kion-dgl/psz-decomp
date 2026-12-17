// FUN_overlay_14__02121208 - readable. matched: src/ov014/FUN_overlay_14__02121208.c
/* Allocate and construct a 16-byte main mode select panel instance. */
#define OV_SELF_02121208
#include "psz_ov014.h"

void *MainMenu_ModeSelectCreate(int option)
{
    void *panel = psz_new(16);
    if (panel)
        panel = MainMenu_ModeSelectCtor(panel, option);
    return panel;
}
