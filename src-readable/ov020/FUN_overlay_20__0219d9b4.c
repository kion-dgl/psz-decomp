// FUN_overlay_20__0219d9b4 - readable. matched: src/ov020/FUN_overlay_20__0219d9b4.c
/* Start animation 6 and initialize stomp/bite counters from the command payload. */
#define OV_SELF_0219D9B4
#include "psz_ov020.h"

void BossReyburn_StompBiteEnter(int *p) {char *d=OV_CPTR(p[2])+48;StageEvent_StartTrack(OV_VPTR(p[1]),0,6,4096,10);p[4]=*OV_PTR(short *, (d+8))<<12;p[5]=g_BossReyburn_ZeroFxSym;p[6]=g_BossReyburn_ZeroFxSym;p[3]=0;p[7]=*OV_PTR(int *, (d+4));}
