// FUN_overlay_19__02198990 - readable. matched: src/ov019/FUN_overlay_19__02198990.c
/* Copy a 12-byte Dark Falz action command struct field-by-field. */
#define OV_SELF_02198990
#include "psz_ov019.h"

void *BossDarkFalz_CopyActionCmd(signed char *dst_cmd, const signed char *src_cmd)
{
    dst_cmd[0] = src_cmd[0];
    dst_cmd[1] = src_cmd[1];
    dst_cmd[2] = src_cmd[2];
    dst_cmd[3] = src_cmd[3];
    OV_U32_AT(dst_cmd, 4) = OV_U32_AT(src_cmd, 4);
    OV_U32_AT(dst_cmd, 8) = OV_U32_AT(src_cmd, 8);
    return dst_cmd;
}
