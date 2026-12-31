// FUN_overlay_10__0212104c - readable. matched: src/ov010/FUN_overlay_10__0212104c.c
/* Return nonzero if any local or friend roster entry has been modified since entry. */
#define OV_SELF_0212104C
#include "psz_ov010.h"

int WifiMenu_IsRosterDirty(void)
{
    return g_WifiMenu_Controller.rosterDirty != 0;
}
