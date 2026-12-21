// FUN_overlay_22__021989ec - readable. matched: src/ov022/FUN_overlay_22__021989ec.c
/* Enable or disable hit flags across the Humilias core body part indices. */
#define OV_SELF_021989EC
#include "psz_ov022.h"

void BossMech_CoreSetPartHitMask(unsigned char *self,int active,int variant)
{
    if(active==1) {
        if(variant==1) {
            G9EnemyPart_SetHitFlag(*OV_PTR(void **, (self+4)),7,0);
            G9EnemyPart_SetHitFlag(*OV_PTR(void **, (self+4)),8,0);
            G9EnemyPart_SetHitFlag(*OV_PTR(void **, (self+4)),9,0);
            G9EnemyPart_SetHitFlag(*OV_PTR(void **, (self+4)),10,1);
            G9EnemyPart_SetHitFlag(*OV_PTR(void **, (self+4)),11,1);
        } else
        BossMech_SubSetHitFlags(self,1);
    } else
    BossMech_SubSetHitFlags(self,0);
}
