// FUN_overlay_10__0211e734 - readable. matched: src/ov010/FUN_overlay_10__0211e734.c
/* Destroy all allocated key grids and character-map descriptors across the 6 keyboard pages. */
#define OV_SELF_0211E734
#include "psz_ov010.h"

struct KbKeyGridNode {
    inline ~KbKeyGridNode() { WifiMenu_KbKeyGrid_Dtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct KbCharMapNode {
    inline ~KbCharMapNode() { return; }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

struct KbTablesLayout {
    KbKeyGridNode *keyGrids[6];
    KbCharMapNode *charMaps[6][4];
};

#ifdef __cplusplus
extern "C" {
#endif
KbTablesLayout *WifiMenu_KbTables_Dtor(KbTablesLayout *tables)
{
    for (int page = 0; page < 6; page++) {
        if (tables->keyGrids[page]) {
            delete tables->keyGrids[page];
            tables->keyGrids[page] = 0;
        }
        for (int variantIdx = 0; variantIdx < 4; variantIdx++) {
            if (tables->charMaps[page][variantIdx]) {
                delete tables->charMaps[page][variantIdx];
                tables->charMaps[page][variantIdx] = 0;
            }
        }
    }
    return tables;
}
#ifdef __cplusplus
}
#endif
