// FUN_overlay_12__021302b4 - readable. matched: src/ov012/FUN_overlay_12__021302b4.c
/* Open the selected category when non-empty or trigger the 3D model view transition. */
#define OV_SELF_021302B4
#include "psz_ov012_c.h"

int CityFacC_ItemCatalog_OnConfirm(struct Self_021302b4 *self)
{
    int cur_index;
    if (self->fld_40 != 1) return 0;
    if (self->fld_44 == 0) {
        cur_index = self->fb0;
        if (self->arr[cur_index] > 0) {
            self->fld_94 = cur_index;
            self->fld_98 = self->fb4;
            CityFacC_FacTask_StartFadeOut(self, CityFacC_ItemCatalog_GetBackFadeChannel(self));
            return 1;
        }
        StageAudio_PlayCue(0, 5, 0, 0, -1);
    }
    return 0;
}
