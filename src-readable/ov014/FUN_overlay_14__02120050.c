// FUN_overlay_14__02120050 - readable. matched: src/ov014/FUN_overlay_14__02120050.c
/* Destroy and free the character preview singleton and clear its global slot. */
#define OV_SELF_02120050
#include "psz_ov014.h"

void MainMenu_PreviewDestroy(void)
{
    void *preview_obj = g_MainMenu_PreviewSlot.preview_slot;
    if (preview_obj) {
        if (preview_obj) {
            if (preview_obj) {
                MainMenu_PreviewDtor(preview_obj);
                psz_delete(preview_obj);
            }
            g_MainMenu_PreviewSlot.preview_slot = 0;
        }
    }
}
