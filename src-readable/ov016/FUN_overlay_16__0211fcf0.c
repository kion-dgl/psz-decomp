// FUN_overlay_16__0211fcf0 - readable. matched: src/ov016/FUN_overlay_16__0211fcf0.c
/* Register the fast-code arena pointer and 4-byte-aligned length, clearing the cached code pointer. */
#define OV_SELF_0211FCF0
#include "psz_ov016.h"

void MovieFastMem_SetCodeArena(unsigned int arena_addr, unsigned int arena_len)
{
    MovieFastMemPool *pool = &g_MovieFastMem_Pool;
    arena_len &= ~3u;
    pool->code_cur = OV_CPTR(arena_addr);
    pool->code_avail = arena_len;
    pool->code_buf = 0;
}
