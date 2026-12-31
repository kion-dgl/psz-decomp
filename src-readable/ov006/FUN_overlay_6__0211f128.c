// FUN_overlay_6__0211f128 - readable. matched: src/ov006/FUN_overlay_6__0211f128.c
/* Script command: parse yaw degrees as fx32, convert to 16-bit angle index, and rotate actor. */
#pragma opt_propagation off
#include "psz_ov006.h"

void EndingCredits_CmdSetYaw(char *script)
{
    int deg_fx = OV_INT((MSL_AsciiToDouble(script + 96) > 0.0)
        ? (0.5 + 4096.0 * MSL_AsciiToDouble(script + 96))
        : (4096.0 * MSL_AsciiToDouble(script + 96) - 0.5));
    unsigned short yaw_idx = OV_U16((OV_S64(deg_fx) * OV006_DEG_TO_IDX_MUL + OV006_DEG_TO_IDX_ROUND) >> OV006_DEG_TO_IDX_SHIFT);

    Participant_SetState(OV_VPTR_AT(OV_PTR_AT(char *, script, 672), 752), yaw_idx);
}
