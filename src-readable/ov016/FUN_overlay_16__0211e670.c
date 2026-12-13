// FUN_overlay_16__0211e670 - readable. matched: src/ov016/FUN_overlay_16__0211e670.c
/* Allocate a file stream and Mobiclip movie decoder, bind the FSFile, and open playback. */
#define OV_SELF_0211E670
#include "psz_ov016.h"

#ifdef __cplusplus
extern "C" {
#endif

void *MovieDecoder_CreateFromFile(void *file, unsigned int ring_count)
{
    MovieStream *file_stream = OV_PTR(MovieStream *, MovieStream_Alloc(20));
    MovieDecoderDeleter *decoder;
    if (file_stream) {
        file_stream->vtable = &g_MovieStream_BaseVtable;
        file_stream->length = 0;
        file_stream->position = 0;
        file_stream->vtable = &g_MovieStream_FileVtable;
    }
    if (!file_stream)
        return 0;
    if (!MovieStream_AttachFile(file_stream, file)) {
        if (file_stream)
            OV_PTR(MovieStreamBaseObj *, file_stream)->destroy();
        return 0;
    }
    decoder = OV_PTR(MovieDecoderDeleter *, MovieDecoder_Alloc(212));
    if (decoder)
        decoder = OV_PTR(MovieDecoderDeleter *, MovieDecoder_Ctor(decoder));
    if (!MovieDecoder_OpenWithNotify(decoder, file_stream, ring_count)) {
        if (decoder)
            delete decoder;
        return 0;
    }
    return decoder;
}

#ifdef __cplusplus
}
#endif
