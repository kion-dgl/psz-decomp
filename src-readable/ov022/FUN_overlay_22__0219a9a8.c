// FUN_overlay_22__0219a9a8 - readable. matched: src/ov022/FUN_overlay_22__0219a9a8.c
/* Query a model joint's world position and forward yaw angle. */
#define OV_SELF_0219A9A8
#include "psz_ov022.h"

int BossMech_SubGetJointPosYaw(unsigned char *self,int index,BossMechVec3 *out,unsigned short *angle)
{
    BossMechMat43 m;
    BossMechMat33 r;
    BossMechVec3 position,forward,b,a;
    void *component=G9Actor_GetModelSlot(*OV_PTR(void **, (self+4)),**(int **)(self+12));
    if(component&&G10_ModelGetJointTransform(component,index,&m,&r)==1) {
        FbMem_ZeroBytes(&position,12);
        NITRO_V4_MtxMultVec43(&position,&m,&position);
        vec3_copy(&a,&position);
        *out=a;
        forward=*(BossMechVec3 *)((unsigned int)g_BossMech_UnitForwardAxis);
        FbMtx33_MultVec(&forward,&r,&forward);
        vec3_copy(&b,&forward);
        *angle=(unsigned short)(16384-AT1_FX_Atan2Idx(b.z,b.x));
        return 1;
    }
    return 0;
}
