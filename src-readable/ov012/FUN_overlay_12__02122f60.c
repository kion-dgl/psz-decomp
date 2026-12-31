// FUN_overlay_12__02122f60 - readable. matched: src/ov012/FUN_overlay_12__02122f60.c
/* Search a keycode grid for a matching halfword and return its index or -1. */
#define OV_SELF_02122F60
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_KeyGridFindValue(CityFacA_T_02122F60 *t, unsigned short val) {
    int out_result = -1;
    if (OV012A_IS_NZ(t->data)) {
        for (int i = 0; i < t->count; i++) {
            if (t->data[i] == val) { out_result = i; break; }
        }
    }
    return out_result;
}
#ifdef __cplusplus
}
#endif
