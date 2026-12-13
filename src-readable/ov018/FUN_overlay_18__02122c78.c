// FUN_overlay_18__02122c78 - readable. matched: src/ov018/FUN_overlay_18__02122c78.c
/* Deleting destructor for the confirmation panel. */
#define OV_SELF_02122C78
#include "psz_ov018.h"

char *WirelessMenu_ConfirmPanelDelDtor(char *panel)
{
    SubBgMenu_DtorB(panel);
    psz_delete(panel);
    return panel;
}
