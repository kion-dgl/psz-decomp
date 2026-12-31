// FUN_overlay_11__02123310 - readable. matched: src/ov011/FUN_overlay_11__02123310.c
/* Destruct the character name entry panel and destroy the soft keyboard singleton. */
#define OV_SELF_02123310
#include "psz_ov011.h"

void *CharCreate_NamePanelDtor(unsigned int *panel)
{
    panel[0] = OV_U32(g_CharCreate_NamePanelVtable);
    CharCreate_KbDestroy();
    return panel;
}
