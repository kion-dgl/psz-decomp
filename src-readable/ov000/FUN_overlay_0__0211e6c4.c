// FUN_overlay_0__0211e6c4 - readable. matched: src/ov000/FUN_overlay_0__0211e6c4.c
/* Construct the title sequence controller, reset timers/handles, and construct both sprite pools. */
#define OV_SELF_0211E6C4
#define OV_BOOT_ARM_HELPERS
#include "psz_ov_boot.h"

void *TitleSeq_Ctor(char *seq)
{
    OV_S32_AT(seq, 0) = 0;
    OvBoot_ConstructArray(seq + 4, 2, 4, OvBoot_BgHolderCtor, OvBoot_BgHolderDtor);
    OvBoot_MemZero(seq + 12, 32);
    OV_S32_AT(seq, 44) = 0;
    OV_S32_AT(seq, 48) = 0;
    OV_S32_AT(seq, 52) = 0;
    OV_S32_AT(seq, 56) = 0;
    OV_S32_AT(seq, 60) = 0;
    OV_S32_AT(seq, 64) = 0;
    OV_S32_AT(seq, 68) = -1;
    OV_S32_AT(seq, 72) = 0;
    OV_S32_AT(seq, 76) = OvBoot_FloatToInt(OvBoot_FloatMul(0x3f000000, OvBoot_IntToFloat(393216)));
    OV_S32_AT(seq, 80) = 0;
    OV_S32_AT(seq, 84) = 0;
    OV_S32_AT(seq, 88) = 0;
    OV_S32_AT(seq, 92) = 0;
    OV_U16_AT(seq, 96) = 65535;
    OV_U16_AT(seq, 98) = 65535;
    OV_U16_AT(seq, 100) = 65535;
    OV_U16_AT(seq, 102) = 65535;
    OV_S32_AT(seq, 104) = 0;
    OvBoot_ConstructArray(seq + 108, 31, 32, TitleSeq_SpriteSlotCtor, TitleSeq_SpriteSlotDtor);
    OvBoot_ConstructArray(seq + 1100, 22, 32, TitleSeq_SpriteSlotCtor, TitleSeq_SpriteSlotDtor);
    return seq;
}
