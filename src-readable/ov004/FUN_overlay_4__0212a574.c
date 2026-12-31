// FUN_overlay_4__0212a574 - readable. matched: src/ov004/FUN_overlay_4__0212a574.c
/* Position the boss or quest warp portal indicator when unlocked in the current room. */
#define OV_SELF_0212A574
#include "psz_ov004.h"

void FieldHud_MinimapUpdateBossPortal(char *panel, const int *area_event)
{
    int city_kind = -1, xy[2];

    if (AreaKey_GetCityVariant(area_event, &city_kind) == 1) {
        if (city_kind && city_kind != 3) {
            if (OV004_ENUM_EQ(g_FieldHud_DifficultyState[2] >= 0) == 1 && StageCtrl_IsReady(CombatAudio_GetMgr()) == 1 && OV004_BIT_SET(g_FieldHud_MissionBannerFlags[0], 2) == 0) {
                if (OV_S32_AT(panel, 780) == 0) {
                    OV_S32_AT(panel, 780) = 1;
                    OV_U16_AT(panel, 764) = 80;
                    xy[0] = OV_S32_AT(panel, 784) << 12;
                    xy[1] = (OV_S32_AT(panel, 788) - 18) << 12;
                    G8Minimap_CopyBasePos(panel + 772, xy);
                }
            } else {
                G10_IconApplyDefaults(panel + 764);
                OV_S32_AT(panel, 780) = 0;
            }
        } else {
            G10_IconApplyDefaults(panel + 764);
            OV_S32_AT(panel, 780) = 0;
        }
    }
}
