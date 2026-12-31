// FUN_overlay_21__0219d500 - readable. matched: src/ov021/FUN_overlay_21__0219d500.c
/* Play spatial defeat audio when the tentacle defeat animation finishes. */
#define OV_SELF_0219D500
#include "psz_ov021.h"

void BossOctoDiablo_TentState11DefeatUpdate(int *p) {
    void *c = OV_VPTR(p[1]);
    int *s = OV_PTR(int *, p[2]);
    BossOctoVec3 pos = OV021_VEC_AT(s, 96);
    short xy[2];
    SubHud_CalcSpatialAudio(xy, SubHud_GetGlobalContext(), &pos, 1);
    AudioMgr_PlayStreamSlot(26, 16, xy[0], xy[1], 4);
    if (StageEvent_IsTrackEmpty(c, p[3])) s[6] = -1;
}
