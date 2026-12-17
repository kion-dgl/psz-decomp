// FUN_overlay_21__0219b75c - readable. matched: src/ov021/FUN_overlay_21__0219b75c.c
/* Start the tentacle emerge animation, show the model part, and spawn splash prop. */
#define OV_SELF_0219B75C
#include "psz_ov021.h"

void BossOctoDiablo_TentState01EmergeEnter(int *self) {
    void *owner; int *data = OV_PTR(int *, self[2]); int index; owner = OV_VPTR(self[1]); index = data[10]; if (data[4] == 0) StageEvent_StartTrack(owner, index, 22, 4096, 0); else if (data[4] == 1) StageEvent_StartTrack(owner, index, 43, 4096, 0); (OV_PTR(unsigned short *, data))[38] = (OV_PTR(unsigned short *, data))[39]; ModelPartList_SetPartVisible(owner, index, 1); BossOctoDiablo_SpawnScaledProp(owner, g_BossOctoDiablo_FxParam_021a13b0, data[2]);
}
