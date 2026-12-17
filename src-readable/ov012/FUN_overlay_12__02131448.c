// FUN_overlay_12__02131448 - readable. matched: src/ov012/FUN_overlay_12__02131448.c
/* Dispatch title-reward updates between list browsing and save-write completion wait. */
#define OV_SELF_02131448
#include "psz_ov012_c.h"

void CityFacC_TitleReward_Update(unsigned char *self)
{
    switch(*OV012C_S32PTR((self+64))) {
        case 1:
        CityFacC_TitleReward_UpdateInput(self);
        break;
        case 2:
        CityFacC_TitleReward_WaitSaveDone(self);
        break;
    }
}
