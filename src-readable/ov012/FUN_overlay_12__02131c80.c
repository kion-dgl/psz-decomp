// FUN_overlay_12__02131c80 - readable. matched: src/ov012/FUN_overlay_12__02131c80.c
/* Apply cell attribute patches across a list of (slot, cell) resource descriptors. */
#define OV_SELF_02131C80
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_PatchCellList(const unsigned char *records, int count)
{
    int i,j,handle;
    unsigned char *resource,*cells;
    if(!records)return;
    for(i=0;i<count;i++,records+=8) {
        handle=CityFacC_SpriteMgr_GetHandle(*OV012C_CS32PTR(records));
        if(G2dResMgr_IsSlotReady(G2dResMgr_GetInstance(),handle)) {
            resource=G2dResMgr_FindNode(G2dResMgr_GetInstance(),handle);
            if(resource) {
                cells=NNSi_G2dGetCellEntryPtr(*OV012C_VPPTR((resource+20)),*OV012C_CU16PTR((records+4)));
                if(cells)for(j=0;j<*OV012C_U16PTR(cells);j++) {
                    unsigned char *data=*OV012C_U8PPTR((cells+4));
                    unsigned short value=CityFacC_SpriteMgr_MergeCellAttr(records,*OV012C_U16PTR((data+6*j+4)));
                    data=*OV012C_U8PPTR((cells+4));
                    *OV012C_U16PTR((data+6*j+4))=value;
                }
                
            }
            
        }
        
    }
}
