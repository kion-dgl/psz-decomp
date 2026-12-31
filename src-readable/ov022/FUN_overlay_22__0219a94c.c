// FUN_overlay_22__0219a94c - readable. matched: src/ov022/FUN_overlay_22__0219a94c.c
/* Transform a local offset vector through a model joint matrix into world space. */
#define OV_SELF_0219A94C
#include "psz_ov022.h"

int BossMech_SubGetJointOffsetPos(unsigned char *self,int index,BossMechVec3 *out,BossMechVec3 *offset)
{
    int matrix[12],rotation[9];
    BossMechVec3 local,copy;
    void *component=G9Actor_GetModelSlot(*OV_PTR(void **, (self+4)),**(int **)(self+12));
    if(component&&G10_ModelGetJointTransform(component,index,matrix,rotation)==1) {
        local.x=offset->x;
        local.y=offset->y;
        local.z=offset->z;
        NITRO_V4_MtxMultVec43(&local,matrix,&local);
        vec3_copy(&copy,&local);
        *out=copy;
        return 1;
    }
    return 0;
}
