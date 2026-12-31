// FUN_overlay_20__0219e7b4 - readable. matched: src/ov020/FUN_overlay_20__0219e7b4.c
/* Release active shockwave collider/effect handles and free the controller. */
#define OV_SELF_0219E7B4
#include "psz_ov020.h"

void BossReyburn_ShockwaveCtrlFree(unsigned int *p) {if(p[57]){ColliderPool_ReleaseSlot(p,(OV_PTR(int *, p[57]))[0]);FieldHandleTable_ReleaseEntry(p,(OV_PTR(int *, p[57]))[1]);psz_delete(OV_VPTR(p[57]));p[57]=0;}}
