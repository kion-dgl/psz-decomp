// FUN_overlay_21__0219b65c - readable. matched: src/ov021/FUN_overlay_21__0219b65c.c
/* Compute the tentacle's combined world yaw from its owner and local angles. */
#define OV_SELF_0219B65C
#include "psz_ov021.h"

unsigned short BossOctoDiablo_TentacleGetWorldYaw(char *p) {
    char *owner = OV_PTR_AT(char *, p, 4);
    unsigned short a = OV_U16_AT(p, 0x50);
    unsigned short b = OV_U16_AT(p, 0x4c);
    unsigned short c = OV_U16_AT(owner, 0x108);
    unsigned short value = b + c + a;
    if (OV_U32_AT(owner, 0xd4) == 1) 
        value -= BOSS_OCTO_ANGLE_HALF;
    return value;
}
