// FUN_overlay_11__02123324 - readable. matched: src/ov011/FUN_overlay_11__02123324.c
/* Deleting destructor for the character name entry panel. */
#define OV_SELF_02123324
#include "psz_ov011.h"

void *CharCreate_NamePanelDelDtor(unsigned int *panel)
{
    panel[0] = OV_U32(g_CharCreate_NamePanelVtable);
    CharCreate_KbDestroy();
    psz_delete(panel);
    return panel;
}
