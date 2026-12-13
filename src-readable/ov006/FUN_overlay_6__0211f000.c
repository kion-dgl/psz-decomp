// FUN_overlay_6__0211f000 - readable. matched: src/ov006/FUN_overlay_6__0211f000.c
/* Script command: parse three decimal coordinates (Z, Y, X) as fx32 and teleport the actor. */
#include "psz_ov006.h"

void EndingCredits_CmdSetPos(char *script)
{
    int pos_fx[3], pos_y, pos_z;
    double scaled;

    if (MSL_AsciiToDouble(script + 224) > 0.0)
        scaled = 0.5 + 4096.0 * MSL_AsciiToDouble(script + 224);
    else
        scaled = 4096.0 * MSL_AsciiToDouble(script + 224) - 0.5;
    pos_z = OV_INT(scaled);
    if (MSL_AsciiToDouble(script + 160) > 0.0)
        scaled = 0.5 + 4096.0 * MSL_AsciiToDouble(script + 160);
    else
        scaled = 4096.0 * MSL_AsciiToDouble(script + 160) - 0.5;
    pos_y = OV_INT(scaled);
    if (MSL_AsciiToDouble(script + 96) > 0.0)
        scaled = 0.5 + 4096.0 * MSL_AsciiToDouble(script + 96);
    else
        scaled = 4096.0 * MSL_AsciiToDouble(script + 96) - 0.5;
    pos_fx[0] = OV_INT(scaled);
    pos_fx[1] = pos_y;
    pos_fx[2] = pos_z;
    PlayerActor_TeleportVec(OV_VPTR_AT(OV_PTR_AT(char *, script, 672), 752), pos_fx);
}
