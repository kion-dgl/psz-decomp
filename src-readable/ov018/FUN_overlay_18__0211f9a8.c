// FUN_overlay_18__0211f9a8 - readable. matched: src/ov018/FUN_overlay_18__0211f9a8.c
/* Synchronously load an animation resource file into a 32-byte-aligned heap buffer. */
#define OV_SELF_0211F9A8
#include "psz_ov018.h"

void WirelessMenu_AnimLoadFile(void *unused_player, const void *file_path, void **out_buf, int *out_size)
{
    int byte_count = 0;
    *out_buf = File_LoadSync(file_path, &byte_count, 32);
    *out_size = byte_count;
}
