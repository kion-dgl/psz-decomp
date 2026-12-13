// FUN_overlay_18__02122c6c - readable. matched: src/ov018/FUN_overlay_18__02122c6c.c
/* Destroy the confirmation panel via its SubBgMenu base destructor. */
#define OV_SELF_02122C6C
#include "psz_ov018.h"

char *WirelessMenu_ConfirmPanelDtor(char *panel)
{
    SubBgMenu_DtorB(panel);
    return panel;
}
