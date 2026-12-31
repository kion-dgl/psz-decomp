// FUN_overlay_12__0212eb90 - readable. matched: src/ov012/FUN_overlay_12__0212eb90.c
/* Draw the selected quest's client portrait, title, and description on sub-screen. */
#define OV_SELF_0212EB90
#include "psz_ov012_b.h"

void CityFacB_QuestPreview_DrawDetail(int *self, int id, int kind)
{
    signed char *entry = G8MissionDB_FindRow(CombatAudio_GetMgr(), id, kind);
    int icon;
    Draw sprite;

    if (!entry) {
        self[2] = -1;
        CityFacB_TextMgr_ClearSub();
        return;
    }
    icon = entry[0x34] - 1;
    if (id != self[2]) {
        const char *desc, *title, *ptr;
        int i, width;

        self[2] = id;
        CityFacB_TextMgr_ClearSub();
        desc = QuestManager_GetQuestText(CombatAudio_GetMgr(), id, kind, 1, entry[0x33]);
        CityFacB_TextMgr_DrawSubControlStr(desc, 0x60, 0x43, 2);
        title = QuestManager_GetQuestText(CombatAudio_GetMgr(), id, kind, 0, entry[0x32]);
        ptr = title;
        width = 0;
        if (title) {
            for (i = 0; i < 256; i++, ptr++) {
                if (*ptr == 0)
                    break;
                width += 5;
            }
        }
        CityFacB_TextMgr_DrawSubControlStr(title, 0xa6 - width / 2, 0x2d, 2);
    }
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.x = 0x15000;
    sprite.y = 0xf5000;
    sprite.a = icon;
    SubHudSprite_Submit(&sprite, self[1]);
    sprite.x = 0xc000;
    sprite.y = 0xdd000;
    sprite.a = 7;
    SubHudSprite_Submit(&sprite, self[0]);
}
