// FUN_overlay_20__02199c10 - readable. matched: src/ov020/FUN_overlay_20__02199c10.c
/* Bind the AI host to its Reyburn actor and cache HP stagger thresholds. */
#define OV_SELF_02199C10
#include "psz_ov020.h"

void BossReyburn_AiHostBindOwner(int *self,int *owner) { short *record;StageStateCtrl_BindOwner(self,owner);record=EnemyResourceCache_GetHeaderParam(g_BossReyburn_EnemyResCache,**OV_PTR(signed char **, owner[5]));self[37]=(int)(((long long)*record*819+2048)>>12);self[38]=(int)(((long long)*record*1638+2048)>>12);self[39]=0;self[40]=0;self[48]=(g_BossReyburn_StageContext)[63]; }
