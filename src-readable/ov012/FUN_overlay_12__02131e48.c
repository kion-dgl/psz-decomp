// FUN_overlay_12__02131e48 - readable. matched: src/ov012/FUN_overlay_12__02131e48.c
/* Wait until the fade-in channel finishes, then invoke the task's ready hook. */
#define OV_SELF_02131E48
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_FacTask_WaitFadeIn(O_FUN_overlay_12__02131e48 *task_obj)
{
    int *cur_self=OV012C_S32PTR(task_obj);
    if(ScreenFade_IsChannelIdle(cur_self[12])){
        task_obj->v14();cur_self[11]=3;
    }
}

#ifdef __cplusplus
}
#endif
