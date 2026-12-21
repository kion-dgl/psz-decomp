// FUN_overlay_12__02131cf4 - readable. matched: src/ov012/FUN_overlay_12__02131cf4.c
/* Apply cell attribute patches to a specific 2D resource handle from a descriptor table. */
#define OV_SELF_02131CF4
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_PatchCellsForHandle(const unsigned char *records, int handle, int count)
{
    int i, j;
    unsigned char *resource, *cells;
    if (!records) return;
    i = 0;
    if (count <= 0) return;
    for (; i < count; i++, records += 8) {
        if (G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(), handle)) {
            resource = G2dResMgr_FindNode(G2dResMgr_GetInstance(), handle);
            if (resource) {
                cells = NNSi_G2dGetCellEntryPtr(*OV012C_VPPTR((resource + 20)), *OV012C_CU16PTR((records + 4)));
                if (cells) {
                    for (j = 0; j < *OV012C_U16PTR(cells); j++) {
                        unsigned char *data = *OV012C_U8PPTR((cells + 4));
                        unsigned short value = CityFacC_SpriteMgr_MergeCellAttr(records, *OV012C_U16PTR((data + 6 * j + 4)));
                        data = *OV012C_U8PPTR((cells + 4));
                        *OV012C_U16PTR((data + 6 * j + 4))= value;
                    }
                }
            }
        }
    }
}
