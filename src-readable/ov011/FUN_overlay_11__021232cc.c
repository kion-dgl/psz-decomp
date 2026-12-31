// FUN_overlay_11__021232cc - readable. matched: src/ov011/FUN_overlay_11__021232cc.c
/* Construct the character name entry panel, initializing the soft keyboard and entering close-up camera. */
#define OV_SELF_021232CC
#include "psz_ov011.h"

void *CharCreate_NamePanelCtor(unsigned int *panel)
{
    int kb_cfg[2];
    void *preview;

    panel[0] = OV_U32(g_CharCreate_NamePanelVtable);
    panel[1] = 0;
    panel[2] = 0;
    kb_cfg[0] = 0;
    kb_cfg[1] = -1;
    kb_cfg[0] = 2;
    CharCreate_KbCreate(kb_cfg);
    CharCreate_KbSetTaggedName(CharCreate_KbGetInstance(), &g_CharCreate_Draft);
    preview = CharCreate_PreviewGetInstanceAlt();
    if (preview)
        CharCreate_PreviewEnterNameCamera(preview);
    return panel;
}
