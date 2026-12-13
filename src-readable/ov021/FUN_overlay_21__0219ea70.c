// FUN_overlay_21__0219ea70 - readable. matched: src/ov021/FUN_overlay_21__0219ea70.c
/* Initialize ink burst timers and projectile volley counters. */
#define OV_SELF_0219EA70
#include "psz_ov021.h"

void BossOctoDiablo_State17InkBurstEnter(unsigned int *p) {
    unsigned int *owner = OV_PTR(unsigned int *, p[1]), *child = OV_PTR(unsigned int *, p[2]);
    unsigned int a, b;
    int diff, i;
    p[5] = owner[59];
    (OV_PTR(unsigned short *, p))[8] = 0;
    a = child[48];
    b = child[34];
    p[7] = b;
    diff = (int)(b - a);
    if (diff < 0) diff += 8;
    owner[58] = diff > 4;
    for (i = 0; i < 2; i++) OV_PTR(unsigned int *, p[5] + i * 188)[100] = 11;
    p[6] = ~0U;
    p[3] = 1;
}
