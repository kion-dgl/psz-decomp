// FUN_overlay_11__02122924 - readable. matched: src/ov011/FUN_overlay_11__02122924.c
/* Allocate and construct the 3D character preview stage singleton if not yet created. */
#define OV_SELF_02122924
#include "psz_ov011.h"

void CharCreate_PreviewCreate(void)
{
    if (!g_CharCreate_PreviewSlot) {
        void *preview = psz_new(56);
        if (preview)
            preview = CharCreate_PreviewCtor(preview);
        g_CharCreate_PreviewSlot = preview;
    }
}
