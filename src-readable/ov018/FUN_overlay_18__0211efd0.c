// FUN_overlay_18__0211efd0 - readable. matched: src/ov018/FUN_overlay_18__0211efd0.c
/* Construct the name-entry panel, create the soft keyboard, and switch the 3D stage camera. */
#define OV_SELF_0211EFD0
#include "psz_ov018.h"

void *WirelessMenu_NamePanelCtor(int *panel)
{
    int kb_cfg[2];
    void *stage;
    panel[0] = OV_U32(g_WirelessMenu_NamePanelVtable);
    panel[1] = 0;
    panel[2] = 0;
    kb_cfg[0] = 0;
    kb_cfg[1] = -1;
    kb_cfg[0] = 0;
    WirelessMenu_KbCreate(kb_cfg);
    WirelessMenu_KbSetTaggedName(WirelessMenu_KbGetInstance(), &g_WirelessMenu_DraftProfile);
    stage = WirelessMenu_StageGetInstanceB();
    if (stage)
        WirelessMenu_StageEnterNameView(stage);
    return panel;
}
