// FUN_overlay_14__021205ec - readable. matched: src/ov014/FUN_overlay_14__021205ec.c
/* Set visibility on a preview character actor at valid slot index 0..2. */
#define OV_SELF_021205EC
#include "psz_ov014.h"

void MainMenu_PreviewSetActorVis(MainMenuPreview *preview, int slot_idx, unsigned int visible)
{
    if (slot_idx >= 0 && slot_idx < 3) {
        void *actor = preview->actors[slot_idx];
        if (actor)
            QuestBanner_SetVisible(actor, visible);
    }
}
