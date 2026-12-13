// FUN_overlay_6__0211f24c - readable. matched: src/ov006/FUN_overlay_6__0211f24c.c
/* Script command: start the credits roll with an optional parsed fx32 scroll speed (default 2.0). */
#define OV006_ARM_ATOF
#include "psz_ov006.h"

void EndingCredits_CmdStartCredits(char *script)
{
    if (OV_S8_AT(script, 96)) {
        double speed_scaled;

        if (MSL_AsciiToDouble(script + 96) > 0.0)
            speed_scaled = 0.5 + 4096.0 * MSL_AsciiToDouble(script + 96);
        else
            speed_scaled = 4096.0 * MSL_AsciiToDouble(script + 96) - 0.5;
        EndingCredits_StartRoll(OV_VPTR_AT(script, 672), OV_INT(speed_scaled));
    } else
        EndingCredits_StartRoll(OV_VPTR_AT(script, 672), OV006_CMD_DEFAULT_SCROLL_SPEED);
}
