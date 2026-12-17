// FUN_overlay_20__021980c8 - readable. matched: src/ov020/FUN_overlay_20__021980c8.c
/* Tick all five sub-controllers, wind pushback, visibility locks, and joint hitbox flags. */
#define OV_SELF_021980C8
#include "psz_ov020.h"

void BossReyburn_ActorUpdate(unsigned char *actor)
{
    BossReyburnMat43 matrix;
    int value,scale,component_id,enabled;
    void *component;
    BossReyburn_FlightCtrlUpdate(actor);
    BossReyburn_FireballPoolUpdate(actor);
    BossReyburn_FlamePillarPoolUpdate(actor);
    BossReyburn_MeteorCtrlUpdate(actor);
    BossReyburn_ShockwaveCtrlUpdate(actor);
    BossReyburn_UpdateWindPushback(actor);
    if ((*OV_PTR(unsigned int *, (actor+ 236))&0x200)) {
        if (G10_FloorCheckValid(actor+ 56,0x100)) {
            *OV_PTR(unsigned int *, (actor+ 236))|=8;
            StageActor_UnlockFxBit(actor,1);
            if (ActorQuery_GetDistanceFx(&value,G8NetMode_GetLocalSlot(g_BossReyburn_GameConfig),*OV_PTR(int *, (actor+ 12)))) {
                if (value<0x14000) {
                    scale=AT1_FX_Div(value,0x14000);
                    scale=(int)(((long long)scale*0x19a+ 2048)>>12)+ 205;
                } else scale=0x267;
                *OV_PTR(int *, (actor+ 208))=scale;
            }
        } else {
            *OV_PTR(unsigned int *, (actor+ 236))&=~8u;
            StageActor_LockFxBit(actor,1);
        }
    }
    if ((*OV_PTR(unsigned int *, (actor+ 236))&0x100)) {
        component=G9Actor_GetModelSlot(actor,0);
        if (G10_ModelGetJointTransform(component,12,&matrix,0)) {
            enabled= OV_BOOL_TEST(matrix.v[10]<0x2c00);
            component_id=(*OV_PTR(unsigned int *, (actor+ 236))&0x80?1:0)!=0?2:1;
            G9EnemyPart_SetHitFlag(actor,component_id,enabled);
        }
        if (G10_ModelGetJointTransform(component,18,&matrix,0)) {
            enabled= OV_BOOL_TEST(matrix.v[10]<0x2c00);
            G9EnemyPart_SetHitFlag(actor,3,enabled);
        }
        enabled= OV_BOOL_TEST(*OV_PTR(int *, (actor+ 60))+ 4096<0x2c00);
        G9EnemyPart_SetHitFlag(actor,0,enabled);
    }
}
