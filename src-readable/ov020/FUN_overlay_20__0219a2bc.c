// FUN_overlay_20__0219a2bc - readable. matched: src/ov020/FUN_overlay_20__0219a2bc.c
/* Choose a ranged or special attack command when the cooldown action timer expires. */
#define OV_SELF_0219A2BC
#include "psz_ov020.h"

void BossReyburn_AiPickCooldownAction(unsigned int *p, signed char *out)
{
    unsigned char *actor = OV_U8PTR(p[1]);
    switch (FieldRand_Mod(4)) {
    case 0:
        out[0] |= 1;
        out[0] |= 4;
        out[1] = 6;
        *OV_PTR(unsigned short *, (out + 34)) = 546;
        *OV_PTR(unsigned short *, (out + 32)) = 90;
        if OV020_ENUM_RAW((*OV_PTR(unsigned int *, (actor + 236)) & 64) != 0) {
            if (FieldRand_Mod(2) == 0) {
                out[1] = 15;
                out[18] = 1;
                out[19] = 1;
                out[17] = 1;
            } else {
                out[18] = 3;
                out[16] = 1;
            }
        } else if (FieldRand_Mod(2) == 0)
            out[18] = 1;
        else {
            out[16] = 1;
            out[18] = 1;
        }
        break;
    case 1:
        if (!OV020_ENUM_RAW((*OV_PTR(unsigned int *, (actor + 236)) & 128))) {
            out[0] |= 1;
            out[0] |= 4;
            out[1] = 5;
            *OV_PTR(unsigned short *, (out + 34)) = 455;
            *OV_PTR(unsigned short *, (out + 32)) = 90;
            out[12] = 2;
            out[13] = 1;
        }
        break;
    case 2:
        out[0] |= 1;
        out[0] |= 4;
        *OV_PTR(unsigned short *, (out + 34)) = 546;
        *OV_PTR(unsigned short *, (out + 32)) = 90;
        *OV_PTR(unsigned short *, (out + 24)) = 150;
        if OV020_ENUM_RAW((*OV_PTR(unsigned int *, (actor + 236)) & 64) != 0) {
            out[1] = 13;
            out[16] = FieldRand_Mod(2);
            out[18] = 1;
        } else
            out[1] = 7;
        break;
    case 3:
        out[0] |= 1;
        out[0] |= 4;
        out[1] = 3;
        break;
    }
}
