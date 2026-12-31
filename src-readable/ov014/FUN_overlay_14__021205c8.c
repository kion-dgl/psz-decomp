// FUN_overlay_14__021205c8 - readable. matched: src/ov014/FUN_overlay_14__021205c8.c
/* Virtually delete and clear all three character preview actor slots. */
#define OV_SELF_021205C8
#include "psz_ov014.h"

void MainMenu_PreviewDestroyActors(MainMenuPreview *preview)
{
    int slot_idx;
    for (slot_idx = 0; slot_idx < 3; slot_idx++) {
        MainMenuVirtualObj *actor = OV_PTR(MainMenuVirtualObj *, preview->actors[slot_idx]);
        if (actor) {
            if (actor)
                actor->vtable[1](actor);
            preview->actors[slot_idx] = 0;
        }
    }
}
