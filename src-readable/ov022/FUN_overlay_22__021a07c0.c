// FUN_overlay_22__021a07c0 - readable. matched: src/ov022/FUN_overlay_22__021a07c0.c
/* Start the Chaos & Mobius defeat cutscene, rebuilding parts and playing tracks 8/9. */
#define OV_SELF_021A07C0
#include "psz_ov022.h"

void BossMech_DefeatTwinEnter(void *unused,void *actor,void **owner)
{
    char *component=g_StageCameraMgr;
    if(component) {
        component=*(char **)(component+ 88);
        if(component)BOSSMECH_VCALL1_INT(component, 22, 6);
    }
    ModelPartList_RebuildSlotsV5(actor);
    BossMech_SubSetTransform(owner[14],&g_ZeroVec3Const,0,0,0);
    BossMech_SubSetVisible(owner[14],1);
    BossMech_SubSetHitFlags(owner[14],0);
    BossMech_SubPlayAnim(owner[14],8);
    BossMech_SubSetTransform(owner[13],&g_ZeroVec3Const,0,0,0);
    BossMech_SubSetVisible(owner[13],1);
    BossMech_SubSetHitFlags(owner[13],0);
    BossMech_SubPlayAnim(owner[13],9);
    BossMech_SubSetVisible(owner[12],0);
    BossMech_SubSetHitFlags(owner[12],0);
}
