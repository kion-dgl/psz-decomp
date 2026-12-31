// FUN_overlay_12__02123df4 - readable. matched: src/ov012/FUN_overlay_12__02123df4.c
/* Count the number of entered characters currently stored in the input buffer. */
#define OV_SELF_02123DF4
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_SoftKbdGetCharCount(struct CityFacA_S_10_02123DF4 *p) {
    unsigned int type = p->type;
    int space = (type == 0 || type == 1 || type == 3) ? 0x3000 : 0x20;
    enum { E0 = 0, E1 = 1 };
    if (OV012A_IS_NZ(((type == 0 || type == 1 || type == 3) ? E1 : E0))) {
        unsigned short ch;
        for (int i = 0; i < p->count && (ch = p->wstr[i]) != 0; i++)
            if (space != ch) return 1;
    } else {
        signed char ch;
        for (int i = 0; i < p->count && (ch = p->nstr[i]) != 0; i++)
            if (space != ch) return 1;
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
