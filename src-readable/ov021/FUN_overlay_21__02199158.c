// FUN_overlay_21__02199158 - readable. matched: src/ov021/FUN_overlay_21__02199158.c
/* Return whether all four active tentacles without the bypass flag are ready. */
#define OV_SELF_02199158
#include "psz_ov021.h"

int BossOctoDiablo_AreTentaclesReady(void **p) {int i;for(i=0;i<4;i++){unsigned int *r=(unsigned int *)(OV_CPTR(p[59])+i*188);if(!r[9] && r[5]!=~0U && r[5]!=12 && !r[32])return 0;}return 1;}
