// FUN_overlay_19__0219b094 - readable. matched: src/ov019/FUN_overlay_19__0219b094.c
/* Copy a 12-byte Dark Falz AI action command record. */
#define OV_SELF_0219B094
#include "psz_ov019.h"

void *BossDarkFalz_AiCopyCmd(signed char *dst_cmd, const signed char *src_cmd)
{
    dst_cmd[0] = src_cmd[0];
    dst_cmd[1] = src_cmd[1];
    dst_cmd[2] = src_cmd[2];
    dst_cmd[3] = src_cmd[3];
    OV_U32_AT(dst_cmd, 4) = OV_U32_AT(src_cmd, 4);
    OV_U32_AT(dst_cmd, 8) = OV_U32_AT(src_cmd, 8);
    return dst_cmd;
}
