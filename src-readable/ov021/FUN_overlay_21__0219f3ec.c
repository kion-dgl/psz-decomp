// FUN_overlay_21__0219f3ec - readable. matched: src/ov021/FUN_overlay_21__0219f3ec.c
/* Release dive-grab collider and effect handles on state exit. */
#define OV_SELF_0219F3EC
#include "psz_ov021.h"

void BossOctoDiablo_State07DiveGrabExit(int *self) { void *owner=OV_VPTR(self[1]);int *state=OV_PTR(int *, self[2]);int resource;if(self[6]!=-1){FieldHandleTable_ReleaseEntry(owner,self[6]);self[6]=-1;}resource=self[7];if(resource!=-1){ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(),resource);self[7]=-1;}Mem_FillZeroBytes(state+67,0,8);state[68]=-1; }
