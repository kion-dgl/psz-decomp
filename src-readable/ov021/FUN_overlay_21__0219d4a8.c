// FUN_overlay_21__0219d4a8 - readable. matched: src/ov021/FUN_overlay_21__0219d4a8.c
/* Disable tentacle hit flags and start its defeat animation track. */
#define OV_SELF_0219D4A8
#include "psz_ov021.h"

void BossOctoDiablo_TentState11DefeatEnter(int *p) {
    int *c, *parent = OV_PTR(int *, p[2]); int second; p[3] = parent[10]; c = OV_PTR(int *, p[1]); if (parent[4] == 0) StageEvent_StartTrack(c, p[3], 24, 4096, 10); else if (parent[4] == 1) StageEvent_StartTrack(c, p[3], 45, 4096, 10); second = parent[12]; G9EnemyPart_SetHitFlag(c, parent[11], 0); G9EnemyPart_SetHitFlag(c, second, 0);
}
