// FUN_overlay_12__02122e78 - readable. matched: src/ov012/FUN_overlay_12__02122e78.c
/* Allocate a 2D halfword keycode grid and fill every cell with a sentinel. */
#define OV_SELF_02122E78
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
CityFacA_T_02122E78 *CityFacA_KeyGridAlloc(CityFacA_T_02122E78 *p, int width, int height, unsigned short *source) {
    p->data = 0;
    p->width = width;
    p->height = height;
    unsigned int sz = (unsigned int)width * (unsigned int)height;
    p->data = OV_PTR(unsigned short *, psz_new_array(sz * 2));
    if (source) {
        int count = width * height;
        for (int i = 0; i < count; i++) p->data[i] = source[i];
    }
    return p;
}
#ifdef __cplusplus
}
#endif
