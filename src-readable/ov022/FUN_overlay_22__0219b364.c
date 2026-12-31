// FUN_overlay_22__0219b364 - readable. matched: src/ov022/FUN_overlay_22__0219b364.c
/* Project Mobius joint 3 world coordinates onto the field HUD minimap entity dot. */
#define OV_SELF_0219B364
#include "psz_ov022.h"

void BossMech_MobiusUpdateMinimap(int *self)
{
    BossMechMinimapFrame f;
    void *child=G9Actor_GetModelSlot(OV_VPTR(self[1]),1);
    if(child) {
        int x,z;
        f.position=g_ZeroVec3Const;
        if(G10_ModelGetJointTransform(child,3,f.matrix43,f.matrix33)==1) {
            FbMem_ZeroBytes(&f.zero1,12);
            NITRO_V4_MtxMultVec43(&f.zero1,f.matrix43,&f.zero1);
            vec3_copy(&f.copy1,&f.zero1);
            f.position=f.copy1;
        }
        if(G10_ModelGetJointTransform(child,4,f.matrix43,f.matrix33)==1) {
            FbMem_ZeroBytes(&f.zero2,12);
            NITRO_V4_MtxMultVec43(&f.zero2,f.matrix43,&f.zero2);
            vec3_copy(&f.copy2,&f.zero2);
        }
        x=(int)((unsigned)f.position.x<<1);
        z=(int)((unsigned)f.position.z<<1);
        ColliderList_SetSlotParams(OV_VPTR(self[1]),6,(int)(((long long)x*2048+2048)>>12),(int)(((long long)z*2048+2048)>>12));
    }
}
