// FUN_overlay_16__0211e8c0 - readable. matched: src/ov016/FUN_overlay_16__0211e8c0.c
/* Delete the stream/decoder receiver via psz_delete and return the receiver pointer. */
#define OV_SELF_0211E8C0
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void *MovieDecoder_DeleteSelf(void *receiver)
{
    psz_delete(receiver);
    return receiver;
}
