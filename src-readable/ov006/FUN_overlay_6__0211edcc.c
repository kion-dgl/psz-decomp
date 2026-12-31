// FUN_overlay_6__0211edcc - readable. matched: src/ov006/FUN_overlay_6__0211edcc.c
/* Look up an ending script command name in the 18-entry command table, returning 1..18 or 0. */
#include "psz_ov006.h"

int EndingCredits_LookupCommand(void *script, const char *cmd_name)
{
    if (cmd_name) {
        int cmd_idx;

        for (cmd_idx = 1; cmd_idx < 19; cmd_idx++)
            if (!G10_StrCmp(cmd_name, g_EndingCredits_CommandNames[cmd_idx]))
                break;
        if (cmd_idx == 19)
            return 0;
        return cmd_idx;
    }
    return 0;
}
