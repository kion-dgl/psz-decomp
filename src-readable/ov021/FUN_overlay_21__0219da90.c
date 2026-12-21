// FUN_overlay_21__0219da90 - readable. matched: src/ov021/FUN_overlay_21__0219da90.c
/* Select difficulty-based slam animation track and start it on the boss actor. */
#define OV_SELF_0219DA90
#include "psz_ov021.h"

void BossOctoDiablo_State05SlamEnter(int *p) {int *c=OV_PTR(int *, p[1]);int mode;StageEvent_StartTrack(c,0,8,4096,0);p[3]=0;p[4]=0;p[5]=0;mode=StageQuest_GetDifficulty(c);if(!mode||c[53]==1)p[6]=0;else if(mode==1)p[6]=1;else if(mode==2)p[6]=2;else p[6]=0;}
