// FUN_overlay_22__02198a3c - readable. matched: src/ov022/FUN_overlay_22__02198a3c.c
/* Position and toggle the ground shadow aura effect underneath the Humilias core. */
#define OV_SELF_02198A3C
#include "psz_ov022.h"

void BossMech_CoreUpdateShadowAura(int *self,int enabled)
{
    int *effect=(int *)self[20];
    if(effect) {
        if(enabled==1) {
            BossMechShadowFrame f;
            void *manager;
            f.position=*(BossMechVec3 *)(self+4);
            f.position.y=410;
            f.scale.x=16384;
            f.scale.y=4096;
            f.scale.z=16384;
            *(BossMechVec3 *)(effect+20)=f.scale;
            BOSSMECH_VEC3_AT(self[20], 0x5c)=f.position;
            manager=FieldHud_MinimapGetInstance();
            FieldHud_MinimapUpdateEntityDot(manager,f.position.x,f.position.z,*(int *)self[3]+1,1);
        } else
        {
            void *manager=FieldHud_MinimapGetInstance();
            FieldHud_MinimapClearGroupBSlot(manager,*(int *)self[3]+1);
        }
        effect=(int *)self[20];
        if(enabled)effect[57]&=~1;
        else effect[57]|=1;
    }
}
