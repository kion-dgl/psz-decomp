// FUN_overlay_16__0211fd10 - readable. matched: src/ov016/FUN_overlay_16__0211fd10.c
/* Register the fast-data arena pointer and 4-byte-aligned size, clearing all cached LUT pointers. */
#define OV_SELF_0211FD10
#include "psz_ov016.h"

void MovieFastMem_SetDataArena(unsigned int arena_addr, unsigned int arena_size)
{
    MovieFastMemPool *pool = &g_MovieFastMem_Pool;
    arena_size &= ~3u;
    pool->data_cur = OV_CPTR(arena_addr);
    pool->data_avail = arena_size;
    pool->codec_lut = 0;
    pool->yuv_lut = 0;
    pool->filter_lut = 0;
}
