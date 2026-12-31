// FUN_overlay_15__02135b14 - readable. matched: src/ov015/FUN_overlay_15__02135b14.c
/* Allocate an OAM sprite for a cell asset and copy its cell descriptors. */
#define OV_SELF_02135B14
#include "psz_ov015_b.h"

void *WifiPlayB_CreateCellSprite(int bank, int index, unsigned int config) {
    void *sprite=WifiPlayB_AllocOamSprite(bank, (OV015B_U16PPTR((OV015B_SYM_U32_0(g_WifiPlayB_CellBanks))))[bank][index*4], config);
    WifiPlayB_CopyCellToOam(bank, index, WifiPlayB_GetSpriteOamEntry(sprite, 0));
    return sprite;
}
