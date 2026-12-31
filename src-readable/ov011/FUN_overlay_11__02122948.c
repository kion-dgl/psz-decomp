// FUN_overlay_11__02122948 - readable. matched: src/ov011/FUN_overlay_11__02122948.c
/* Virtually destroy the 3D character preview stage singleton and clear its global pointer. */
#define OV_SELF_02122948
#include "psz_ov011.h"

void CharCreate_PreviewDestroy(void)
{
    void *preview = g_CharCreate_PreviewSlot;
    if (preview) {
        if (preview) {
            if (preview)
                OV011_VCALL_SLOT(preview, 2);
            g_CharCreate_PreviewSlot = 0;
        }
    }
}
