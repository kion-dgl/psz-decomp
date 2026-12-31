// FUN_overlay_12__02131b10 - readable. matched: src/ov012/FUN_overlay_12__02131b10.c
/* Ensure the shared facility palette is loaded and load sprite bank slot index (0..7). */
#define OV_SELF_02131B10
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_LoadSlot(int index)
{
    Resource_02131b10 *ptr=g_CityFacC_SpriteMgrInst;
    if(ptr&&index>=0&&index<8) {
        CityFacC_SpriteMgr_LoadPalette(ptr);
        ptr=g_CityFacC_SpriteMgrInst;
        CityFacC_SpriteMgr_LoadAsset(OV012C_S32PTR((ptr->handles+index)),g_CityFacC_SpriteBankNames[index],ptr->word0);
    }
}
