// FUN_overlay_14__02121234 - readable. matched: src/ov014/FUN_overlay_14__02121234.c
/* Allocate and construct a 236-byte character selection panel instance. */
#define OV_SELF_02121234
#include "psz_ov014.h"

void *MainMenu_CharSelectCreate(int option)
{
    void *panel = psz_new(236);
    if (panel)
        panel = MainMenu_CharSelectCtor(panel, option);
    return panel;
}
