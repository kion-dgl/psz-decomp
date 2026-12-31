// FUN_overlay_16__0211e8ec - readable. matched: src/ov016/FUN_overlay_16__0211e8ec.c
/* Construct a Mobiclip decoder object by zeroing its ten pointer and buffer handle fields. */
#define OV_SELF_0211E8EC
#include "psz_ov016.h"

char *MovieDecoder_Ctor(char *decoder)
{
    OV_S32_AT(decoder, 0) = 0;
    OV_S32_AT(decoder, 92) = 0;
    OV_S32_AT(decoder, 96) = 0;
    OV_S32_AT(decoder, 104) = 0;
    OV_S32_AT(decoder, 108) = 0;
    OV_S32_AT(decoder, 112) = 0;
    OV_S32_AT(decoder, 116) = 0;
    OV_S32_AT(decoder, 100) = 0;
    OV_S32_AT(decoder, 88) = 0;
    OV_S32_AT(decoder, 148) = 0;
    return decoder;
}
