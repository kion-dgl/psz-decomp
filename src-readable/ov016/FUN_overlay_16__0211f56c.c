// FUN_overlay_16__0211f56c - readable. matched: src/ov016/FUN_overlay_16__0211f56c.c
/* Bind an open FSFile to a MovieStream, compute length and initial position, and clear async flag. */
#define OV_SELF_0211F56C
#include "psz_ov016.h"

int MovieStream_AttachFile(unsigned int *stream_words, unsigned int *fs_file)
{
    stream_words[3] = OV_U32(fs_file);
    stream_words[1] = fs_file[10] - fs_file[9];
    fs_file = OV_PTR(unsigned int *, stream_words[3]);
    stream_words[2] = fs_file[11] - fs_file[9];
    OV_U8_AT(stream_words, 16) = 0;
    return 1;
}
