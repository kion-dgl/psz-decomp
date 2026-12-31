// FUN_overlay_12__02131de0 - readable. matched: src/ov012/FUN_overlay_12__02131de0.c
/* Dispatch facility task lifecycle phases (fade-in, fade-out, active input, and child render). */
#define OV_SELF_02131DE0
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_FacTask_Tick(O_FUN_overlay_12__02131de0 *task_obj)
{
    int *cur_self=OV012C_S32PTR(task_obj); O_FUN_overlay_12__02131de0 *child;
    switch((unsigned)cur_self[11]){
    case 1:CityFacC_FacTask_WaitFadeIn(cur_self);break;
    case 2:CityFacC_FacTask_WaitFadeOut(cur_self);break;
    case 3:CityFacC_FacTask_PollButtons(cur_self);break;
    case 0:cur_self[11]=3;break;
    }
    if(cur_self[13]!=-1){
        child=CityFacC_FacTask_FindChildById(cur_self[13],cur_self);
        if(child)child->v6();else cur_self[13]=-1;
    }
    if(!cur_self[14])task_obj->v6();
}

#ifdef __cplusplus
}
#endif
