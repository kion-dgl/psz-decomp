// FUN_overlay_16__0211e758 - readable. matched: src/ov016/FUN_overlay_16__0211e758.c
/* Destroy and free a Mobiclip movie decoder instance when non-null. */
#define OV_SELF_0211E758
#include "psz_ov016.h"

void MovieDecoder_Destroy(void *decoder)
{
    if (decoder)
        if (decoder) {
            MovieDecoder_Dtor(decoder);
            MovieDecoder_Free(decoder);
        }
}
