// FUN_overlay_20__02199fc4 - readable. matched: src/ov020/FUN_overlay_20__02199fc4.c
/* Copy a 48-byte BossReyburn AI action command structure field by field. */
#define OV_SELF_02199FC4
#include "psz_ov020.h"

void *BossReyburn_CommandCopy(signed char *dst_cmd, const signed char *src_cmd)
{
    dst_cmd[0] = src_cmd[0];
    dst_cmd[1] = src_cmd[1];
    dst_cmd[2] = src_cmd[2];
    dst_cmd[3] = src_cmd[3];
    OV_U32_AT(dst_cmd, 4) = *OV_PTR(const unsigned int *, src_cmd + 4);
    OV_PTR(unsigned short *, dst_cmd)[4] = OV_PTR(const unsigned short *, src_cmd)[4];
    OV_PTR(unsigned short *, dst_cmd)[5] = OV_PTR(const unsigned short *, src_cmd)[5];
    OV020_COPY4_AT(dst_cmd, 12) = OV020_CONST_COPY4_AT(src_cmd, 12);
    OV020_COPY8_AT(dst_cmd, 16) = OV020_CONST_COPY8_AT(src_cmd, 16);
    OV_PTR(unsigned short *, dst_cmd)[12] = OV_PTR(const unsigned short *, src_cmd)[12];
    OV_PTR(unsigned short *, dst_cmd)[13] = OV_PTR(const unsigned short *, src_cmd)[13];
    OV020_COPY4_AT(dst_cmd, 28) = OV020_CONST_COPY4_AT(src_cmd, 28);
    OV_PTR(unsigned short *, dst_cmd)[16] = OV_PTR(const unsigned short *, src_cmd)[16];
    OV_PTR(unsigned short *, dst_cmd)[17] = OV_PTR(const unsigned short *, src_cmd)[17];
    OV020_VEC3_AT(dst_cmd, 36) = OV020_CONST_VEC3_AT(src_cmd, 36);
    return dst_cmd;
}
