// FUN_overlay_16__0211e640 - readable. matched: src/ov016/FUN_overlay_16__0211e640.c
/* Notify card/SDK init tag and initialize the Mobiclip decoder from a stream. */
#define OV_SELF_0211E640
#include "psz_ov016.h"

int MovieDecoder_OpenWithNotify(void *decoder, void *stream, unsigned int ring_count)
{
    AT1_CardNotifyInit(OV_VPTR(OV_U32(g_MoviePlayer_MobiclipTag)));
    return MovieDecoder_InitFromStream(decoder, stream, ring_count);
}
