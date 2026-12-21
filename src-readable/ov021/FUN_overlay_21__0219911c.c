// FUN_overlay_21__0219911c - readable. matched: src/ov021/FUN_overlay_21__0219911c.c
/* Return whether all four active tentacles not in the given mode are ready. */
#define OV_SELF_0219911C
#include "psz_ov021.h"

int BossOctoDiablo_AreTentaclesReadyExcept(void **p,unsigned int mode) {int i;for(i=0;i<4;i++){unsigned int *r=(unsigned int *)(OV_CPTR(p[59])+i*188);if(mode!=r[7] && r[5]!=~0U && r[5]!=12 && !r[32])return 0;}return 1;}
