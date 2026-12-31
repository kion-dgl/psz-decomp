// FUN_overlay_12__0211ffac - readable. matched: src/ov012/FUN_overlay_12__0211ffac.c
/* Animate and submit the up/down scroll indicator arrows for the quest list. */
#define OV_SELF_0211FFAC
#define OV012A_V_VEC16_ZERO_2
#define OV012A_V_G8MINIMAP_COPYBASEPOS_2
#define OV012A_V_G10_ICONAPPLYDEFAULTS_2
#define OV012A_V_SUBHUDSPRITE_SUBMIT_2
#define OV012A_V_CITYFACA_SHAREDRES_GETHANDLE_1
#include "psz_ov012_a.h"

void CityFacA_QuestListDrawScrollArrows(char *self)
{
    unsigned handle, first, second, value;
    CityFacA_Draw_0211FFAC b, a;
    CityFacA_Positions_0211FFAC pa, pb;

    if (OV012A_DEREF_S32(self + 3020) <= OV012A_DEREF_S32(self + 3024))
        return;
    handle = CityFacA_SharedRes_GetHandle(7);
    first = 0;
    second = 0;
    value = OV012A_DEREF_U32(self + 28);
    if (value < 20 &&OV012A_IS_NZ(value)) {
        value++;
        second = 1;
        OV012A_DEREF_U32(self + 28) = value;
        if (value >= 13) {
            OV012A_DEREF_U32(self + 28) = 0;
            second = 0;
        }
    } else if (value >= 20) {
        value = OV012A_VOL_DEREF_U32(self + 28) + 1;
        first = 1;
        OV012A_DEREF_U32(self + 28) = value;
        if (value >= 23) {
            first = 0;
            OV012A_DEREF_U32(self + 28) = 0;
        }
    }
    vec16_zero(&a);
    vec16_zero(&b);
    G10_IconApplyDefaults(&a);
    G10_IconApplyDefaults(&b);
    a.glyph = 5;
    b.glyph = 6;
    pa = g_CityFacA_ScrollUpArrowPos;
    pb = g_CityFacA_ScrollDownArrowPos;
    G8Minimap_CopyBasePos(&a.pos, &pa.points[second]);
    G8Minimap_CopyBasePos(&b.pos, &pb.points[first]);
    SubHudSprite_Submit(&a, handle);
    SubHudSprite_Submit(&b, handle);
}
