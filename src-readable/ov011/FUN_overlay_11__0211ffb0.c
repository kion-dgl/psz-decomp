// FUN_overlay_11__0211ffb0 - readable. matched: src/ov011/FUN_overlay_11__0211ffb0.c
/* Load an animation asset file synchronously with 32-byte alignment and output its buffer and size. */
#define OV_SELF_0211FFB0
#include "psz_ov011.h"

void CharCreate_AnimLoadFile(void *player_unused, const void *file_path, void **out_buf, unsigned int *out_size)
{
    unsigned int byte_count = 0;
    *out_buf = File_LoadSync(file_path, &byte_count, 32);
    *out_size = byte_count;
}
