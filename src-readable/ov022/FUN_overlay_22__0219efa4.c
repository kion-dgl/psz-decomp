// FUN_overlay_22__0219efa4 - readable. matched: src/ov022/FUN_overlay_22__0219efa4.c
/* Query a boss foot collider entry's world joint height for shadow/step checks. */
#define OV_SELF_0219EFA4
#include "psz_ov022.h"

void BossMech_ActorGetFootHeight(int *self,int index,int *output)
{
    int matrix43[12],matrix33[9];
    BossMechVec3 v;
    int *record;
    void *object;
    *output=4096;
    record=G9Actor_GetFootColEntry(self,index);
    if(record && record[2]==2) {
        object=G9Actor_GetModelSlot(self,record[3]);
        if(object && G10_ModelGetJointTransform(object,record[4],matrix43,matrix33)==1) {
            FbMem_ZeroBytes(&v,12);
            NITRO_V4_MtxMultVec43(&v,matrix43,&v);
            *output=v.y;
        }
    }
}
