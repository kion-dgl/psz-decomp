// FUN_overlay_12__021216a8 - readable. matched: src/ov012/FUN_overlay_12__021216a8.c
/* Draw the guild counter header icons and quest detail canvas. */
#define OV_SELF_021216A8
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_GuildSceneDraw(CityFacA_BigObj_021216A8 *p) {
    int inhibited = 1;
    if ((p->flags & 1) == 0)
        inhibited = 0;
    if (!inhibited) {
        CityFacA_QuestListDrawHeaderIcons(&p->view1);
        CityFacA_QuestDetailCanvasDraw(&p->view2, p->arg);
    }
}
#ifdef __cplusplus
}
#endif
