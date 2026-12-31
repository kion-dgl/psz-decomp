// FUN_overlay_22__0219ab34 - readable. matched: src/ov022/FUN_overlay_22__0219ab34.c
/* Update shadow aura visibility, height scaling, and joint-tracked position. */
#define OV_SELF_0219AB34
#include "psz_ov022.h"

void BossMech_SubUpdateShadowAura(unsigned char *self,int show,int update,int use_cached)
{
    BossMechVec3 position;
    BossMechMat43 matrix;
    BossMechMat33 rotation;
    BossMechVec3 local,world,scale;
    void *component;
    int *config;
    unsigned char *effect;
    int index,factor,side;
    position=*(const BossMechVec3 *)(self+ 16);
    if (use_cached==0) {
        config=*(int **)(self+ 12);
        component=G9Actor_GetModelSlot(*OV_PTR(void **, (self+4)),config[0]);
        if (component) {
            config=*(int **)(self+ 12);
            if (G10_ModelGetJointTransform(component,config[3],&matrix,&rotation)==1) {
                FbMem_ZeroBytes(&local,12);
                NITRO_V4_MtxMultVec43(&local,&matrix,&local);
                vec3_copy(&world,&local);
                position=world;
            }
        }
    }
    index=**(int **)(self+ 12);
    if (update==1) FieldHud_MinimapUpdateEntityDot(FieldHud_MinimapGetInstance(),position.x,position.z,index+1,1);
    else FieldHud_MinimapClearGroupBSlot(FieldHud_MinimapGetInstance(),index+1);
    if (*OV_PTR(void **, (self+ 80))) {
        if (show==1) show=BossMech_SubIsInsideInnerArena(self,position.x,position.z);
        if (show==1 && position.y<0x19a) show=0;
        if (show==1) {
            factor=AT1_FX_Div(0x4000-position.y,0x3e66);
            if (factor<0) factor=0;
            if (factor>0x1000) factor=0x1000;
            side=(int)(((long long)factor*0x1800+ 2048)>>12)+ 10240;
            scale.x=side;scale.y=0x1000;scale.z=side;
            effect=*OV_PTR(unsigned char **, (self+ 80));
            *(BossMechVec3 *)(effect+ 80)=scale;
            position.y=0x19a;
            effect=*OV_PTR(unsigned char **, (self+ 80));
            *(BossMechVec3 *)(effect+ 92)=position;
        }
        effect=*OV_PTR(unsigned char **, (self+ 80));
        if (show) *OV_PTR(unsigned int *, (effect+ 228))&=~1u;
        else *OV_PTR(unsigned int *, (effect+ 228))|=1;
    }
}
