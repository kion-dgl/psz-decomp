// FUN_overlay_12__02127e94 - readable. matched: src/ov012/FUN_overlay_12__02127e94.c
/* Draw the Custom Shop option labels and footer prompt onto the text canvas. */
#define OV_SELF_02127E94
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_CustomMenu_DrawLabels(Self_02127e94 *self) {
    void *text = self->r.get();
    if (text) {
        int y = 31;
        for (int i = 0; i < 2; i++, y += 17)
            TextLayer_DrawControlStr(text, self->r.lookup(i), 10, y, 2);
        TextLayer_DrawControlStr(text, self->r.lookup(21), 18, 177, 2);
    }
}

#ifdef __cplusplus
}
#endif
